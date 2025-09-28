	
#include "update.h"   
 
 
using namespace std;
  
update::update(string querryapi,string updateapi,string appname)
{
 querryAPI=querryapi;
 updateAPI=updateapi;
 appNAME=appname;
}
update::~update()
{ 
     
}
void update::check_new_version()
{

  char *header_log="header.log";
  char *body_log="body.log";
  //./wget http://iot-api.duogeetech.com/firmware/dg20200001?proname=tankong -o header.log -O body.log
  remove(header_log);
  remove(body_log);
   char cmd[512];char buff[512];
   char new_ver[8];
   char url[256];
   memset(cmd,0,512); 
   sprintf(cmd,"./wget %s/%s?proname=%s  -o %s -O %s",querryAPI.c_str(),m_defpam_t.baseinfo.sn,appNAME.c_str(),header_log,body_log);
   
  
   printf("update cmd :%s\n",cmd);
   system(cmd);
   system("mkdir bin_update");
   system("rm bin_update/* -f");

    update_need=false;
   if(isFilePresent(header_log)==true)
   {
     FILE *fp;
     fp=fopen(header_log,"r");
     if(fp==NULL)return;
    cout<<__func__<<__LINE__<<endl;
     memset(buff,0,512);
     fread(buff,512,1,fp); 
     fclose(fp);
     
            char *pstr=strstr(buff,"ERROR");//如果有404 报错，退出
     			  if((pstr!=NULL))
     			  {
     			 	  return;
     			  }
 
            pstr=strstr(buff,"200 OK");//如果没有200，也必须返回 退出
     			  if((pstr==NULL))
     			  {
     			 	  return;
     			  }

   }
   else return;
 
   //再去查找 body.log
 if(isFilePresent(body_log)==true)
   {
     FILE *fp;
     fp=fopen(body_log,"r");
     if(fp==NULL)return;

     memset(buff,0,512);
     fread(buff,512,1,fp); 
     fclose(fp);
     
            char *pstr=strstr(buff,"proname");
            char *pstr_1=NULL;
            char *pstr_2=NULL;
     			  if((pstr==NULL))//如果没有，必须退出
     			  {
     			 	  return;
     			  }
             else
             {
                pstr_1=strstr(pstr,appNAME.c_str());
                if(pstr_1==NULL)//再检查是否有相同的appname
                {
              
                  return;
                }
             }
 
            pstr=strstr(buff,"version");//如果没有version
     			  if((pstr==NULL))
     			  { 
     			 	  return;
     			  }
             else
             {
               //查找version的版本号
                pstr_1=strstr(pstr, ":\"");
                if(pstr_1==NULL)//再检查是否有相同的appname
                { 
                  return;
                }
                else
                {
                  memset(new_ver,0,8);
                  memcpy(new_ver,pstr_1+2,5); 
                }
                cout<<__func__<<" "<<__LINE__<<" "<<new_ver<<" "<<SOFT_VER<<endl;
                int ret=Mystrcmp(new_ver,SOFT_VER);
                if(ret==1)//新版本比当前版本高，需要升级
                update_need=true;
                else
                {
                cout<<__func__<<__LINE__<<" no new version found,quit"<<endl; 
                }
               
             }
          if(update_need==false)return;

           pstr=strstr(buff,"url");//如果没有url
     			  if((pstr==NULL))
     			  {
               update_need=false;
     			 	   return;
     			  }
             else
             {
                pstr_1=strstr(pstr, ":\"");
                if(pstr_1==NULL)//再检查是否有相同的appname
                {
                  return;
                }
                pstr_2=strstr(pstr_1, "\",");
                 if(pstr_2==NULL)//再检查是否有相同的appname
                {
                  return;
                }
                memset(url,0,256);
                memcpy(url,pstr_1+2,pstr_2-pstr_1-2);
                printf("pstr_1:%s\n",pstr_1);
                printf("pstr_2:%s\n",pstr_2);
                printf("url:%s\n",url);
             }  
   }
   else return;

   if(strlen(url)>0)
   {
     string appname_new="bin_update/";
     appname_new+=appNAME;
   memset(cmd,0,512); 
   //./wget http://iot-api.duogeetech.com/public/firmware/1.3.0/tankong -O bin_update/tankong
   sprintf(cmd,"./wget %s%s   -O %s",updateAPI.c_str(), url,appname_new.c_str());
   
   printf("update cmd :%s\n",cmd);
   system(cmd);

  int delay=10;
   while(delay--)
   {
   sleep(2);
    if(isFilePresent(appname_new)==true)
    {
      sleep(2); 
      memset(cmd,0,128);
      sprintf(cmd,"chmod 777 %s",appNAME.c_str());//执行脚本，检查是否真的要升级
      system(cmd);

      memset(cmd,0,128);
      sprintf(cmd,"./remote_update.sh %s",appNAME.c_str());//执行脚本，检查是否真的要升级
      system(cmd);
   

      break;
    }
   }
   }
}
int update::Mystrcmp(char*str1,char*str2)
{
	while(*str1!='\0'||*str2!='\0')//遍历两个字符串到'\0'，用||逻辑是为了防止两个字符串不一样长如str3和str4
	{
		if(*str1==*str2)
		{
		str1++;
		str2++;
		}
			else if(*str1>*str2)
			{
			return 1;
			}
				else 
				{
				return -1;
				}
			
	}
  return 0;//循环结束意味着两个字符串的数值大小相同
}

void update::_run()
{

     char info[128];
    memset(info, 0, 128);
    sprintf(info, "%s %s %u\n", __FILE__, __func__, pthread_self());
    log_add(LOG_DIR, INFO,info);
    

 sleep(10);
 check_new_version();

 sleep(60);
 check_new_version();

int counter=0;
  while(1)
  {
    
  sleep(60);
  if(counter++>=5)
  {
    counter=0;
    check_new_version();
  }
  }
  
 
}
