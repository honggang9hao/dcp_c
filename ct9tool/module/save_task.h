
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

#include <termios.h> /* POSIX terminal control definitions */
#include <fcntl.h> /* File control definitions */

#include "../basic/basic_thread.h"
#include "../basic/basic_function.h"



class savetask:public thread  ,public basiclibfunc
{
public:
		virtual void _run() ;  
explicit	savetask();
	       ~savetask()
		   {
			   
		   }
private:
struct tm systime;
public:
	void savetask_init();
	void space_check(int &totalSpace,int &freeSpace);
	//void save_data(string &filename,int append_mode,off_t offset,U8 *data,int len);
};


