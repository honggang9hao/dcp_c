
#include "device2.h"
#include "GpioControl.h"
#include "command_list.h"

using namespace std;
/*
 device2 有可能接的是基测箱，有可能接的是本地调试串口
 */
extern int command_index;
device2::device2(string dev, int baud, int uartNo)
{

  devtype = DEV_UNKNOWN;
  m_uart_info.uartno = uartNo;
  m_uart_info.baud = baud;
  m_uart_info.uartno = uartNo;

  init(dev, baud, m_uart_info.uartno);

  m_new_data_in_t.received_flag = false;
}
device2::~device2()
{

  m_uart_lib.closedev();
}
void device2::init(string dev, int baud, int uartno)
{
  gpio_file_create(MT1310_VCC_RX_CTR);
  gpio_set_dir(MT1310_VCC_RX_CTR, 1); //MT1310_VCC_RX_CTR
  gpio_set_value(MT1310_VCC_RX_CTR, 1);
  memset(buf, 0, sizeof(buf));
  buflen = 0;
  int ret = m_uart_lib.opendev((char *)dev.c_str(), baud, 8, 'N', 1, uartno);

  cout << "[DEBUG]" << __FILE__ << " " << __func__ << " " << __LINE__ << " "
       << " uartno:" << uartno << " baud:" << baud << " fd:" << ret << endl;

  m_BDsend.SendID = 14990121; //测试
  m_BDsend.Freq = 3;          //1-5 l0-l4
  m_BDsend.ConfirmMode = 1;   //入站确认模式 1 不需要确认 2 需要确认
  m_BDsend.DataType = 2;      //数据编码类型 1 汉字 2 代码 3 混编 4 压缩汉字 5压缩代码
}

