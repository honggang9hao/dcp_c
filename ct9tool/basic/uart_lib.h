/************************************************************************/
/*串口操作类：uart_lib，可供其他具体任务类继承，并独立开辟线程运行*/
/************************************************************************/
/************************************************************************/

#pragma once

#include <string>
#include <stdint.h>
#include <sys/ipc.h>
#include <sys/signal.h>
#include <sys/msg.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>
#include <termios.h> /* POSIX terminal control definitions */
#include <fcntl.h>	 /* File control definitions */
#include "basic_thread.h"
#include "basic_function.h"

class uartlib : public basiclibfunc
{
public:
	int fd;
	explicit uartlib(); //构造函数
	~uartlib();			//析构函数
private:
	int uartno;		 //串口硬件序号
	int max_buf_len; //最大接收区长度
public:
	int opendev(char *devname, int baud, int databit, char parity, int stopbit, int uartno); //打开串口设备
	void closedev();																		 //关闭设备
	int senddata(char *buf, int len);														 //发送数据
	void readdata(char *rbuf, int *rlen);													 //接收数据
	long long getMilliseconds();
};
