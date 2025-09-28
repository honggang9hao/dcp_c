
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <sys/ipc.h>
#include <sys/vfs.h> //磁盘信息
#include <sys/shm.h> //共享内存
#include <sys/signal.h>
#include <sys/msg.h>
#include <sys/socket.h>
#include <sys/io.h>
#include <sys/sem.h> //信号量

//#include       <linux/serial.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <string.h>
#include <time.h>
#include <getopt.h>
//#include	   <linux/rtc.h>
#include <ctype.h>
#include <signal.h>
#include <netdb.h>
#include <netinet/in.h>
#include <dirent.h>    //目录结构信息。
#include <pthread.h>   //线程调用
#include <semaphore.h> //互斥操作 sem

#include <math.h> //使用数学公式编译的时候加上 -lm
#include <string>
#include "rpc_server.h"

extern s_defpam_t m_defpam_t;
extern s_tmpdata_t m_tmpdata_t;
rpc_server::rpc_server()
{
  m_dcp_datalen = 0;
}
void rpc_server::_run()
{
  //一直监听串口指令 并将接收到的指令推送到信息处理中心
  char info[128];
  memset(info, 0, 128);
  sprintf(info, "%s %s %u\n", __FILE__, __func__, pthread_self());
  //log_add(LOG_DIR, INFO, info);

  while (1)
  {
    check_module_msg();
    usleep(100);
  }
}
void rpc_server::process_cmd(U8 *buff, int len)
{
  int devno;   //获取到的设备号，如串口设备号
  int msgtype; //数据类型，串口数据，还是tcp数据
  char tmpbuf[4096];

  if (m_mode == 1)
  { //4G
    memset(tmpbuf, 0x00, 4096);
    //SendFrame(len, m_mode);
    //memcpy(tmpbuf, m_sendheadstrut.Head, 16);
    //printf("4G send =%d\n", len);
    memcpy(&tmpbuf[0], buff, len);
    //printf("4G len=%d send =%s\n", len, tmpbuf);
    if (len > 0)
    {
      p_tcpclient_t->writecmd((char *)tmpbuf, len + 16);
    }
  }
  else if (m_mode == 3)
  { //DCP
    if ((m_dcp_datalen + len) >= 4096)
    {
      printf(" ERROR DCP DATA OUT !!\n");
      m_dcp_datalen = 0;
      memset(m_dcpbuf, 0x00, 4095);
      return;
    }

    if (device0_t->m_Dcp_SD_Flag)
    {

      device0_t->m_Dcp_SD_Flag = 0;
      m_dcp_datalen = 0;
      memset(m_dcpbuf, 0x00, 4095);
    }
    else
    {
      memcpy(&m_dcpbuf[m_dcp_datalen], buff, len);
      m_dcp_datalen += len;
      printf("dcp_datalen=%d \n", m_dcp_datalen);
    }
  }
  else if (m_mode == 2)
  { //北斗
  }
}

void rpc_server::decode_server_pkg(U8 *msg, U16 msglen)
{

  U16 valid_msglen = msg[3] * 256 + msg[4]; //高字节在前，低字节在后
  U8 device_addr = msg[5];
  U8 device_cmd = msg[6];
  U8 device_cmddata[256];
  U8 device_cmddatalen = valid_msglen - 3;
  U8 check_sum = msg[msglen - 1];

  U8 calced_sum = calc_sum(msg + 3, msglen - 4);

  if ((255 - calced_sum + 1) == check_sum)
    printf("check sum ok\r\n");
  else if (check_sum == 0)
  {
    printf("check sum --no check\r\n");
  }
  else
    return;
  memset(device_cmddata, 0, 256);
  memcpy(device_cmddata, msg + 7, device_cmddatalen);

  printf(" device_cmddatalen :%02x\r\n", device_cmddatalen);
  printf(" device_addr :%02x\r\n", device_addr);
  printf(" device_cmd :%02x\r\n", device_cmd);
  printf(" check_sum :%02x\r\n", check_sum);

  for (int i = 0; i < device_cmddatalen; i++)
    printf(" cmd ,%d %02x\r\n", i, device_cmddata[i]);
}

void rpc_server::check_module_msg()
{
  new_msg_in.clear();
  p_servicea_t->check_msg(new_msg_in);
  if (new_msg_in.length() > 0)
  {
    process_cmd((U8 *)new_msg_in.c_str(), new_msg_in.length());
    new_msg_in.clear();
  }
  device2_t->check_msg(new_msg_in);
  if (new_msg_in.length() > 0)
  {
    process_cmd((U8 *)new_msg_in.c_str(), new_msg_in.length());
    new_msg_in.clear();
  }
  if (m_mode == 3) //检测到dcp sd> 立刻发送
  {
    if (device2_t->m_Dcp_SD_Flag == 1) //dcp bufr气象数据
    {
      char buf[256];
      uint16_t length;
      uint32_t addr;
      printf("\n--------5 min data bufr ok\n");
      device2_t->check_dcpmsg(buf, &length);
      memcpy(&addr, buf, 4);
      device0_t->DCPSend(10, addr, (uint8_t *)&buf[4]); //测试提前10秒发送
      device2_t->m_Dcp_SD_Flag = 0;
      for (size_t i = 0; i < length; i++)
      {
        printf("%02x", buf[i]);
      }
      //process_cmd((U8 *)new_msg_in.c_str(), 0);
    }
  }

  new_msg_in.clear();
}

