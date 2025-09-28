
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
 
 

class ethctrl:public thread  ,public basiclibfunc
{
public:
		virtual void _run() ; //  
explicit	ethctrl();
	        ~ethctrl();

public:  
private:
 
  
 //----------------串口接收缓存
 char buf[512]; 
 int  buflen;
 //-------------------发送到消息中心的报文
 char msg[512];
 int rlen;

 
struct tm systime0;

 string dev;
 int uartno;
 int baud;
 
 public:
  
 
 void check_event();
int check_eth_exist();
int check_eth_status();  

 io_ctrl *p_io_ctrl_t;
void setmodule(io_ctrl *p)
{
	p_io_ctrl_t=p;
}
};


