
#include "tcp_client.h"

#include "../frame/sys_init.h"
#include "command_list.h"

extern s_defpam_t m_defpam_t;
extern s_tmpdata_t m_tmpdata_t;
using namespace std;
//mode=1 对接设备  0 对接服务器
tcpclient::tcpclient(uint8_t mode, string localip, string svip0, int port0)
{
  m_localip = localip;
  svip = svip0;
  port = port0;

  p_tcpclientlib = NULL;
  m_new_data_in_t.received_flag = false;
  m_mode = mode;
}
tcpclient::~tcpclient()
{
}
void tcpclient::init(string localip, string svip, int port)
{

  p_tcpclientlib = new tcpclientlib((char *)localip.c_str(), (char *)svip.c_str(), port);
}

void tcpclient::processmsg(U8 *data, int len)
{

  //需要预处理一下，如果包含了 INDEX: 表明最后需要上报到转发到哪个web端
  m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = 0;
  char rbuf[1024 * 40];
  int rlen = 0;

  m_tmpdata_t.misc_t.command_from_web_index = -1;
  rlen = rec_pkt_deal((char *)data, rbuf);
  //printf("rlen=%d\n rbuf:%s\n", rlen, rbuf);
  if (rlen > 0)
  {
    writecmd(rbuf, rlen);
  }
  /*
  if (m_tmpdata_t.m_ex_cmd_t.sender.cmd_len > 0) //如果接收到需要转发的指令
  {
    m_tmpdata_t.m_ex_cmd_t.sender.uart_no = 10;
    m_tmpdata_t.m_ex_cmd_t.sender.fill = true;
  }*/
}
void tcpclient::writecmd(char *data, int len)
{

  // cout<<__FILE__<<" "<<__func__<<" "<<__LINE__<<" "<<send_enable<<endl;
  //if(send_enable==true)
  if (p_tcpclientlib != NULL)
  {
    p_tcpclientlib->senddata((char *)data, len);
    //cout << __FILE__ << " " << __func__ << " " << __LINE__ << " " << data << " len " << len << endl;
  }
}
void tcpclient::do_first_linked()
{
  char tmp[512] = {0}; //= {"LOGON,P0001,12345678901,G11200001006936357000201812060001064,2024-04-29,15:55:11\r\n"};
  sprintf(m_logon.DevNo, "P0001");
  sprintf(m_logon.RegionNO, "12345678901");
  sprintf(m_logon.SN, "G11200001006936357000201812060001064");
  basiclibfunc m_basiclibfunc_t;
  struct tm time = m_basiclibfunc_t.getCurrentTime();
  sprintf(m_logon.date, "%04d-%02d-%02d,%02d:%02d:%02d", time.tm_year, time.tm_mon, time.tm_mday, time.tm_hour, time.tm_min, time.tm_sec);
  int len = 0;

  len = snprintf(tmp, sizeof(tmp), "LOGON,%s,%s,%s,%s\r\n", m_logon.DevNo, m_logon.RegionNO, m_logon.SN, m_logon.date);
  printf("\n send= %s len\n", tmp, len);
  writecmd(tmp, len); //将此注册信息上报到服务器
  return;
}
void tcpclient::_run()
{

  char info[128];
  memset(info, 0, 128);
  sprintf(info, "%s %s %u\n", __FILE__, __func__, pthread_self());
  log_add(LOG_DIR, INFO, info);
  sleep(1);
  static int p_min = 0x00;
  static int p_sendheart_cout = 0x00;
  int check_alive_error = 0;
  int ret = 0;

  long long stamp1;
  long long stamp2;
  char buf1[2048] = {0};
  int count = 0;

  int wait_counter = 0;
  while (m_tmpdata_t.misc_t.get_imei_ok == false)
  {
    wait_counter++;
    sleep(1);
    if (wait_counter > 5)
      break;
  }

  try
  {
    init(m_localip, svip, port);
    sleep(1);
    if (m_mode == 0)
    {
      do_first_linked();
      while (1)
      {
        usleep(500);
        memset(buf, 0, sizeof(buf));
        ret = p_tcpclientlib->readdata(buf, &buflen);
        if (ret >= 0) //读取正常
        {             // send_enable=true;
          check_alive_error = 0;

          if (buflen > 0) //读取到数据
          {
            printf(" tcp rec =%s\n", buf);
            //printf("buflen=%d  buf:AA%02x %02x\n", buflen, buf[0], buf[1]);
            if (!memcmp(buf, "GETCFG", 6) && buflen == 8)
            { //只处理一个指令，判断是否是服务器下发指令来获取配置信息
              do_first_linked();
            }
            else
              processmsg((U8 *)buf, buflen);

            usleep(100);
            buflen = 0;
            memset(buf, 0, sizeof(buf));
          }
        }
        else
        {
          check_alive_error++;
          //   sleep(1);
          if (check_alive_error > 20)
          {
            p_tcpclientlib->reconnectServer();
            // if (check_alive_error > 20)
            // {
            //   // 能够进入到这里，就说明最开始是连接上过的，只是现在网路异常了。有可能是本地的rj45 不能上网了等等原因。
            //   //system("reboot");
            // }
          }
        }
        systime = getCurrentTime();
        u_int32_t timeSec = systime.tm_min * 60 + systime.tm_sec;
        if ((timeSec - p_sendheart_cout) >= 60)
        {
          p_sendheart_cout = timeSec;
          do_first_linked();
        }
      }
    }
    else
    {
      //do_DevGetMinData();

      while (1)
      {
        usleep(500);
        if (p_tcpclientlib->net_detect("eth0") == 0)
        {
          p_tcpclientlib->reconnectServer();
          usleep(1000 * 20);
        }
        memset(buf, 0, sizeof(buf));
        ret = p_tcpclientlib->readdata(buf, &buflen);
        if (ret >= 0) //读取正常
        {             // send_enable=true;
          check_alive_error = 0;
          if (buflen > 0) //读取到数据
          {
            systime = getCurrentTime();
            char datebuf[10];

            sprintf(datebuf, "%d%02d%02d", systime.tm_year, systime.tm_mon, systime.tm_mday);
            //printf("\n%s\n", datebuf);
            //printf("\nQXSB len=%d--------date:%s\n", buflen, buf);

            if (strstr(buf, datebuf) != nullptr)
            {
              count = 0;
              memcpy(buf1 + count, buf, buflen);
              count += buflen;
              //printf("\n%s %d\n", datebuf, count);
              if (count > 250)
              {
                msgdeal(buf1, count);
                count = 0;
              }
            }
            else
            {
              memcpy(buf1 + count, buf, buflen);
              count += buflen;
              if (count > 250)
              {
                msgdeal(buf1, count);
                count = 0;
              }
            }
            usleep(1);
            buflen = 0;
            memset(buf, 0, sizeof(buf));
          }
        }
        else
        {
          check_alive_error++;
          //   sleep(1);
          if (check_alive_error > 6)
          {
            p_tcpclientlib->reconnectServer();
            if (check_alive_error > 20)
            {
              // 能够进入到这里，就说明最开始是连接上过的，只是现在网路异常了。有可能是本地的rj45 不能上网了等等原因。
              //system("reboot");
            }
          }
        }
        systime = getCurrentTime();
        u_int32_t timeSec = systime.tm_hour * 60 + systime.tm_min;
        if (systime.tm_hour == 0 && systime.tm_min == 0)
        {
          m_tminCout = 0;
          do_DevGetMinData();
        }
        if ((timeSec - m_tminCout) >= 1)
        {
          m_tminCout = timeSec;
          do_DevGetMinData();
        }
      }
    }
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
long long tcpclient::getMilliseconds()
{
  struct timespec currentTime;
  clock_gettime(CLOCK_MONOTONIC, &currentTime);
  long long milliseconds = currentTime.tv_sec * 1000LL + currentTime.tv_nsec / 1000000LL;
  return milliseconds;
}
void tcpclient::do_DevGetMinData()
{
  char tmp[512] = {"GETMINDATA!\r\n"};
  int len = 13;
  printf("\nGETMINDATA!\n");
  //len = snprintf(tmp, sizeof(tmp), "%s,%03d,%s\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.baseinfo.sn);
  writecmd(tmp, len); //将此注册信息上报到服务器
  return;
}

void tcpclient::msgdeal(char *buf, int len)
{
  if (len < 4096)
  {
    m_new_data_in_t.data = buf;
    m_new_data_in_t.received_flag = true;
  }
  return;
}