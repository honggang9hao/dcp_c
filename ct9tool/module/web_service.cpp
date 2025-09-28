
#include "web_service.h"
#include <net/if.h>
#include "../frame/sys_init.h"
#include "command_list.h"

extern s_defpam_t m_defpam_t;
extern s_tmpdata_t m_tmpdata_t;
using namespace std;

webservice::webservice(char *local, int port0)
{
  memset(m_localip, 0, 128);
  strcpy(m_localip, local);
  port = port0;
  p_tcpservicelib = NULL;
}
webservice::~webservice()
{
}
void webservice::init(char *local, int port)
{

  p_tcpservicelib = new tcpservicelib(local, port);
}

void webservice::_run()
{

  char info[128];
  memset(info, 0, 128);
  sprintf(info, "%s %s %u\n", __FILE__, __func__, pthread_self());
  log_add(LOG_DIR, INFO, info);
  sleep(1);
  static int p_min = 0xFF;
  int check_alive_error = 0;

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

    init(m_localip, port);
    sleep(1);
    while (1)
    {
      sleep(1);
      p_tcpservicelib->readdata(buf, &buflen);
      if (buflen > 0) //读取到数据
      {
        printf("\nAAAAAAA-buflen%d--------date:%s\n", buflen, buf);
        char response[200] = "ok\n";
        p_tcpservicelib->senddata(response, strlen(response));
        msgdeal(buf, buflen);
        usleep(1);
        buflen = 0;
        memset(buf, 0, sizeof(buf));
      }
    }
    systime = getCurrentTime();
    if (systime.tm_min != p_min)
    {
      p_min = systime.tm_min;
    }
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
  }
}

void webservice::msgdeal(char *buf, int len)
{
  if (len < 4096)
  {
    int Devid = 1;
    int sendlen = 0;
    snprintf(m_new_data_in_t.data, sizeof(m_new_data_in_t.data), "SD,CM,001,ID,%03d,", Devid);
    memcpy(&m_new_data_in_t.data[17], buf, len);
    len += snprintf(&m_new_data_in_t.data[17 + len], sizeof(m_new_data_in_t.data), ",ED\r\n", Devid);
    m_new_data_in_t.received_flag = true;
  }
  return;
}