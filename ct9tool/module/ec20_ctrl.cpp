	
#include "ec20_ctrl.h"   
 
 
using namespace std;
extern s_defpam_t m_defpam_t;
extern s_tmpdata_t m_tmpdata_t; 


ec20ctrl::ec20ctrl()
{
  ec20_exist=false;//不认为存在
  ec20_alive=false;// 
  powerup_flag=false;
  

  p_io_ctrl_t->g4_power_on();
  p_io_ctrl_t->set_led_state(LED_4G,LED_OFF);

  powerup_flag=true;
}
ec20ctrl::~ec20ctrl()
{
    
   // m_uart_lib.closedev();
}
void ec20ctrl::ATcmd_GetInfo()
{
  string cmd1="AT+CCID\r\n";
  char tmp[64];

  int cc=0;

  while(1)
  { 
 m_AT_uart_lib.senddata((char*)cmd1.c_str(),cmd1.length()); 
 memset(buf,0,sizeof(buf));
 m_AT_uart_lib.readdata(buf,&buflen);
 cout<<"AT+CCID >"<<" "<<buf<<endl;
 char *p=strstr(buf,"+CCID");
 if(p!=NULL)
 {
   memset(tmp,0,sizeof(tmp));
   if(sscanf(p+6,"%s",tmp)==1)
   {
     if(strlen(tmp)==20)
     break;
   }
 }
 cc++;
 if(cc>5)break;
 sleep(1);
  }

    if(strlen(tmp)==20)
    { 
    memset(m_tmpdata_t.misc_t.ccid,0,sizeof(m_tmpdata_t.misc_t.ccid));
    memcpy(m_tmpdata_t.misc_t.ccid,tmp,strlen(tmp));
    }
 // printf("get ccid:%s\r\n",m_tmpdata_t.misc_t.ccid);

  cc=0;
  cmd1="AT+CGSN\r\n";
  while(1)
  { 
 m_AT_uart_lib.senddata((char*)cmd1.c_str(),cmd1.length()); 
 memset(buf,0,sizeof(buf));
 m_AT_uart_lib.readdata(buf,&buflen);
 
  cout<<"AT+CGSN >"<<" "<<buf<<endl;
   memset(tmp,0,sizeof(tmp));
   if(sscanf( buf,"%s",tmp)==1)
   {
     if(strlen(tmp)==15 || strlen(tmp)==16)
     break;
   }
 
 cc++;
 if(cc>5)break;
  sleep(1);
  }
      if(strlen(tmp)==15 || strlen(tmp)==16)
    { 
    memset(m_tmpdata_t.misc_t.imei,0,sizeof(m_tmpdata_t.misc_t.imei));
    memcpy(m_tmpdata_t.misc_t.imei,tmp,strlen(tmp));
    m_tmpdata_t.misc_t.get_imei_ok=true;
    }

   

 // printf("get imei:%s\r\n",m_tmpdata_t.misc_t.imei);
}
void ec20ctrl::ATcmd_GetRssi()
{
  string cmd1="AT+CSQ\r\n";
  
 m_AT_uart_lib.senddata((char*)cmd1.c_str(),cmd1.length()); 
 memset(buf,0,sizeof(buf));
 m_AT_uart_lib.readdata(buf,&buflen);
 char *p=strstr(buf,"+CSQ");
   cout<<"AT+CSQ >"<<" "<<buf<<endl;
 if(p!=NULL)
 {
   
   if(sscanf(p+5," %d",&m_tmpdata_t.misc_t.g4_rssi)==1)
   { 
     ;
   }
 } 
 // printf("get csq:%d\r\n",m_tmpdata_t.misc_t.g4_rssi);
}
 void ec20ctrl::ATcmd_init()
 {


  //-------先打开AT命令口-------------------------------------------------------------------//

  dev="/dev/ttyUSB2";
  baud=115200;
  uartno=10;
  int ret =m_AT_uart_lib.opendev((char*)dev.c_str(),baud,8,'N',1,uartno);
 
 //1.关闭gps输出
 string cmd1="AT+QGPSEND\r\n";
 m_AT_uart_lib.senddata((char*)cmd1.c_str(),cmd1.length());
 sleep(1);
  //1.打开gps输出，输出频次设定到10s
 cmd1="AT+QGPS=1,,,,10\r\n";
 m_AT_uart_lib.senddata((char*)cmd1.c_str(),cmd1.length());

 sleep(1);
 
 //-----接着去接收gps的输出-打开gps输出口-------------------------------------------------------------------------------------//
  dev="/dev/ttyUSB1";
  baud=115200;
  uartno=10;
    ret =m_gps_uart_lib.opendev((char*)dev.c_str(),baud,8,'N',1,uartno);
  

 //-------------------------------------------------------------------------------------------//

 }
 
 /*
 GPS 接收处理
 */