void device2::processmsg(U8 *data, int len)
{

#if 1
  char rbuf[512];
  int rlen;

  U16 valid_msglen = 0;

  if (len < 4)
    return;

  if (data[0] == 0x7F && data[1] == 0xFF && data[2] == 0xFF)
  {
    //  printf("MBM received:\r\n");
    //    for(int i=0;i<len;i++)
    //   {
    //     printf(" %02x",data[i]);
    //   }
    //   printf("\r\n");

    devtype = DEV_BMB; //基测箱确定
  }
  if (data[0] == 0x10 && data[1] == 0x02 && data[len - 2] == 0x10 && data[len - 1] == 0x03)
  {
    printf("SONDE received:\r\n");
    for (int i = 0; i < len; i++)
    {
      printf(" %02x", data[i]);
    }
    printf("\r\n");

    devtype = DEV_BMB; //基测箱确定
  }

  if (devtype == DEV_UNKNOWN)
  {
    m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = 0;

    rlen = rec_pkt_deal((char *)data, rbuf);
    writecmd(rbuf, rlen);
    //cout<<"command return: "<<rbuf<<endl;
    if (command_index != 0xFF)
    {
      devtype = DEV_COMMANDER; //接的是上位机调试串口

      if (m_tmpdata_t.m_ex_cmd_t.sender.cmd_len > 0) //如果接收到需要转发的指令
      {
        m_tmpdata_t.m_ex_cmd_t.sender.uart_no = m_uart_info.uartno;
        m_tmpdata_t.m_ex_cmd_t.sender.fill = true;
      }
    }
  }
  else if (devtype == DEV_COMMANDER) //如果已经确定是接的上位机调试串口
  {
    m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = 0;
    rlen = rec_pkt_deal((char *)data, rbuf);
    writecmd(rbuf, rlen);
    if (m_tmpdata_t.m_ex_cmd_t.sender.cmd_len > 0) //如果接收到需要转发的指令
    {
      m_tmpdata_t.m_ex_cmd_t.sender.uart_no = m_uart_info.uartno;
      m_tmpdata_t.m_ex_cmd_t.sender.fill = true;
    }
  }
  else if (devtype == DEV_BMB) //基测箱
  {
    //看是否是实时输出的基测数据

    if (data[0] == 0x7F && data[1] == 0xFF && data[2] == 0xFF)
    {
      if (data[3] == 0xF0)
      {
        //解析出温湿度气压数据
        short T, U, P;
        T = data[4] | data[5] << 8;
        P = data[6] | data[7] << 8;
        U = data[8];
        m_recieve_bmb_info_t.T = T;
        m_recieve_bmb_info_t.U = U;
        m_recieve_bmb_info_t.P = P;

        printf("\r\n\r\nBMB data T:%d P:%d U:%d\r\n\r\n", T, P, U);
        creat_dictionary_ascii(devtype);
        rlen = 0;
        rlen = snprintf(msg, sizeof(msg), "%d %d %d :", RPC_MSG_TYPE_UART_DATA, m_uart_info.uartno, dictionary_len);
        memcpy(msg + rlen, dictionary_tmp, dictionary_len);
        rlen += strlen(dictionary_tmp);

        string string_1(msg, rlen); //得用构造函数的方式去转换，char* 转 string
        m_new_data_in_t.data = string_1;
        m_new_data_in_t.received_flag = true;
      }
      else
      {
        processmsg_bmb_ack(data, len);
      }
    }
    if (data[0] == 0x10 && data[1] == 0x02 && data[len - 2] == 0x10 && data[len - 1] == 0x03)
    {
      processmsg_sonde_ack(data, len);
    }
  }

#else
  memset(msg, 0, 512);
  rlen = 0;
  rlen = sprintf(msg, "%01d %03d %01d :", RPC_MSG_TYPE_UART_DATA, uartno, len);
  memcpy(msg + rlen, data, len);
  rlen += len;

  if (m_new_data_in_t.received_flag == true)
    return;                   //还有没有处理的，返回，不做任何处理
  string string_1(msg, rlen); //得用构造函数的方式去转换，char* 转 string
  m_new_data_in_t.data = string_1;
  m_new_data_in_t.received_flag = true;
#endif
}
void device2::writecmd(char *data, int len)
{

  m_uart_lib.senddata((char *)data, len);
}
void device2::check_dev_type()
{
  U8 cmd[12];
  int rlen;
  static int cc = 0;
  if (cc++ < 10 && devtype == DEV_UNKNOWN)
  {

    querry_bmb_id(cmd, rlen);
    writecmd((char *)cmd, rlen);
  }
}
void device2::querry_bmb_id(U8 *rbuf, int &len)
{
  int index = 0;
  U8 device_addr = 0x50; //基测箱地址
  U8 command = 0x12;     //查询站点编号
  U8 sum = 0;
  rbuf[index++] = 0x7F;
  rbuf[index++] = 0xFF;
  rbuf[index++] = 0xFF;
  rbuf[index++] = 0;
  rbuf[index++] = 0x03; //往后的所有长度,包括校验码
  rbuf[index++] = device_addr;
  rbuf[index++] = command;
  sum = 255 - calc_sum(rbuf + 3, index - 3) + 1;
  rbuf[index++] = sum;
  len = index;
}
void device2::processmsg_bmb_ack(U8 *data, int len)
{

  if (data[0] == 0x7F && data[1] == 0xFF && data[2] == 0xFF)
  {

    if (data[3] == 0xEB) //获取到探空仪编号
    {
      // long int snode_no=data[4]<<24|data[5]<<16|data[6]<<8|data[7];
      char snode_no[16]; //bcd码表示
      snprintf(snode_no, 16, "%02X%02X%02X%02X", data[4], data[5], data[6], data[7]);
      m_tmpdata_t.m_ex_cmd_t.acker.data_len = snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data), "<SONDE_NUM,%s,%03d,%s>\r\n", "YSND", m_defpam_t.baseinfo.id, snode_no);
      m_tmpdata_t.m_ex_cmd_t.acker.fill = true;
    }
  }
}
void device2::processmsg_sonde_ack(U8 *data, int len)
{

  U8 ack = data[3];

  if (data[0] == 0x10 && data[1] == 0x02 && data[len - 2] == 0x10 && data[len - 1] == 0x03)
  {

    if (data[2] == 0x02) //设置探空仪频点反馈
    {

      m_tmpdata_t.m_ex_cmd_t.acker.data_len = snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data), "<SONDE_FREQ,%s,%03d,%c>\r\n", "YSND", m_defpam_t.baseinfo.id, (ack == 0x01) ? 'T' : 'F');
      m_tmpdata_t.m_ex_cmd_t.acker.fill = true;
    }
    else if (data[2] == 0x08) //查询探空仪频点反馈
    {
      int freq = data[3] | data[4] << 8;
      cout << " read sonde freq " << freq << endl;
      long int freq1;
      freq1 = freq - 1 + 400000; //KHZ
      freq1 = freq1 * 1000;      //HZ
      m_tmpdata_t.m_ex_cmd_t.acker.data_len = snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data), "<SONDE_FREQ,%s,%03d,%u>\r\n", "YSND", m_defpam_t.baseinfo.id, freq1);
      m_tmpdata_t.m_ex_cmd_t.acker.fill = true;
    }
    else if (data[2] == 0x04) //设置探空仪空口速率
    {

      m_tmpdata_t.m_ex_cmd_t.acker.data_len = snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data), "<SONDE_BAUD,%s,%03d,%c>\r\n", "YSND", m_defpam_t.baseinfo.id, (ack == 0x01) ? 'T' : 'F');
      m_tmpdata_t.m_ex_cmd_t.acker.fill = true;
    }
    else if (data[2] == 0x0A) //查询探空仪频点反馈
    {
      int pam = data[3];
      int baud = 0;
      if (pam == 0)
        baud = 2400;
      else if (pam == 1)
        baud = 4800;
      else if (pam == 2)
        baud = 9600;

      m_tmpdata_t.m_ex_cmd_t.acker.data_len = snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data), "<SONDE_BAUD,%s,%03d,%d>\r\n", "YSND", m_defpam_t.baseinfo.id, baud);
      m_tmpdata_t.m_ex_cmd_t.acker.fill = true;
    }
    else if (data[2] == 0xF7) //设置探空仪发射功率
    {

      m_tmpdata_t.m_ex_cmd_t.acker.data_len = snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data), "<SONDE_TRANSPOWER,%s,%03d,%c>\r\n", "YSND", m_defpam_t.baseinfo.id, (ack == 0x01) ? 'T' : 'F');
      m_tmpdata_t.m_ex_cmd_t.acker.fill = true;
    }
    else if (data[2] == 0xD2) //查询探空仪发射功率
    {
      int pam = data[3];

      m_tmpdata_t.m_ex_cmd_t.acker.data_len = snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data), "<SONDE_TRANSPOWER,%s,%03d,%d>\r\n", "YSND", m_defpam_t.baseinfo.id, pam);
      m_tmpdata_t.m_ex_cmd_t.acker.fill = true;
    }
    else if (data[2] == 0xEE) //重启探空仪
    {
      int pam = data[3];

      m_tmpdata_t.m_ex_cmd_t.acker.data_len = snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data), "<SONDE_RESET,%s,%03d,%c>\r\n", "YSND", m_defpam_t.baseinfo.id, (ack == 0x01) ? 'T' : 'F');
      m_tmpdata_t.m_ex_cmd_t.acker.fill = true;
    }
  }
}

