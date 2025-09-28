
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

#include "../basic/basic_thread.h"
#include "../basic/basic_function.h"

#include "../frame/sys_init.h"
#include "../module/tcp_client.h"
#include "../module/tcp_command_client.h"
#include "../module/tcp_service.h"
#include "../module/device.h"
#include "../module/command_list.h"
#include "../module/device2.h"
#include "../module/web_service.h"
#include <assert.h>

using namespace std;

#pragma pack(1)
typedef struct
{
  char Head[4];
  char lenth[4];
  char type[2];
  char State_4G[2];
  char State_BD[2];
  char State_DCP[2];
} SendHeadStruct;
#pragma pack()

class rpc_server : public thread, public basiclibfunc
{
public:
  virtual void _run(); //

  rpc_server();

  ~rpc_server()
  {
  }

private:
  struct tm systime;
  long int millseconds;

public:
  void process_cmd(U8 *buff, int len);
  char data[3000];
  char m_dcpbuf[4096];
  int datalen;
  int m_dcp_datalen;   //数据长度
  char cmd_rbuf[3000]; //指令返回值
  int cmd_rlen;        //指令返回值长度
  uint8_t m_mode;      //1 4G 2 DCP 3 BD
  void decode_server_pkg(U8 *msg, U16 msglen);
  SendHeadStruct m_sendheadstrut;
  tcpclient *p_tcpclient_t;
  tcp_service *p_servicea_t;
  tcp_command_client *p_tcpcliencommand_t;
  device *device0_t;//
  device2 *device1_t;//北斗
  device *device2_t;
  void set_module(uint8_t mode, tcpclient *p1, tcp_service *p2, device *p3, device2 *p4, device *p5, tcp_command_client *p6) //,powerctrl *p2,cameractrl *p3,minisarctrl*p4);
  {
    p_tcpclient_t = p1;
    p_servicea_t = p2;
    device0_t = p3;
    device1_t = p4;
    device2_t = p5;
    p_tcpcliencommand_t = p6;
    m_mode = mode;
  }
  void check_module_msg();
  string new_msg_in;
  void check_ex_cmd(); //检查是否有需要交换的指令
  //void SendFrame(uint16_t len, char type);
};