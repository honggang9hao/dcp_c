/*************************************************************************
1.系统初始化
2.初始化各个模块
3.设定消息队列，将各个模块通过消息队列建立关联
************************************************************************/

#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <sys/ipc.h>
#include <sys/vfs.h> //磁盘信息
#include <sys/shm.h> //共享内存
#include <sys/signal.h>
#include <sys/msg.h>
#include <sys/socket.h>
#include <sys/io.h>
#include <sys/sem.h> //信号量

//#include       <linux/serial.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <string.h>
#include <time.h>
#include <getopt.h>
//#include	   <linux/rtc.h>
#include <ctype.h>
#include <signal.h>
#include <netdb.h>
#include <netinet/in.h>
#include <dirent.h>    //目录结构信息。
#include <pthread.h>   //线程调用
#include <semaphore.h> //互斥操作 sem

#include <math.h> //使用数学公式编译的时候加上 -lm
#include <string>

#include "wdt.h"
#include "sys_init.h"
#include "rpc_server.h"

#include "../module/tcp_client.h"
#include "../module/tcp_service.h"

#include "../module/web_service.h"
#include "../module/device.h"  //接收机、频谱仪 115200 波特率
#include "../module/device2.h" //基测箱 、本地调试，9600 波特率
#include "../module/tcp_command_client.h"
//#include "../module/receiver.h"
//#include "../module/spectrumAnalyzer.h"
//#include "../module/radio_sonde.h"

#include "../module/eth_ctrl.h"
#include "../module/ec20_ctrl.h"
#include "../module/save_task.h"
#include "../module/io_ctrl.h"
#include "../module/update.h"
#include "../CWin/driver.h"
#include "../module/JW1705Interfaces.h"
#include <sys/times.h>

#include "../module/zgsm4/se.h"
#include "../module/zgsm4/common.h"
#include "../module/CT9Interfaces.h"
#include "../module/CTool.h"
using namespace std;

char kill_self_cmd[128];

wdt *p_wdt_t;
rpc_server *p_rpc_server_t;

tcpclient *p_tcpclient_t;

tcpclient *p_tcpcliendev_t;
tcp_command_client *p_tcpcliencommand_t;
tcp_service *p_tcpservicesdev_t;

device *p_device_0_t;
device2 *p_device_1_t;

device *p_device_2_t;
device2 *p_device_3_t;

update *p_update_t;

ethctrl *p_ethctrl_t;
ec20ctrl *p_ec20ctrl;
io_ctrl *p_io_ctrl;

struct tm systime;
extern s_defpam_t m_defpam_t;
extern s_tmpdata_t m_tmpdata_t;
basiclibfunc m_basic_func_t;
CT9Interfaces test;
int read_inner_temp();

string savefilename;
struct itimerval value; //定时器结构体
//dev/ttyWCH0 DCP 设备
//dev/ttyWCH1 备用
//dev/ttyWCH2 北斗
//dev/ttyWCH3 备用
void Encrypt_test();
void Sha256test();
void SM2_Public_Key();
void onTimer_event(int sig)
{
#if 0
     static struct tm systime0;
     static int msec=0;
     static char fn[64];
    static off_t offset=0;
    systime0=m_basic_func_t.getCurrentTime();

#if 1
    //m_devinfo_struct_t.m_dt=m_dt_t;
    
    //p_rpc_server_t->collect_dev_msg(m_devinfo_struct_t);
     U8 buff[512];
    memset(buff,'0'+systime0.tm_sec%10,512);
    buff[512-2]=0x0D;
    buff[512-1]=0x0A;

    snprintf(fn,sizeof(fn),"%s/%04d%02d%02d%02d.dat",DATA_RECORD_DIR,systime0.tm_year,systime0.tm_mon, systime0.tm_mday,systime0.tm_hour);
    savefilename=fn;
    offset= systime0.tm_min*60+systime0.tm_sec;
    offset=offset*10+msec;
    offset*=sizeof(buff);
   
   
    m_basic_func_t.save_data(savefilename,  SAVE_APPEND_MODE,offset,buff,sizeof(buff));
     
    if(msec>=10)
    {msec=0;
    //  wdt_inner_feed();
   // cout<<"save "<<fn<<endl;
    }else
    msec++;

#endif

#endif
}