void rpc_server::check_ex_cmd()
{

  static time_t tnow = getsysTime_seconds();

  //如果有设备的反馈了，这里需要返回到发送者
  if (m_tmpdata_t.m_ex_cmd_t.acker.fill == true)
  {
    //  cout<<" m_tmpdata_t.m_ex_cmd_t.sender.uart_no "<<m_tmpdata_t.m_ex_cmd_t.sender.uart_no<<endl;
    if (m_tmpdata_t.m_ex_cmd_t.sender.uart_no == 10) //是网口下发的
    {
      cout << "send exchange data ack "
           << " to tcp server " << m_tmpdata_t.m_ex_cmd_t.acker.data << endl;

      if (m_tmpdata_t.misc_t.command_from_web_index >= 0)
        m_tmpdata_t.m_ex_cmd_t.acker.data_len += sprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data + m_tmpdata_t.m_ex_cmd_t.acker.data_len, "INDEX:%d", m_tmpdata_t.misc_t.command_from_web_index);

      p_tcpclient_t->writecmd((char *)m_tmpdata_t.m_ex_cmd_t.acker.data, m_tmpdata_t.m_ex_cmd_t.acker.data_len);
    }
    else //串口下发的，需要去检查哪一个是通信口
    {
    }

    m_tmpdata_t.m_ex_cmd_t.acker.data_len = 0;
    m_tmpdata_t.m_ex_cmd_t.acker.fill = false;

    m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = 0; //发送的参数也得在这里给赋值初始化一次
    m_tmpdata_t.m_ex_cmd_t.sender.fill = false;
  }

  if (m_tmpdata_t.m_ex_cmd_t.sender.fill == true)
  {

    if ((getsysTime_seconds() - tnow) <= 1)
      return; //在一秒以内，不能再次处理，必须延时等待
    tnow = getsysTime_seconds();

    if (m_tmpdata_t.m_ex_cmd_t.sender.sendCounter < 3)
    {
      m_tmpdata_t.m_ex_cmd_t.sender.sendCounter++;
    }
    else
    {
      m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = 0;
      m_tmpdata_t.m_ex_cmd_t.sender.fill = false;
      //如果超时了，就得把超时的反馈到服务器或者调试端
      if (m_tmpdata_t.m_ex_cmd_t.sender.uart_no == 10) //是网口下发的
      {
        if (m_tmpdata_t.misc_t.command_from_web_index >= 0)
          m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response += sprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response + m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response, "INDEX:%d", m_tmpdata_t.misc_t.command_from_web_index);

        p_tcpclient_t->writecmd((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response);
      }
      else //串口下发的，需要去检查哪一个是通信口
      {
      }

      return;
    }
    //需要将此指令发送下去
    if (device0_t->devtype == m_tmpdata_t.m_ex_cmd_t.sender.target_type)
    {
      device0_t->writecmd((char *)m_tmpdata_t.m_ex_cmd_t.sender.cmd, m_tmpdata_t.m_ex_cmd_t.sender.cmd_len); //发送下去

      cout << "send exchange cmd "
           << " to dev 0:" << device0_t->devtype << endl;
    }

    printf("devtype:%d  target_type:%d \n", device0_t->devtype, m_tmpdata_t.m_ex_cmd_t.sender.target_type);
    for (int i = 0; i < m_tmpdata_t.m_ex_cmd_t.sender.cmd_len; i++)
      printf("%02x ", m_tmpdata_t.m_ex_cmd_t.sender.cmd[i]);
    printf("\r\n");
  }
}
/*
void rpc_server::SendFrame(uint16_t len, char type)
{
  m_sendheadstrut.Head[0] = 0x35; //W
  m_sendheadstrut.Head[1] = 0x37; //
  m_sendheadstrut.Head[2] = 0x34; //G
  m_sendheadstrut.Head[3] = 0x37; //
  sprintf(&m_sendheadstrut.lenth[0], "%04x", len);

  //m_sendheadstrut.lenth[0] = 0x30;
  //m_sendheadstrut.lenth[1] = 0x30;
  //m_sendheadstrut.lenth[2] = 0x30;
  //m_sendheadstrut.lenth[3] = 0x30;

  sprintf(&m_sendheadstrut.type[0], "%02x", type);
  //m_sendheadstrut.type[0] = 0x30;
  //m_sendheadstrut.type[1] = 0x31;
  m_sendheadstrut.State_4G[0] = 0x34;
  m_sendheadstrut.State_4G[1] = 0x45;

  m_sendheadstrut.State_BD[0] = 0x34;
  m_sendheadstrut.State_BD[1] = 0x34;
  m_sendheadstrut.State_DCP[0] = 0x34;
  m_sendheadstrut.State_DCP[1] = 0x45;
}*/
