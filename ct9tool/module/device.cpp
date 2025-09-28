
#include "device.h"
#include "../CWin/driver.h"
#include "CTool.h"
using namespace std;

device::device(int type, string dev, int baud, int uartNo)
{
  m_dev = dev;
  devtype = type;
  m_uart_info.uartno = uartNo;
  m_uart_info.baud = baud;
  m_uart_info.uartno = uartNo;
  init(dev, baud, uartNo);
  gpio_file_create(DCP_HD_AWAKEN);
  gpio_set_dir(DCP_HD_AWAKEN, 1);
  gpio_set_value(DCP_HD_AWAKEN, 0);
  if (devtype == DEV_QXHUADCP_1)
  {
    m_CT9.CT9SPIini();
    DCPGetInfo();
  }
}
device::~device()
{

  m_uart_lib.closedev();
}

void device::init(string dev, int baud, int uartno)
{

  memset(buf, 0, sizeof(buf));
  buflen = 0;
  int ret = m_uart_lib.opendev((char *)dev.c_str(), baud, 8, 'N', 1, uartno);

  cout << "[DEBUG]" << __FILE__ << " " << __func__ << " " << __LINE__ << " "
       << " uartno:" << uartno << " baud:" << baud << " fd:" << ret << endl;
  m_Dcp_SD_Flag = 0;
}

void device::writecmd(char *data, int len)
{
  m_uart_lib.senddata((char *)data, len);
  printf("\nDCP SEND:%s\n", data);

  for (size_t i = 0; i < len; i++)
  {
    printf("%02x", data[i]);
  }
}