void  ec20ctrl::process_gps_msg(U8 *data,int len) 
{ 
  
   
      if(len<10)return;
   
  // cout<<" gps output "<<data<<endl;
     	 char *pstr=NULL;   
        char *pstr_star=NULL;
        char *pstr1=NULL;
        U8 timingflagEnable=1;
        static U8 flag_timing=0;
        static int timing_counter=0;
      
              int year=0,month=0,day=0,hour=0,min=0,sec=0;
            float totalsecF; 
            float longF,latF;
     			   char cc;
            int longD,longM,longS;//精度 时分秒
            int latD,latM,latS;
            int days;

  //***********校时信息处理**************************************************************************************

            pstr=strstr((char*)data,"GPZDA");
     			  if((pstr!=NULL))
     			  {
     			 	  pstr1=strstr((char*)pstr,"\r\n");
     			  }
     		 	  if((pstr1!=NULL))
       		 	 { 
     			   	memset(msg,0,256);
     			   	strncpy(msg,pstr+6,100);

        			if(sscanf(msg,"%f,%d,%d,%d,",&totalsecF,&day,&month,&year)!=4)
        			{
        				timingflagEnable=0;
                timing_counter++;
        			}
 
        			if(timingflagEnable==1)
        			{
        					//	totalsec=(int)(totalsecF/10000);
							hour=(int)(totalsecF/10000);
							min=((int)(totalsecF/100))%100;
							sec=(int)(totalsecF-((float)hour)*10000-min*100);

        			if(check_date(year,month,day)==-1)
        				timingflagEnable=0;
        			if(check_time(hour,min,sec)==-1)
        				timingflagEnable=0;
        			}

        			if((timingflagEnable==1)&& (flag_timing==0 || timing_counter++>300 ))//当前时间允许校时，并且每60次接收到信息后 校时 
        			{
                  //系统校时
        			   flag_timing=1;
                 timing_counter=0;

                struct tm *tp;
                time_t timep;
              	time(&timep);
	              tp=localtime(&timep);
	
                tp->tm_year = year;	tp->tm_mon = month;	tp->tm_mday = day;
                tp->tm_hour = hour;	tp->tm_min = min;	tp->tm_sec = sec;
                
                int diff_sec=3600*8;
                 setSystemTime( tp, diff_sec); 
                 system("hwclock -w");
                 printf("------sync systime to rtc---------------\r\n\r\n");
               	} 
       		 	 }

//***********定位信息处理**************************************************************************************
        pstr=strstr((char*)data,"$GPRMC");//时钟信息、同时有定位信息
        
     	     if((pstr!=NULL))
				  {
            pstr_star= strchr(pstr,'*');
					  pstr1=strstr(pstr,"\r\n");
				  }
          else
          return;

     		 		 if(pstr1!=NULL)//找到了GPRMC 及回车换行
     		 		 	{
     			   	memset(msg,0,256);
     			   //	strncpy(msg,pstr+7,100); 
              strncpy(msg,pstr,pstr1-pstr);

         //   printf("--------------------------------\r\n\r\n");
         //    printf("%s(%d)..  %s\r\n",__func__,__LINE__,msg); 
	       //   printf("--------------------------------\r\n\r\n");


            //  printf("%s(%d)..  %s\r\n",__func__,__LINE__,msg);
        
     						/*
     						$GPRMC,<1>,<2>,<3>,<4>,<5>,<6>,<7>,<8>,<9>,<10>,<11>,<12>*hh
     						　　<1> UTC时间，hhmmss.sss(时分秒.毫秒)格式
     						　　<2> 定位状态，A=有效定位，V=无效定位
     						　　<3> 纬度ddmm.mmmm(度分)格式(前面的0也将被传输)
     						　　<4> 纬度半球N(北半球)或S(南半球)
     						　　<5> 经度dddmm.mmmm(度分)格式(前面的0也将被传输)
     						　　<6> 经度半球E(东经)或W(西经)
     						　　<7> 地面速率(000.0~999.9节，前面的0也将被传输)
     						　　<8> 地面航向(000.0~359.9度，以正北为参考基准，前面的0也将被传输)
     						　　<9> UTC日期，ddmmyy(日月年)格式
     						　　<10> 磁偏角(000.0~180.0度，前面的0也将被传输)
     						　　<11> 磁偏角方向，E(东)或W(西)
     						　　<12> 模式指示(仅NMEA0183 3.00版本输出，A=自主定位，D=差分，E=估算，N=数据无效)
     						*/

     			   	//先判断是否定位有效
     			   	if(msg[17]!='A')//定位失败
        		     return ;
  
    string str=msg;
    string pattern=",";
    sections.clear();
    split_str(  str,   pattern, sections );
    // for(int i=0;i<sections.size();i++)
    // printf("i:%d,%s\n",i,sections[i].c_str());

    if(sections.size()<13)
    return;
   #if 1
                if(sscanf(sections[1].c_str(),"%f",&totalsecF)!=1)
                return  ;
                if(sscanf(sections[3].c_str(),"%f",&latF)!=1)
                 return  ; 
                  if(sscanf(sections[5].c_str(),"%f",&longF)!=1)
                 return  ;

                 if(sscanf(sections[9].c_str(),"%d",&days)!=1)
                 return  ;

			        hour=(int)(totalsecF/10000);
							min=((int)(totalsecF/100))%100;
							sec=(int)(totalsecF-((float)hour)*10000-min*100);

              day=days/10000;
              month=(days/100)%100;
              year=days%100;
              year+=2000;

                     latD=((int)(latF))/100;
                     latM=((int)(latF))%100;
                     latS=(int)((latF-latD*100-latM)*60*100);//换算为秒，扩大100倍
                     longD=((int)(longF))/100;
                      longM=((int)(longF))%100;
                      longS=(int)((longF-longD*100-longM)*6000);//换算为秒，扩大100倍

					 m_gps_info.lat.D=latD;
					 m_gps_info.lat.M=latM;
					 m_gps_info.lat.S=latS;
					 m_gps_info.lat.value=latD+((float)latM)/60+((float)latS)/3600*0.01;

					 m_gps_info.lon.D=longD;
					 m_gps_info.lon.M=longM;
					 m_gps_info.lon.S=longS;
					 m_gps_info.lon.value=longD+((float)longM)/60+((float)longS)/3600*0.01;
 
           m_tmpdata_t.misc_t.lon=m_gps_info.lon.value;
           m_tmpdata_t.misc_t.lat=m_gps_info.lat.value;
           m_tmpdata_t.misc_t.gps_pos_ok=true;


           	if(check_date(year,month,day)==-1)
        				timingflagEnable=0;
        			if(check_time(hour,min,sec)==-1)
        				timingflagEnable=0;

	            if((timingflagEnable==1)&& (flag_timing==0 || timing_counter++>300 ))//当前时间允许校时，并且每60次接收到信息后 校时 
        			{
                  //系统校时
        			   flag_timing=1;
                 timing_counter=0;

                struct tm *tp;
                time_t timep;
              	time(&timep);
	              tp=localtime(&timep);
	
                tp->tm_year = year;	tp->tm_mon = month;	tp->tm_mday = day;
                tp->tm_hour = hour;	tp->tm_min = min;	tp->tm_sec = sec;
                int diff_sec=3600*8;
                 setSystemTime( tp, diff_sec);
                 system("hwclock -w");


          //  printf("------sync systime to rtc---------------\r\n\r\n");
            //    struct tm tp2=getCurrentTime( );//获取当前时间
                
             //   printf("current dt:%04d-%02d-%02d %02d:%02d:%02d\r\n",tp2.tm_year,tp2.tm_mon,tp2.tm_mday,tp2.tm_hour,tp2.tm_min,tp2.tm_sec);
            
        			} 

//----------------------------------------------------------------------------------------------//

           
            printf("--------------------------------\r\n\r\n");
           //  printf("%s(%d)..  %s\r\n",__func__,__LINE__,msg);
            printf("                                 get gps info %f %f\r\n",m_gps_info.lon.value,m_gps_info.lat.value);
            printf("                                 get UTC time info %04d-%02d-%02d %02d:%02d:%02d\r\n",year,month,day,hour,min,sec);
	          printf("--------------------------------\r\n\r\n");

           log_add(LOG_DIR,DEBUG,"4G module gps ok");
            


    
#endif
     		 		  }

}

