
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
#include <pthread.h>
#include <iostream>
#include <string>
#include <vector>

#include "udp_lib.h"
#include "../frame/sys_init.h"
#include <arpa/inet.h>

/*
udp 底层通信模块，实现监听udp端口，当做服务端，完成数据收发
 */
/*
构造函数
模块初始化
*/
udplib::udplib()
{

  max_buf_len = 256;
  server_fd = -1;
}
/*
析构函数
功能：关闭句柄，释放资源
*/
udplib::~udplib()
{
  if (server_fd > 0)
    close(server_fd);
}
/*
*函数名:	    init( int port)
*函数功能描述: udp服务端初始化函数
*函数参数:	   参数1 port 监听端口号
*函数返回值:  无
*/
void udplib::init(int port)
{

  int ret;
  struct sockaddr_in ser_addr;
  printf("create socket \n");
  server_fd = socket(AF_INET, SOCK_DGRAM, 0);
  if (server_fd < 0)
  {
    printf("create socket fail!\n");
    return;
  }

  memset(&ser_addr, 0, sizeof(ser_addr));
  ser_addr.sin_family = AF_INET;
  ser_addr.sin_addr.s_addr = inet_addr("255.255.255.255"); //INADDR_ANY
  ser_addr.sin_port = htons(port);
  const int opt = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_BROADCAST, (char *)&opt, sizeof(opt)) < 0)
  {
    printf("create socket fail!\n");
    return;
  }
  ret = bind(server_fd, (struct sockaddr *)&ser_addr, sizeof(ser_addr));
  if (ret < 0)
  {
    printf("socket bind fail!\n");
  }
  printf("create socket OK! port %d\n", port);
  return;
}
/*
*函数名:	   readdata(char *rbuf,int *rlen)
*函数功能描述: 服务端监听读取
*函数参数:	   参数1char*rbuf,接收数据，参数2，int *rlen,接收数据长度 
*函数返回值:   返回值无
*/
void udplib::readdata(char *rbuf, int *rlen)
{

  socklen_t len;
  int count = 0, ret;

  //  struct sockaddr_in client_addr;

  struct timeval timeout;
  fd_set fds;

  if (server_fd <= 0)
  {
    *rlen = 0;
    sleep(10);
    perror("udp timeout ,return\r\n");
    return;
  }

  FD_ZERO(&fds);
  FD_SET(server_fd, &fds);

  timeout.tv_sec = 30;
  timeout.tv_usec = 0;

  memset(rbuf, 0, max_buf_len);
  len = sizeof(client_addr);
  *rlen = 0;

  // cout<<"select start";
  ret = select(server_fd + 1, &fds, NULL, NULL, &timeout);

  client_addr.sin_addr.s_addr = inet_addr("255.255.255.255");
  //cout<<"select start end,ret:"<<ret<<endl;
  if (FD_ISSET(server_fd, &fds))
    count = recvfrom(server_fd, rbuf, max_buf_len, 0, (struct sockaddr *)&client_addr, &len); //(struct sockaddr*)&client_addr, &len
  if (count == -1)
  {
    perror("recieve data fail!\n");
    return;
  }
  //  printf("\nAAAAAAA--------port:%d\n",len);
  //  for (size_t i = 0; i < len; i++)
  //  {
  //    printf("%02x",rbuf);
  //  }
  //  printf("\n");

  *rlen = count;
  // cout<<"client_addr "<< client_addr.sin_port;
  // U8 ip[4];
  // ip[0]=(client_addr.sin_addr.s_addr&0xFF000000)>>24;
  // ip[1]=(client_addr.sin_addr.s_addr&0xFF0000)>>16;
  // ip[2]=(client_addr.sin_addr.s_addr&0xFF00)>>8;
  // ip[3]=(client_addr.sin_addr.s_addr&0xFF);
  // printf(" client ip %d.%d.%d.%d\r\n",ip[0],ip[1],ip[2],ip[3]);

#if 0
    bool recordedflag=false; 
		for(int i = 0;i<4;i++)
		{
			
			if(client_addr_user[i].sin_port == client_addr.sin_port && client_addr_user[i].sin_addr.s_addr ==client_addr.sin_addr.s_addr)
			{
			recordedflag=true;
      return;
			}
    }
    if(recordedflag ==false)
    {
      for(int i = 0;i<4;i++)
     { 
       if(client_addr_user[i].sin_port==0xFFFF)
       {
        client_addr_user[i]= client_addr;
        recordedflag=true;
        return;
       }
     }
     if(recordedflag ==false)
     {
       static int client_index=0;
      // printf("client_index :%d\n",client_index);

        client_addr_user[client_index++]= client_addr;
       if(client_index>=4)
       client_index=0;
     }
      
    }
#endif
}
/*
*函数名:	   senddata(char* buf, int len)
*函数功能描述: 服务端给客户端发送函数
*函数参数:	   参数1 char*buf,发送的数据指针，参数2，int len,发送数据长度)
*函数返回值:  无
*/
void udplib::senddata(char *buf, int len)
{
  client_addr.sin_addr.s_addr = inet_addr("255.255.255.255"); //广播回复
  //printf("command : 255.255.255.255\n");
  if (server_fd > 0)
    sendto(server_fd, buf, len, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
  // cout<<__func__<<" "<<__LINE__<<" len:"<<len<<endl;
}