void device::_run()
{
  static int p_getmindata_time = 0x00;
  CTool tmptool;
  //UserEntironmentInit();
  systime = getCurrentTime();
  p_getmindata_time = systime.tm_min;
  char rxbuf[2048];
  unsigned char iv[16] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
  char date[16] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
  u16 startpos = 0, endpos = 0;
  int dcpcode = m_defpam_t.baseinfo.DCPCODE;
  for (size_t i = 0; i < 6; i++)
  {
    m_qxinte.m_IDcpInterfaces.Set_Value((char *)iv, startpos + (i * 21), endpos + ((i + 1) * 21), dcpcode);
  }
  printf("encrypt iv:dcpcode=%d\n", dcpcode);
  for (size_t k = 0; k < 16; k++)
  {
    printf("%02x", iv[k]);
  }
  while (1)
  {
    usleep(1000);
    if (devtype == DEV_QXHUADCP_1)
    { //DCP设备
      m_uart_lib.readdata(buf, &buflen);
      if (buflen > 0)
      {
        printf("\nDCP ACK=%s\n", buf);
        //processmsg_pre((U8 *)buf, buflen);
        if (strstr(buf, "SD") != nullptr)
        {
          CTool tmptool;
          char dcpbuf[256] = {0}, sendbuf[256] = {0};
          uint16_t dcplen;

          g_Bsp_Ifile.ReadFileDCPData(dcpbuf);
          //sprintf(sendbuf, "AAXX%s=\r\n", dcpbuf);
          dcplen = tmptool.hexStringToByteArray(dcpbuf, sendbuf);
          dcpbuf[0] = 0xAC;
          dcpbuf[1] = 0xF3;
          dcpbuf[2] = 0xBD;
          dcpbuf[3] = 0x1A;
          dcpbuf[4] = 0x00;
          dcpbuf[5] = 0x80; //128
          struct tm dt = g_Bsp_Ifile.getCurrentTime();
          int value = dt.tm_year - 2016;
          m_qxinte.m_IDcpInterfaces.Set_Value(date, 0, 8, value);        //年
          m_qxinte.m_IDcpInterfaces.Set_Value(date, 8, 12, dt.tm_mon);   //月
          m_qxinte.m_IDcpInterfaces.Set_Value(date, 12, 17, dt.tm_mday); //日
          m_CT9.SM4init((unsigned char *)&date);
          memset(&sendbuf[113], 0x0F, 15); //不足补F,内容填充余数
          m_CT9.SM4Encrypt(iv, (unsigned char *)&sendbuf, (unsigned char *)&dcpbuf[6]);
          printf("encrypt data:\n");
          for (size_t k = 0; k < 128 + 6; k++)
          {
            printf("%02x", dcpbuf[k]);
          }
          //memcpy(&dcpbuf[6], sendbuf, 128);
          writecmd(dcpbuf, 128 + 6);
          printf("\nDCP OK dcplen=%d!\n", dcplen);
        }
        Agreement_hf(buf);
        /*
        if (UART_CheckFrame((uint8_t *)&buf, buflen) == true)
        {
          memcpy(&m_structRFrame.head, buf, buflen);
        }

        printf("DCP REV:\n");
        for (size_t i = 0; i < buflen; i++)
        {
          printf("%02x", buf[i]);
        }
        printf("\n");
        Agreement(&m_structRFrame);
        */
        buflen = 0;
        memset(buf, 0, sizeof(buf));
      }
      usleep(1000);
    }
    else if (devtype == DEV_QXHUAYUN_1)
    { //气象数据
      m_uart_lib.readdata(rxbuf, &buflen);
      if (buflen > 0)
      {
        /*       printf("length=%d\n", buflen);
        for (size_t i = 0; i < buflen; i++)
        {
          printf("%02d", rxbuf[i]);
        }
*/
        char temp[2048];
        int len;
        m_qxinte.QXZDTransform(rxbuf, buflen, temp, &len);
        msgdeal(temp, len);
        buflen = 0;
        memset(buf, 0, sizeof(buf));
      }
      systime = getCurrentTime();
      u_int32_t timeMin = systime.tm_min;
      if (timeMin != p_getmindata_time)
      { //
        p_getmindata_time = timeMin;
        printf("\nsend GETMINDATA!!\n", buf);
        m_uart_lib.senddata("GETMINDATA!\n\r", 11);
      }
      usleep(1000);
    }
  }
}
void device::msgdeal(char *buf, int len)
{
  if (len < 4096)
  {
    g_Bsp_Ifile.QxWrite(buf);
    m_new_data_in_t.data = buf;
    m_new_data_in_t.received_flag = true;
  }
  if (m_qxinte.m_MinRainCout == 4)
  { //5分钟数据bufr采集解析完成
    memcpy(m_dcp_data_in_t.BUFR, m_qxinte.m_BUFR, 222);
    m_dcp_data_in_t.length = 222;
    m_dcp_data_in_t.received_flag = true;
    m_qxinte.m_MinRainCout = 0;
    m_Dcp_SD_Flag = 1;
  }
  return;
}

