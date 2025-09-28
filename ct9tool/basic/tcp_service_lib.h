/************************************************************************/
/*TCP操作类：tcp_client_lib，可供其他具体任务类继承，并独立开辟线程运行*/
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

#define SOCKET_ERROR (-1)
typedef struct
{
	int fd;
	//int count;
	int flag;
	char localip[128];
	char sv[128];
	int port;

} tcp_webctrl_t;

class tcpservicelib : public basiclibfunc //,public thread
{
public:
	explicit tcpservicelib(char *localip, int port); //构造函数
	~tcpservicelib();								 //析构函数
public:
	tcp_webctrl_t m_tcpCtrl;

private:
	int max_size;
	int new_socket;

public:
	// struct sockaddr_in client_addr;//当前连接进来的client套接字

	int linkno; //连接号
	int connectServer();
	int reconnectServer();

	int readdata(char *rbuf, int *rlen);
	int senddata(char *buf, int len); //发送数据
};
