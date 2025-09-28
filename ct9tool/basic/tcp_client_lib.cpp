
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

#include "tcp_client_lib.h"
#include "../frame/sys_init.h"

/*
构造函数
模块初始化
*/
tcpclientlib::tcpclientlib(char *localip, char *sv, int port)
{
	memset(m_tcpCtrl.localip, 0, 128);
	strcpy(m_tcpCtrl.localip, localip);
	memset(m_tcpCtrl.sv, 0, 128);
	strcpy(m_tcpCtrl.sv, sv);
	m_tcpCtrl.port = port;

	m_tcpCtrl.fd = -1;
	m_tcpCtrl.flag = -1;

	max_size = 512;
	cout << __func__ << " " << __LINE__ << " "
		 << " sv:" << sv << " port:" << port << endl;
	connectServer();
}
/*
析构函数
功能：关闭句柄，释放资源
*/
tcpclientlib::~tcpclientlib()
{
}

/*
*函数名:	   connectServer()
*函数功能描述: 连接tcp服务器
*函数参数:	   无
*函数返回值:   返回连接句柄
*/
int tcpclientlib::connectServer()
{

	try
	{
		m_tcpCtrl.flag = -1;

		struct sockaddr_in clienttcp;

		bzero(&clienttcp, sizeof(clienttcp));
		clienttcp.sin_family = AF_INET;
		clienttcp.sin_port = htons(m_tcpCtrl.port);
		clienttcp.sin_addr.s_addr = inet_addr(m_tcpCtrl.sv);

		char head[64];
		memset(head, 0, 64);
		sprintf(head, "err:connect %s:%d ", m_tcpCtrl.sv, m_tcpCtrl.port);

		m_tcpCtrl.fd = socket(AF_INET, SOCK_STREAM, 0);
		if (m_tcpCtrl.fd < 0)
		{
			//perror(head);
			// printf("creat tcp sock failure!\n");
			return -1;
		}
		/*
		struct sockaddr_in localaddr;
		localaddr.sin_family = AF_INET;
		localaddr.sin_addr.s_addr = inet_addr(m_tcpCtrl.localip); //多网卡指定本地网卡
		localaddr.sin_port = 0;									  // Any local port will do
		bind(m_tcpCtrl.fd, (struct sockaddr *)&localaddr, sizeof(localaddr));
*/
		cout << __FILE__ << " " << __func__ << " " << __LINE__ << endl;
		if (connect(m_tcpCtrl.fd, (struct sockaddr *)&clienttcp, sizeof(clienttcp)) < 0)
		{
			close(m_tcpCtrl.fd);
			m_tcpCtrl.fd = -1;

			// printf("%s(%d)..........fd:%d",m_tcpCtrl.ip,m_tcpCtrl.port,m_tcpCtrl.fd);
			perror(head);
			return -1;
		}
		cout << __FILE__ << " " << __func__ << " " << __LINE__ << endl;
		m_tcpCtrl.flag = 1;

		{
			int keepalive = 1;	  // 开启keepalive属性
			int keepidle = 60;	  // 如该连接在60秒内没有任何数据往来,则进行探测
			int keepinterval = 5; // 探测时发包的时间间隔为5 秒
			int keepcount = 3;	  // 探测尝试的次数.如果第1次探测包就收到响应了,则后2次的不再发.
			int ret = setsockopt(m_tcpCtrl.fd, SOL_SOCKET, SO_KEEPALIVE, (void *)&keepalive, sizeof(keepalive));
			if (ret == SOCKET_ERROR)
				printf("Call setsockopt SO_KEEPALIVE error, errno is %d/n", errno);

			ret = setsockopt(m_tcpCtrl.fd, SOL_TCP, TCP_KEEPIDLE, (void *)&keepidle, sizeof(keepidle));
			if (ret == SOCKET_ERROR)
				printf("Call setsockopt TCP_KEEPIDLE error, errno is %d/n", errno);

			ret = setsockopt(m_tcpCtrl.fd, SOL_TCP, TCP_KEEPINTVL, (void *)&keepinterval, sizeof(keepinterval));
			if (ret == SOCKET_ERROR)
				printf("Call setsockopt TCP_KEEPINTVL error, errno is %d/n", errno);

			ret = setsockopt(m_tcpCtrl.fd, SOL_TCP, TCP_KEEPCNT, (void *)&keepcount, sizeof(keepcount));
			if (ret == SOCKET_ERROR)
				printf("Call setsockopt TCP_KEEPCNT error, errno is %d/n", errno);
		}
		printf("%s(%d)..........socket ok,fd:%d\n", m_tcpCtrl.sv, m_tcpCtrl.port, m_tcpCtrl.fd);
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
int tcpclientlib::reconnectServer()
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

int tcpclientlib::readdata(char *rbuf, int *rlen)
{
#if 1
	int ret = 0;
	int len = 0;
	int max_fd = 0;
	//	char cbuf[256] = {0};

	fd_set rfdsNet;
	struct timeval timeout;

	if ((m_tcpCtrl.fd < 0) || (m_tcpCtrl.flag < 0))
	{
		sleep(1);
		//printf(" error tcp client read data\r\n");
		return -1;
	}

	timeout.tv_sec = 5;
	timeout.tv_usec = 0;

	FD_ZERO(&rfdsNet);
	FD_SET(m_tcpCtrl.fd, &rfdsNet);

	max_fd = 0;
	max_fd = m_tcpCtrl.fd + 1;
	//设置句柄让内核监听
	ret = select(max_fd, &rfdsNet, NULL, NULL, &timeout);
	switch (ret)
	{
	case -1:

		printf("##########\r\n");
		//perror("uart select");
		//printf("##########\r\n");
		m_tcpCtrl.flag = -1;

		break;

		//case 0: /*printf("time out\r\n")*/
		//cout<<__func__<<" "<<__LINE__<<" timeout "<<endl;
		//	break;

	default:

		//FD_ISSET(fd, &set); /*在调用select()函数后，用FD_ISSET来检测fd在fdset集合中的状态是否变化返回整型，当检测到fd状态发生变化时返回真，否则，返回假（0）*/
		if (FD_ISSET(m_tcpCtrl.fd, &rfdsNet))
		{
			len = recv(m_tcpCtrl.fd, rbuf, max_size, 0);
			*rlen = len;
			//cout << __func__ << " " << __LINE__ << " len " << len << " :" << rbuf << endl;
			//printf("bbbbbbb=%d", len);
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

int tcpclientlib::senddata(char *msg, int len)
{

	//send_state=1;

	int ret = -1;
	//	printf("********** %d %d\r\n",m_tcpCtrl.flag,m_tcpCtrl.fd);
	if ((m_tcpCtrl.flag == 1) && (m_tcpCtrl.fd > 0))
	{
		int value;
		ioctl(m_tcpCtrl.fd, SIOCOUTQ, &value);

		if ((value + len) < 1024 * 6)
		{
			/*
		防止网卡缓存占满后出现死锁
		策略:1.检查缓存占用大小
		*/
			ret = send(m_tcpCtrl.fd, msg, len, 0);

			if (ret == -1)
				m_tcpCtrl.flag = -1;
		}
	}

	return ret;
}

int tcpclientlib::net_detect(char *net_name)
{
	char path[64];
	char value_str = -1;
	int fd = -1;
	snprintf(path, sizeof(path), "/sys/class/net/%s/carrier", net_name);
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		return -1;
	}
	if (read(fd, &value_str, 1) < 0)
	{
		close(fd);
		return -1;
	}
	close(fd);
	return atoi(&value_str);
}