void device::UserEntironmentInit()
{
  if (devtype == DEV_QXHUAYUN_1)
  {
    printf("send GETDEVICEID!\n\r", buf);
    m_uart_lib.senddata("GETDEVICEID!\n\r", 12);

    //char tests[200] = "LOGON,P0001,12345678901,G11200001006936357000201812060001064,2024-04-29,15:55:11";
    //msgdeal(tests, 80);
  }
}
/**************************************************************************
 函数原型：UART_SendFrame
 功能描述：发送一帧数据
 入口参数：msgtype=> 消息类型 ucFC=>功能码, ucLen=>帧长度, aData=>数据指针
 出口参数：FALSE=>缓冲非空, TRUE=>成功
**************************************************************************/
bool device::UART_SendFrame(uint8_t msgtype, uint8_t ucFC, uint16_t Len, uint8_t *aData) //发送一帧数据
{
  uint16_t crc;
  CTool tmptool;
  m_structSFrame.head[0] = 0xAA;
  m_structSFrame.head[1] = 0x55;

  m_structSFrame.serial++;
  m_structSFrame.msgtype = msgtype;
  m_structSFrame.FC = ucFC;
  m_structSFrame.Len = Len;
  memcpy(m_structSFrame.Data, aData, Len);
  tmptool.u16_LittletoBig((char *)&m_structSFrame.Len);
  crc = tmptool.crc16_usb((uint8_t *)&m_structSFrame, Len + 7);
  //printf("crc=%d", crc);
  tmptool.u16_LittletoBig((char *)&crc);

  memcpy(&m_structSFrame.Data[Len], &crc, 2);
  writecmd((char *)&m_structSFrame, Len + 9);

  return true;
}
bool device::UART_CheckFrame(uint8_t *pData, uint16_t len)
{
  uint16_t crc, rcrc;
  uint8_t buf[256];
  CTool tmptool;
  if (len > 256)
  {
    return false;
  }
  if (pData[0] != 0xAA || pData[1] != 0x55)
  {
    //printf("aaaaaaaa");
    return false;
  }

  memcpy(buf, pData, len);
  memcpy(&rcrc, &pData[len - 2], 2);

  crc = tmptool.crc16_usb(buf, len - 2);
  tmptool.u16_LittletoBig((char *)&crc);
  //printf("\nDCP check crc:%d, rcrc:%d\n", crc, rcrc);
  if (crc == rcrc) //比较CRC32
  {
    return true;
  }

  return false;
}
/**************************************************************************
 函数原型：UART_MessageAgreementInterpreter
 功能描述：通讯协议解释函数
 入口参数：无
 出口参数：无
**************************************************************************/
void device::Agreement(DCP_RAME_DATA *frame)
{
  uint8_t buf[10] = {0};
  uint8_t tempbuf[256] = {0};
  //接收一帧处理
  printf("\n msg type %d Command :%d \n", frame->msgtype, frame->FC);
  switch (frame->FC)
  {
  case 1: //设置时间返回
    if (frame->Data[0] == 0x01)
    {
      printf("\nDCP Setup OK \n");
    }
    break;
  case 2: //射频卡通知
    UART_SendFrame(0x04, 0x02, 1, buf);
    break;
  case 4: //设置参数返回
    if (frame->Data[0] == 0x01)
    {
      printf("\nDCP Setup OK \n");
    }

    break;
  case 6: //射频卡单元信息查询返回
    memcpy(&m_dcpinfo.State, frame->Data, 37);
    printf("\nstate :%d freq :%d Power :%d mode :%d \n", m_dcpinfo.State, m_dcpinfo.Freq, m_dcpinfo.Power, m_dcpinfo.Mode);
    //DCPSetup(401100625, 40, 1, 0);
    //DCPSend(10, 1, tempbuf);
    //DCPHeartSend();
    break;
  case 7: //射频卡单元控制返回
    break;
  case 8: //射频卡升级单元数据帧返回
    break;
  case 9: //射频卡升级单元结束帧返回
    break;
  default: //未定义功能码
    return;
  }
}
void device::Agreement_hf(char *redata)
{
  char tempbuf[256] = {"5253504d000d015f03180403111a0000000500\r\n"};
  //接收一帧处理
  printf("\n msg type %d Command :%d \n", redata);
  char *found = strstr(redata, "usname");
  if (found != NULL)
  {
    writecmd("#DT@2024#\r\n", 13);
  }
  found == NULL;
  found = strstr(redata, "password");
  if (found != NULL)
  {
    writecmd("*admin123*\r\n", 14);
  }
  found == NULL;
  found = strstr(redata, "login");
  if (found != NULL)
  {
    /*tempbuf[0] = 0x52; //head
    tempbuf[1] = 0x53;
    tempbuf[2] = 0x50;
    tempbuf[3] = 0x4d;
    tempbuf[4] = 0x00;
    tempbuf[5] = 0x0d;*/
    writecmd(tempbuf, 42);
  }
}
/**************************************************************************
 函数原型：DCPSend
 功能描述：DCP发送接口
 入口参数：time 发送时间 提前多少秒发送 addr 地址  data数据
 出口参数：无
**************************************************************************/
void device::DCPSend(uint32_t time, uint32_t addr, uint8_t *data)
{
  /*
  uint8_t tmpbuf[256];
  uint32_t sectmp1 = 0;
  struct tm dt = getCurrentTime();
  dt.tm_year = dt.tm_year - 1900;
  dt.tm_mon = dt.tm_mon - 1;
  sectmp1 = mktime(&dt);

  //printf("sectmp1=%u  \n", sectmp1);
  //uint32_t sectmp = 62125920000 + 28800; //1970 1 1 8:00:00
  sectmp1 = sectmp1 - 28800 + time;
  //printf("sectmp1=%u  \n", sectmp1);
  CTool tooltmp;
  tooltmp.Int_BigtoLittle((char *)&sectmp1);
  tooltmp.Int_BigtoLittle((char *)&addr);

  memcpy(tmpbuf, &sectmp1, 4);
  memcpy(&tmpbuf[4], &addr, 4);
  memcpy(&tmpbuf[8], data, 222); //发送字节数
  UART_SendFrame(0x02, 0x01, 222 + 8, tmpbuf);*/
  DCPdataInsetfile((char *)&data[21], 113);
}
void device::DCPdataInsetfile(char *data, uint16_t length)
{
  char dcpbcd[512];
  CTool tooltmp;
  tooltmp.bytes_to_hexstr(data, length, dcpbcd);
  printf("dcp=%s\n", data);
  g_Bsp_Ifile.DcpWrite(dcpbcd);
}
/**************************************************************************
 函数原型：DCPSetup
 功能描述：DCP设置接口
 入口参数：freq 频率 401099875～401399125Hz power：发射功率 dBm mode：发送模式 0单载波 1数据调制 time：单载波时长 s
 出口参数：无
**************************************************************************/
void device::DCPSetup(uint32_t freq, uint8_t power, uint8_t mode, uint8_t time)
{
  uint8_t tmpbuf[256];
  CTool tooltmp;
  tooltmp.Int_BigtoLittle((char *)&freq);
  memcpy(tmpbuf, &freq, 4);
  tmpbuf[4] = power;
  tmpbuf[5] = mode;
  tmpbuf[6] = time;
  UART_SendFrame(0x02, 0x04, 7, tmpbuf);
}
/**************************************************************************
 函数原型：DCPSetup
 功能描述：DCP设置接口
 入口参数：freq 频率 401099875～401399125Hz power：发射功率 dBm mode：发送模式 0单载波 1数据调制 time：单载波时长 s
 出口参数：无
**************************************************************************/
void device::DCPGetInfo(void)
{
  //uint8_t tmpbuf[256];
  //UART_SendFrame(0x02, 0x06, 0, tmpbuf);
  //修改为华风IO激活
  gpio_set_value(DCP_HD_AWAKEN, 1);
  usleep(600);
  gpio_set_value(DCP_HD_AWAKEN, 0);
}
void device::DCP_Awaken(void)
{
  gpio_set_value(DCP_HD_AWAKEN, 1);
  DCPGetInfo();
}
/**************************************************************************
 函数原型：DCPHeartSend
 功能描述：DCP心跳发送接口
 入口参数：无
 出口参数：无
**************************************************************************/
void device::DCPHeartSend(void)
{
  IDcpInterfaces tmpdcp;
  char sendbuf[200];

  memcpy(&m_DcpHeart.StateNO, m_defpam_t.baseinfo.devtype, 8); //站标识
  printf("stateno=%s", m_defpam_t.baseinfo.devtype);
  m_DcpHeart.State = 0;                  //工作状态
  m_DcpHeart.BoardVoltage = 125;         //主板电压
  m_DcpHeart.BoardTemperature = 402;     //主板温度
  m_DcpHeart.BoardBattery = 1913;        //电池电量
  m_DcpHeart.Sim4GState = 0x00;          //4G状态
  m_DcpHeart.Sim4GStrength = 28;         //4G信号强度
  m_DcpHeart.Sim4GFlowState = 0x00;      //4G流量状态
  m_DcpHeart.BDSIMState = 0x00;          //北斗与卡状态
  m_DcpHeart.StationState = 0;           //采集器状态
  m_DcpHeart.StationVoltage = 113;       //采集器电压
  m_DcpHeart.StationTemperature = 308;   //采集器温度
  m_DcpHeart.SensorTemperatureState = 0; //温度传感器状态
  m_DcpHeart.SensorPressureState = 0;    //气压传感器状态
  m_DcpHeart.SensorRainState = 0;        //雨量传感器状态
  m_DcpHeart.SensorVisibilityeState = 0; //能见度传感器状态
  tmpdcp.DcpHeatDataCreat(m_DcpHeart, sendbuf);

  printf("\nDCP HEART:\n");
  for (size_t i = 0; i < 200; i++)
  {
    printf("%02x", sendbuf[i]);
  }
  printf("\n");
}

