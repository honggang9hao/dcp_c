
#include <string>
#include <iostream>

#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>
#include <iostream>
#include <string>
#include <vector>

#include <net/if.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <linux/sockios.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <fcntl.h>

#include "tcp_service_lib.h"
#include "../frame/sys_init.h"

/*
构造函数
模块初始化
*/
tcpservicelib::tcpservicelib(char *localip, int port)
{
	memset(m_tcpCtrl.localip, 0, 128);
	strcpy(m_tcpCtrl.localip, localip);
	m_tcpCtrl.port = port;
	m_tcpCtrl.fd = -1;
	m_tcpCtrl.flag = -1;
	max_size = 2048;
	connectServer();
}
/*
析构函数
功能：关闭句柄，释放资源
*/
tcpservicelib::~tcpservicelib()
{
}

/*
*函数名:	   connectServer()
*函数功能描述: 连接tcp服务器
*函数参数:	   无
*函数返回值:   返回连接句柄
*/
int tcpservicelib::connectServer()
{
	try
	{
		m_tcpCtrl.flag = -1;
		int opt = 1;
		struct sockaddr_in servicetcp;
		bzero(&servicetcp, sizeof(servicetcp));
		servicetcp.sin_family = AF_INET;
		servicetcp.sin_port = htons(m_tcpCtrl.port);
		servicetcp.sin_addr.s_addr = inet_addr(m_tcpCtrl.localip); //INADDR_ANY;
		printf("localip=%s port=%d\n", m_tcpCtrl.localip, m_tcpCtrl.port);
		int addrlen = sizeof(servicetcp);
		m_tcpCtrl.fd = socket(AF_INET, SOCK_STREAM, 0);
		// 设置socket选项
		if (setsockopt(m_tcpCtrl.fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
		{
			perror("setsockopt");
			exit(EXIT_FAILURE);
		}
		// 绑定socket到地址和端口
		if (bind(m_tcpCtrl.fd, (struct sockaddr *)&servicetcp, sizeof(servicetcp)) < 0)
		{
			perror("bind failed");
			exit(EXIT_FAILURE);
		}
		if (listen(m_tcpCtrl.fd, 3) < 0)
		{
			perror("listen");
			exit(EXIT_FAILURE);
		}
		if ((new_socket = accept(m_tcpCtrl.fd, (struct sockaddr *)&servicetcp, (socklen_t *)&addrlen)) < 0)
		{
			perror("accept");
			exit(EXIT_FAILURE);
		}
		return m_tcpCtrl.fd;
	}
	catch (const std::exception &e)
	{
		std::cerr << e.what() << '\n';
	}
	catch (...)
	{
		cout << __FILE__ << " " << __func__ << " " << __LINE__ << " " << endl;
	}
}
/*
*函数名:	   reconnectServer()
*函数功能描述: 重连服务器
*函数参数:	   无
*函数返回值:   返回连接句柄
*/
int tcpservicelib::reconnectServer()
{
	if (m_tcpCtrl.fd > 0)
	{
		shutdown(m_tcpCtrl.fd, SHUT_RDWR); //关闭链接
		close(m_tcpCtrl.fd);
	}
	m_tcpCtrl.fd = -1;
	m_tcpCtrl.flag = -1;

	cout << __FILE__ << " " << __func__ << " " << __LINE__ << endl;

	return connectServer();
}
/*
*函数名:	   readdata(char *rbuf,int *rlen)
*函数功能描述: tcp链接监听读取
*函数参数:	   参数1char*rbuf,接收数据，参数2，int *rlen,接收数据长度
*函数返回值:   返回值无
*/

int tcpservicelib::readdata(char *rbuf, int *rlen)
{

#if 1
	int ret = 0;
	int len = 0;
	int max_fd = 0;
	//	char cbuf[256] = {0};
	fd_set rfdsNet, rfdsNet2;
	struct timeval timeout;
	struct sockaddr_in servicetcp;
	int addrlen = sizeof(servicetcp);

	timeout.tv_sec = 5;
	timeout.tv_usec = 0;

	FD_ZERO(&rfdsNet2);
	FD_SET(m_tcpCtrl.fd, &rfdsNet2);
	max_fd = 0;
	max_fd = m_tcpCtrl.fd + 1;
	ret = select(max_fd, &rfdsNet2, NULL, NULL, &timeout);
	if (ret > 0)
	{
		if (FD_ISSET(m_tcpCtrl.fd, &rfdsNet2))
		{
			if ((new_socket = accept(m_tcpCtrl.fd, (struct sockaddr *)&servicetcp, (socklen_t *)&addrlen)) < 0)
			{
				//perror("accept");
				//exit(EXIT_FAILURE);
			}
		}
	}

	if ((new_socket < 0))
	{
		sleep(1);
		printf(" error tcp service read data\r\n");
		return -1;
	}

	FD_ZERO(&rfdsNet);
	FD_SET(new_socket, &rfdsNet);

	max_fd = 0;
	max_fd = new_socket + 1;
	//设置句柄让内核监听
	ret = select(max_fd, &rfdsNet, NULL, NULL, &timeout);
	switch (ret)
	{
	case -1:

		//  printf("##########\r\n");
		perror("uart select");
		//printf("##########\r\n");
		m_tcpCtrl.flag = -1;

		break;

	case 0: /*printf("time out\r\n")*/
			//cout<<__func__<<" "<<__LINE__<<" timeout "<<endl;
		break;

	default:

		//FD_ISSET(fd, &set); /*在调用select()函数后，用FD_ISSET来检测fd在fdset集合中的状态是否变化返回整型，当检测到fd状态发生变化时返回真，否则，返回假（0）*/
		if (FD_ISSET(new_socket, &rfdsNet))
		{

			len = recv(new_socket, rbuf, max_size, 0);

			// 接受客户端连接，并返回新的socket描述符
			//len =read(new_socket, rbuf, len);
			//printf("\nrece data-----:%s\n", rbuf);
			*rlen = len;
			//cout<<__func__<<" "<<__LINE__<<" len "<<len<<" :"<<rbuf<<endl;
			if (len == 0) //网络已经断开了，需要重连
			{
				m_tcpCtrl.flag = -1;
				return -1;
			}
		}
	}
	return ret;
#endif
	return 0;
}

/*
*函数名:	   senddata(char* buf, int len)
*函数功能描述: 服务端给客户端发送函数
*函数参数:	   参数1 char*buf,发送的数据指针，参数2，int len,发送数据长度)
*函数返回值:  无
*/

int tcpservicelib::senddata(char *msg, int len)
{

	//send_state=1;

	int ret = -1;
	ret = send(new_socket, msg, len, 0);
	return ret;

	//	printf("********** %d %d\r\n",m_tcpCtrl.flag,m_tcpCtrl.fd);
	if (new_socket > 0)
	{
		int value;
		ioctl(new_socket, SIOCOUTQ, &value);

		if ((value + len) < 1024 * 6)
		{
			/*
		防止网卡缓存占满后出现死锁
		策略:1.检查缓存占用大小
		*/
			ret = send(new_socket, msg, len, 0);

			if (ret == -1)
				m_tcpCtrl.flag = -1;
		}
	}

	return ret;
}