void my_timer_start(int ms)
{
#if 0
	signal(SIGALRM, onTimer_event);
	
	value.it_value.tv_sec = 0;
	value.it_value.tv_usec = 10000;//第一次启动在10ms后运行
	value.it_interval.tv_sec = ms/1000;
	value.it_interval.tv_usec = ms%1000*1000;//以后每ms运行一次
	setitimer(ITIMER_REAL, &value, 0);

  printf("SetTime interval:%0.3f sec\n",(float)value.it_interval.tv_sec+((float)value.it_interval.tv_usec)/1000000);

#endif
}

void my_timer_stop(void)
{
#if 0

	value.it_value.tv_sec = 0;
	value.it_value.tv_usec = 0;//第一次启动在10ms后运行
	value.it_interval.tv_sec = 0;
	value.it_interval.tv_usec = 0;//以后每10ms运行一次
	setitimer(ITIMER_REAL, &value, 0);
#endif
}

void sig_exit(int signo) //程序CTRL+C退出
{

  p_wdt_t->stop();
  printf("sig_exit..........%u\n", pthread_self());
  //	printf("CTRL+C pressed,%s\n",kill_self_cmd);
  exit(0);
  //  system(kill_self_cmd);
}

void when_sigsegv(int sig)
{
  //  p_wdt_t->stop();
  // printf("sigsegv..........%u\n",pthread_self());
  //exit(0);
}
void when_sigabrt(int sig)
{
  //  p_wdt_t->stop();
  printf("sigabrt..........%u\n", pthread_self());
  exit(0);
}
void print_start()
{

  cout << "******************************" << endl;
  cout << "*                            *" << endl;
  cout << "*         start              *" << endl;
  cout << "*      version   v" << SOFT_VER << "      *" << endl;

  cout << "*                            *" << endl;
  cout << "******************************" << endl;
  cout << "1 :SM4BIN Creat" << endl;
  cout << "author:whg" << endl;
}

void print_option_menu(const char *options_list[], int array_size)
{
  int i, j;
  for (i = 0; i < (array_size / 2); i++)
  {
    printf("%s", options_list[2 * i]);
    for (j = 30 - strlen(options_list[2 * i]); j > 0; j--)
    {
      printf(" ");
    }
    printf("%s\n", options_list[2 * i + 1]);
  }

  if (array_size % 2 != 0)
  {
    printf("%s\n", options_list[array_size - 1]);
  }
}
int main(int argc, char **argv)
{

  int opt = 0;
  int i, j;
  char scan_string[100] = {0};
  const char *options_list[] = {
      "1 :SM4BIN Creat",
      "2 :Encrypt CBC Test",
      "3 :INPUT DATE SHA256",
      "4 :SM2 Public Key",
      "5 :TEST",
      "99. EXIT",
  };
  sysinit(); //系统参数初始化
  char key[130] = {0};
  int array_size = sizeof(options_list) / sizeof(options_list[0]);

  while (1)
  {
    printf("\nPlease select an option to Function from the items listed below.\n");
    print_option_menu(options_list, sizeof(options_list) / sizeof(options_list[0]));
    printf("Option > ");
    memset(scan_string, 0, sizeof(scan_string));
    if (fgets(scan_string, sizeof(scan_string), stdin) == NULL)
      continue;

    /* Convert the option to an integer, and switch on the option entered. */
    opt = atoi(scan_string);
    switch (opt)
    {
    case 1:

      if (test.CreatSM4(m_defpam_t.baseinfo.DCPCODE, key) == SUCCEED)
      {
        printf("Creat SM4 SUCCEED !\n");
      }
      break;
    case 2:
      Encrypt_test();
      break;
    case 3:
      Sha256test();
      break;
    case 4:
      SM2_Public_Key();
      break;
    case 5:
      test.test();
      break;
    case 99:
      exit(0);
    default:
      break;
    }
  }

  //print_start();
  bool first_in = true;

  if (*argv[1] == 3)
  {
  }
  return 0;
}

