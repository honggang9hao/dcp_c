	
#include "eth_ctrl.h"   
 
 
using namespace std;
extern s_defpam_t m_defpam_t;
extern s_tmpdata_t m_tmpdata_t; 


ethctrl::ethctrl()
{
   
}
ethctrl::~ethctrl()
{
    
   
}
 
int ethctrl::check_eth_exist() 
{
 
 //检查是否获取到了IP
   FILE *file;

  m_tmpdata_t.misc_t.eth_getip_ok=false;
  
   char cmd[256]; char buf[256];
   memset(cmd,0,256); 
   sprintf(cmd,"ifconfig|grep inet|grep -v 127.0.0.1|grep -v inet6|grep -v P-t-P");

	 file=popen(cmd,"r");
	
    if(file)
    {
	 
    memset(buf,0,sizeof(buf));
    fgets(buf,sizeof(buf),file);
    pclose(file);

   if(strlen(buf)>4)
   { 
    // cout<<__FILE__<<" "<<__LINE__<<" buf "<<buf<<endl;
    m_tmpdata_t.misc_t.eth_getip_ok=true;
    p_io_ctrl_t->set_led_state(LED_RJ45,LED_ON);
   return 1;
   }
   else
   {
    //  cout<<__FILE__<<" "<<__LINE__<<" buf "<<" no data"<<endl;
     p_io_ctrl_t->set_led_state(LED_RJ45,LED_OFF);
     return 0;
   }
   
    }
    else
    {
   //   cout<<__FILE__<<" "<<__LINE__<<"   "<<" can not open file"<<endl;

    p_io_ctrl_t->set_led_state(LED_RJ45,LED_OFF);
      return 0;
    }
 

} 

int ethctrl::check_eth_status() 
{
 
 static int error_counter=0;
 static int svno=0;
   FILE *file; 
   char cmd[256];

 
   if(check_eth_exist()==0)
   return 0;
 
   memset(cmd,0,256);
   //64 bytes from 109.244.80.129: icmp_seq=3 ttl=49 time=109 ms : -c5五次
   if(svno++%2==0)//ping sohu但是不能用域名，用ip就可以了
   sprintf(cmd,"ping 109.244.80.129  -c 5 -Ieth0|grep 'bytes from'|grep time");
   else 
    sprintf(cmd,"ping 183.232.231.172  -c 5 -Ieth0|grep 'bytes from'|grep time");
    //printf("sapce check cmd:%s\r\n",cmd);
	file=popen(cmd,"r");
	
    if(file)
    {
	  error_counter=0;
    char buf[256];
    memset(buf,0,sizeof(buf));
    fgets(buf,sizeof(buf),file);
    pclose(file);
   
   if(strlen(buf)>4)
   {
      cout<<" check eth0 "<<buf<<" len "<<strlen(buf)<<endl;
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
       
      }
   
      return 0;
    }
 

} 
void ethctrl::_run()
{
 
 static int counter=0;
 static int counter2=0;

    char info[128];
    memset(info, 0, 128);
    sprintf(info, "%s %s %u\n", __FILE__, __func__, pthread_self());
    log_add(LOG_DIR, INFO,info);
    
 

  while(1)
  {
 
 
  check_event();
  sleep(1);
  }
  
 
}
void ethctrl::check_event()
{
  static  int counter=0;
  static  int p_sec=0xFF,p_min=0xFF;
  systime0=getCurrentTime();

  if(systime0.tm_sec!=p_sec)
  {
    p_sec=systime0.tm_sec;
    counter++;
 
    if(counter%60==44)
    {
         if(check_eth_status()==1)
      {
     
         log_add(LOG_DIR,DEBUG,"RJ45 module connect ok");

          m_tmpdata_t.misc_t.nettype=NETTYPE_RJ45;
          p_io_ctrl_t->set_led_state(LED_RJ45,LED_SLOW_FLASH);
      }
      else    
      {  
         log_add(LOG_DIR,ERROR,"RJ45 module connect error"); 
       }
    }
  }
 
}
 