/**************************************************************************/
/**************************************************************************/
/***********************************华风DCP模组接口**************************/
/***********************************2024-07-23*****************************/
/**************************************************************************/

/**************************************************************************
 函数原型：DCP_CH_Set
 功能描述：DCP通道设置
 入口参数：mode 0 设置 1 读取 ch 通道号 1-400
 出口参数：无
**************************************************************************/
void device::DCP_CH_Set(char mode, uint16_t *ch)
{
  CTool tooltmp;
  char sendbuf[20];
  char temp[2];
  sendbuf[0] = 0xEA;
  sendbuf[1] = 0xAE;
  if (mode == 0)
  {
    if (*ch > 400)
    {
      return;
    }
    sendbuf[2] = 0x53;
    sendbuf[3] = 0x01;
    sendbuf[4] = 0x02;
    memcpy(&temp, ch, 2);
    tooltmp.u16_LittletoBig(temp);
    sendbuf[6] = temp[0];
    sendbuf[7] = temp[1];
    writecmd(sendbuf, 7);
  }
  else
  {
    sendbuf[2] = 0x47;
    sendbuf[3] = 0x01;
    sendbuf[4] = 0x01;
    sendbuf[5] = 0x01;
    writecmd(sendbuf, 6);
  }
}
/**************************************************************************
 函数原型：DCP_ST_Set
 功能描述：DCP首发时间设置
 入口参数：mode 0 设置 1 读取 ch STime  年月日时分秒
 出口参数：无
**************************************************************************/
void device::DCP_ST_Set(char mode, char *STime)
{
  char sendbuf[20];
  char temp[2];
  sendbuf[0] = 0xEA;
  sendbuf[1] = 0xAE;
  if (mode == 0)
  {

    sendbuf[2] = 0x53;
    sendbuf[3] = 0x02;
    sendbuf[4] = 0x06;
    memcpy(&sendbuf[5], STime, 6);

    writecmd(sendbuf, 11);
  }
  else
  {
    sendbuf[2] = 0x47;
    sendbuf[3] = 0x02;
    sendbuf[4] = 0x01;
    sendbuf[5] = 0x01;
    writecmd(sendbuf, 6);
  }
}
/**************************************************************************
 函数原型：DCP_POWER_Set
 功能描述：DCP 功率设置读取
 入口参数：mode 0 设置 1 读取 ch STime  年月日时分秒
 出口参数：无
**************************************************************************/
void device::DCP_POWER_Set(char mode, char PowerID)
{
  char sendbuf[20];
  char temp[2];
  sendbuf[0] = 0xEA;
  sendbuf[1] = 0xAE;
  if (mode == 0)
  {

    sendbuf[2] = 0x53;
    sendbuf[3] = 0x03;
    sendbuf[4] = 0x01;
    sendbuf[5] = PowerID;

    writecmd(sendbuf, 6);
  }
  else
  {
    sendbuf[2] = 0x47;
    sendbuf[3] = 0x03;
    sendbuf[4] = 0x01;
    sendbuf[5] = 0x01;
    writecmd(sendbuf, 6);
  }
}