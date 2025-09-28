
#pragma once

#include 	   <string>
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

#include <termios.h> /* POSIX terminal control definitions */
#include <fcntl.h> /* File control definitions */
#include<iostream>

#include "../basic/basic_thread.h"
#include "../basic/basic_function.h" 
#include "../basic/uart_lib.h"
#include "../frame/sys_init.h"
#include "io_ctrl.h"
 
 #include "io_ctrl.h"
 
 struct{ 
   	 struct{
		 U16 D;
		 U16 M;
		 U16 S;
		 float value;
	 }lon;
	 struct{
			 U16 D;
			 U16 M;
			 U16 S;
			 float value;
		 }lat; 
 }m_gps_info;

class ec20ctrl:public thread  ,public basiclibfunc
{
public:
		virtual void _run() ; //  
explicit	ec20ctrl();
	        ~ec20ctrl();

public: 
 uartlib m_gps_uart_lib; //接收GPS信号的串口
 uartlib m_AT_uart_lib;//AT指令的串口
private:
 
   bool powerup_flag;//是否上电初始化了

   vector<string> sections;
 //----------------串口接收缓存
 char buf[2048]; 
 int buflen;
 //-------------------发送到消息中心的报文
 char msg[2048];
 int rlen;

 
struct tm systime0;

 string dev;
 int uartno;
 int baud;
 
 public:
  

void ATcmd_init(); 
 void ATcmd_GetInfo();
 void ATcmd_GetRssi();
 void check_event();
int check_ec20_exist();
int check_ec20_status(); 

 void read_gps_msg();
void  process_gps_msg(U8 *data,int len);


bool ec20_alive;//是否活着
bool ec20_exist;//是否存在

   io_ctrl *p_io_ctrl_t;
void setmodule(io_ctrl *p)
{
	p_io_ctrl_t=p;
}
};