void device2::creat_dictionary_ascii(int devtype)
{
  static int data_num = 3;
  static int status_num = 1;
  static int len = 0;
  if (devtype == DEV_BMB)
  {
    data_num = 3;
    status_num = 1;
    len = 0;
    len = snprintf(dictionary_tmp, sizeof(dictionary_tmp), "BG,001,%05s,%s,%03d,%03d,%02d,GDA,%d,GDB,%d,GDC,%d",
                   m_defpam_t.baseinfo.qz, "YBMB", 1, data_num, status_num,
                   m_recieve_bmb_info_t.T, m_recieve_bmb_info_t.U, m_recieve_bmb_info_t.P);
    len += sprintf(dictionary_tmp + len, ",990,z,0,");

    int sum = 0;

    for (int i = 0; i < len; i++)
      sum += dictionary_tmp[i];

    len += snprintf(dictionary_tmp + len, sizeof(dictionary_tmp), "%04d,ED", sum % 10000);
    dictionary_len = len;
  }
}
void device2::_run()
{
  char info[128];
  memset(info, 0, 128);
  sprintf(info, "%s %s %u\n", __FILE__, __func__, pthread_self());
  log_add(LOG_DIR, INFO, info);
  while (1)
  {
    usleep(200);
    m_uart_lib.readdata(buf, &buflen);
    if (buflen > 0)
    {
      //printf("BD =%s\n", buf);
      //m_uart_lib.senddata("AAAAAABBBBBBB\n", 14);
      //usleep(1000 * 100);

      buflen = 0;
      memset(buf, 0, sizeof(buf));
    }
  }
}
void device2::BDsendFrame(char *data)
{
  char sendbuf1[1520];
  char sendbuf2[1520];
  char check = 0;
  uint32_t len = 0;
  sprintf(sendbuf1, "CCTCQ,%d,%d,%d,%d,%s*%d", m_BDsend.SendID, m_BDsend.Freq, m_BDsend.ConfirmMode, m_BDsend.DataType, data);
  len = strlen(sendbuf1);
  for (size_t i = 0; i < len; i++)
  {
    check ^= sendbuf1[i];
  }
  sprintf(sendbuf2, "%s*%02d", sendbuf1, check);
  writecmd(sendbuf2, strlen(sendbuf2));
}
