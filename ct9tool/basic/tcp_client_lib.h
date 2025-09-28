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

} tcp_ctrl_t;

class tcpclientlib : public basiclibfunc //,public thread
{
public:
	explicit tcpclientlib(char *localip, char *ip, int port); //构造函数
	~tcpclientlib();										  //析构函数
public:
	tcp_ctrl_t m_tcpCtrl;

private:
	int max_size;

public:
	// struct sockaddr_in client_addr;//当前连接进来的client套接字

	int linkno; //连接号
	int connectServer();
	int reconnectServer();

	int readdata(char *rbuf, int *rlen);
	int senddata(char *buf, int len); //发送数据
	int net_detect(char *net_name);
};