void Encrypt_test()
{

  unsigned int len1, len3;
  unsigned char out1[1024];
  char scan_string[200] = {0};
  char endata[1024];

  CTool tmptool;
  unsigned char iv[16] = {
      0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
      0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
  while (1)
  {
    printf("\nPlease input value format Nx16 HEX  AABB\n");
    printf("Option > ");
    memset(scan_string, 0, sizeof(scan_string));
    if (fgets(scan_string, sizeof(scan_string), stdin) == NULL)
    {
      continue;
    }
    len1 = strlen(scan_string) / 2;
    printf("\naaaaa=%d\n", len1);
    if (len1 <= 0)
    {
      printf("\nintput data error \n");
    }
    printf("iv:\n");
    for (size_t i = 0; i < 16; i++)
    {
      printf("%02X", iv[i]);
    }
    printf("\n");
    memset(&scan_string[strlen(scan_string) - 1], 0x00, 200 - strlen(scan_string));

    int dcplen = tmptool.hexStringToByteArray(scan_string, endata);
    if (dcplen < 0)
    {
      printf("\n data error \n");
      return;
    }
    printf("data dcplen=%d:\n", dcplen);
    for (size_t i = 0; i < dcplen; i++)
    {
      printf("%02X", endata[i]);
    }
    if (SUCCEED != tms_initialize("/dev/spidev3.0", 0)) //"/dev/spidev1.0"
    {
      printf("%d error.\n", __LINE__);
    }

    // sm4 cbc encrypt
    if (SUCCEED != tms_sm4_init(0x0000, iv, 16, 0))
    {
      printf("%d error.\n", __LINE__);
    }

    if (SUCCEED != tms_sm4_update((unsigned char *)&endata, len1, out1, &len1))
    {
      printf("%d error.\n", __LINE__);
    }
    printf("Encrypt data:\n");
    for (size_t i = 0; i < len1; i++)
    {
      printf("%02X", out1[i]);
    }
    printf("\n");
    // sm4 cbc decrypt
    if (SUCCEED != tms_sm4_init(0x0000, iv, sizeof(iv), 1))
    {
      printf("%d error.\n", __LINE__);
    }
    len3 = len1;
    if (SUCCEED != tms_sm4_update(out1, len1, out1, &len3))
    {
      printf("%d error.\n", __LINE__);
    }

    if (memcmp(out1, endata, len1 != 0))
    {
      printf("%d error.\n", __LINE__);
    }
    printf("decrypt data:\n");
    for (size_t i = 0; i < len3; i++)
    {
      printf("%02X", out1[i]);
    }
    printf("\n");
    printf("decrypt Success \n");
    tms_finalize();
    return;
  }
}
void Sha256test()
{
  unsigned int len1, len3;
  unsigned char out1[1024];
  char scan_string[200] = {0};
  char endata[20];
  CTool tmptool;
  while (1)
  {
    printf("\nPlease input date 3B is 240801\n");
    printf("Option > ");
    memset(scan_string, 0, sizeof(scan_string));
    if (fgets(scan_string, sizeof(scan_string), stdin) == NULL)
    {
      continue;
    }
    len1 = strlen(scan_string) / 2;
    printf("\naaaaa=%d\n", len1);
    if (len1 <= 0)
    {
      printf("\nintput data error \n");
    }

    memset(&scan_string[strlen(scan_string) - 1], 0x00, 20 - strlen(scan_string));

    int dcplen = tmptool.hexStringToByteArray(scan_string, endata);
    //CT9Interfaces test;
    if (SUCCEED != tms_initialize("/dev/spidev3.0", 0)) //"/dev/spidev1.0"
    {
      printf("%d error.\n", __LINE__);
    }
    if (test.SM4init((unsigned char *)&endata) == SUCCEED)
    {
      printf("Sha256  SUCCEED !\n");
    }
    tms_finalize();
    return;
  }
}
void SM2_Public_Key()
{
  unsigned int len1, len3;
  unsigned char out1[1024];
  char scan_string[200] = {0};
  char endata[128];
  CTool tmptool;
  while (1)
  {
    printf("\nPlease input date 64B is Public Key\n");
    printf("Option > ");
    memset(scan_string, 0, sizeof(scan_string));
    if (fgets(scan_string, sizeof(scan_string), stdin) == NULL)
    {
      continue;
    }
    len1 = strlen(scan_string) / 2;
    printf("\nscan_string len=%d\n", len1);
    if (len1 <= 0)
    {
      printf("\nintput data error \n");
    }
    scan_string[strlen(scan_string) - 1] = 0x00;
    //memset(&scan_string[strlen(scan_string) - 1], 0x00, 20 - strlen(scan_string));
    printf("\nintput data--%s--\n", scan_string);
    int len = tmptool.hexStringToByteArray(scan_string, endata);

    if (len == 64)
    {
      test.Setsm2publickey(endata);
      printf("Public Key  SUCCEED !\n");
    }
    else
      printf("Public Key  FAIL len=%d !\n", len);

    /* CT9Interfaces test;
    if (test.SM4init((unsigned char *)&endata) == SUCCEED)
    {
      printf("Sha256  SUCCEED !\n");
    }
    */

    return;
  }
}