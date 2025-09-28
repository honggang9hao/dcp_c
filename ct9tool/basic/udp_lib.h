/************************************************************************/
/*UDP操作类：udp_lib，可供其他具体任务类继承，并独立开辟线程运行*/
/************************************************************************/
/************************************************************************/
 
#pragma once

#include 		<string>
#include 	   <stdint.h>
#include 	   <sys/ipc.h>
#include 	   <sys/signal.h>
#include	   <sys/msg.h>
#include 		<stdio.h>
#include 		<unistd.h>
#include 		<signal.h>
#include 		<pthread.h>	
#include 		<stdlib.h>
#include 		<inttypes.h>
#include 		<string.h>
#include 		<errno.h>

#include       <termios.h> /* POSIX terminal control definitions */
#include       <fcntl.h> /* File control definitions */

#include       "basic_thread.h"
#include       "basic_function.h"



class udplib:public basiclibfunc //,public thread
{
public: 
explicit	 udplib();//构造函数
	       ~udplib();//析构函数
public:

 
private:
	 
	int max_buf_len; //最大接受区长度
	int server_fd;//udp监听句柄

 public:
 
  struct sockaddr_in client_addr;//当前连接进来的client套接字
    
   void init( int port);//服务端初始化，指定监听端口
   void readdata( char *rbuf,int *rlen);//接收数据
   void senddata( char *buf,int len);//发送数据
  
};