int ec20ctrl::check_ec20_exist() 
{
 
 
   FILE *file;
 
   char cmd[256]; char buf[256];
   memset(cmd,0,256); 
   sprintf(cmd,"ifconfig |grep ppp0");
 
	 file=popen(cmd,"r");
	
    if(file)
    {
	 
    memset(buf,0,sizeof(buf));
    fgets(buf,sizeof(buf),file);
    pclose(file);

   if(strlen(buf)>4)
   {  
      p_io_ctrl_t->set_led_state(LED_4G,LED_ON);
   return 1;
   }
   else
   {
  
     return 0;
   }
   
    }
    else
    {
 
      return 0;
    }
 

} 

int ec20ctrl::check_ec20_status() 
{
 
 static int error_counter=0;
 static int svno=0;
   FILE *file; 
   char cmd[256];

 ec20_exist=false;
   if(check_ec20_exist()==0)
   {
 
             m_AT_uart_lib.closedev(); 
             m_gps_uart_lib.closedev();
             
            system("ifdown ppp0"); //4G模块拨号  断电之前，需要检查 打开的2个串口，是否需要关闭

            sleep(1); 
            p_io_ctrl_t->g4_power_off();
            p_io_ctrl_t->set_led_state(LED_4G,LED_OFF);
            powerup_flag=false;
            sleep(1);
            p_io_ctrl_t->g4_power_on();
            sleep(8);
            system("ifup ppp0"); //4G模块拨号
            powerup_flag=true;
            printf("--------------------------------\r\n\r\n");
            printf("           4G module reset          \r\n");
            printf("--------------------------------\r\n\r\n");

            log_add(LOG_DIR,DEBUG,"4G module reconnect");

            sleep(8);


            if(check_ec20_exist() ==0)
            {
                system("ifup ppp0"); //4G模块拨号
                   sleep(5);
            }
            ATcmd_init();
 
          if( m_tmpdata_t.misc_t.get_imei_ok==false)
            {
              ATcmd_GetInfo();
            }
           // m_tmpdata_t.misc_t.nettype=NETTYPE_RJ45; 

     return 0;
   }
 
 ec20_exist=true; 

   memset(cmd,0,256);
   //64 bytes from 109.244.80.129: icmp_seq=3 ttl=49 time=109 ms : -c5五次
   if(svno++%2==0)//ping sohu但是不能用域名，用ip就可以了
   sprintf(cmd,"ping 109.244.80.129  -c 5 -Ippp0|grep 'bytes from'|grep time");
   else 
    sprintf(cmd,"ping 183.232.231.172  -c 5 -Ippp0|grep 'bytes from'|grep time");
    //printf("sapce check cmd:%s\r\n",cmd);
	file=popen(cmd,"r");
	
    if(file)
    {
	error_counter=0;
  ec20_alive=true;
    // memset(buf,0,sizeof(buf));
    // fgets(buf,sizeof(buf),file);

    char buf[256];
    memset(buf,0,sizeof(buf));
    fgets(buf,sizeof(buf),file);
     pclose(file);
    
   if(strlen(buf)>4)
   { 
    m_tmpdata_t.misc_t.eth_getip_ok=true;
    p_io_ctrl_t->set_led_state(LED_4G,LED_ON);
   return 1;
   }
   else
    return 0;
    }
    else
    {
      error_counter++;
      if(error_counter>5)
      {
        error_counter=0;
        ec20_alive=false;
      }
   
      return 0;
    }
 

} 
void ec20ctrl::_run()
{
 
 static int counter=0;
 static int counter2=0;

    char info[128];
    memset(info, 0, 128);
    sprintf(info, "%s %s %u\n", __FILE__, __func__, pthread_self());
    log_add(LOG_DIR, INFO,info);
    
  sleep(4);
  system("ifup ppp0"); //4G模块拨号

 ATcmd_init(); 
ATcmd_GetInfo();
ATcmd_GetRssi();


  while(1)
  {
 
 
  read_gps_msg();
  check_event();
  usleep(1000*200);
 
  }
  
 
}
void ec20ctrl::check_event()
{
  static  int counter=0;
  static  int p_sec=0xFF,p_min=0xFF;
  systime0=getCurrentTime();

  if(systime0.tm_sec!=p_sec)
  {
    p_sec=systime0.tm_sec;
    counter++;
    if(counter%10==8) ATcmd_GetRssi(); 

    if(counter%30==28)
    {
      if(check_ec20_status()==1)
      {
        printf("--------------------------------\r\n\r\n");
        printf("           4G module alive          \r\n");
        printf("--------------------------------\r\n\r\n");

         log_add(LOG_DIR,DEBUG,"4G module connect ok");

          m_tmpdata_t.misc_t.nettype=NETTYPE_4G;//如果有4G，就认为是4G传输
          p_io_ctrl_t->set_led_state(LED_4G,LED_SLOW_FLASH);
      }
      else    
      {  
         log_add(LOG_DIR,ERROR,"4G module connect error");
         m_tmpdata_t.misc_t.nettype=NETTYPE_RJ45;
       }
    }
  }
 
}

void ec20ctrl::read_gps_msg()
{
  m_gps_uart_lib.readdata(buf,&buflen);
  if(buflen>0)
  {
  process_gps_msg((U8*)buf,buflen);  
  buflen=0;
  memset(buf,0,sizeof(buf));
  } 
}
