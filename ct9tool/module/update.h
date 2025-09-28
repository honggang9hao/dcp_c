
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
#include "../frame/sys_init.h"
extern s_defpam_t m_defpam_t;
extern s_tmpdata_t m_tmpdata_t;
class update:public thread  ,public basiclibfunc
{
public:
		virtual void _run() ; //  
explicit	update(string querryAPI,string updateAPI,string appname);
	       ~update();

 public: 
 
private:
 
struct tm systime0;

 string querryAPI;
 string updateAPI;
 string appNAME;
 bool update_need;
 public:
  void check_new_version();
   int Mystrcmp(char*str1,char*str2);
};


