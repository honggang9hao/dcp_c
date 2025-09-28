#pragma once


#include       <sys/stat.h> 
#include	   <sys/ioctl.h>
#include	   <sys/time.h> 
#include 	   <sys/ipc.h>
#include	   <sys/vfs.h> //磁盘信息
#include 	   <sys/shm.h> //共享内存
#include 	   <sys/signal.h>
#include	   <sys/msg.h>
#include       <sys/socket.h>
#include	   <sys/io.h>
#include 	   <sys/sem.h> //信号量
 

//#include       <linux/serial.h>
#include       <stdio.h>      
#include       <stdlib.h>    
#include       <unistd.h>     
#include       <fcntl.h>     
#include       <termios.h> 
#include       <errno.h>     
#include  	   <string.h>
#include	   <time.h>
#include	   <getopt.h>
//#include	   <linux/rtc.h>
#include 	   <ctype.h> 
#include       <signal.h>
#include       <netdb.h> 
#include       <netinet/in.h>
#include       <dirent.h> //目录结构信息。
#include       <pthread.h> //线程调用
#include       <semaphore.h>//互斥操作 sem
//#include        <linux/watchdog.h>
//#include        <asm/bitops.h>
#include       <math.h>//使用数学公式编译的时候加上 -lm
#include <string>
class wdt 
{ 
 public: 
 wdt(int timeout_s);
 ~wdt();
void feed(); 
void stop();
 int fd;
};
// void wdt_inner_start(int timeout_s);
// void wdt_inner_feed();
// void wdt_inner_stop();
