
#include "save_task.h"
#include "../frame/sys_init.h"
#include <iostream>

using namespace std;
extern s_tmpdata_t m_tmpdata_t;

savetask::savetask()
{
}

void savetask::savetask_init()
{
}
void savetask::space_check(int &totalSpace, int &freeSpace)
{

  int total_M;
  int free_M;

  space_capacity("/dev/root", &total_M, &free_M);

  totalSpace = total_M;
  freeSpace = free_M;
  cout << "\r\n---/dev/root space:---------------------------------\r\n"
       << endl;
  printf("total:%d M,free:%d M\r\n", total_M, free_M);
}

void savetask::_run()
{
  static int p_sec = 0xFF, p_min = 0xFF;

  char info[128];
  memset(info, 0, 128);
  sprintf(info, "%s %s %u\n", __FILE__, __func__, pthread_self());
  log_add(LOG_DIR, INFO, info);

  while (1)
  {
    sleep(10);

    systime = getCurrentTime();
    if (p_min != systime.tm_min)
    {
      p_min = systime.tm_min;
      space_check(m_tmpdata_t.misc_t.total_space_M, m_tmpdata_t.misc_t.free_space_M);
    }
  }
}