#include "wdt.h"
//参考 http://blog.sina.com.cn/s/blog_c2f250bd0101ibbt.html

#define WATCHDOG_IOCTL_BASE 'W'
#define WDIOC_GETSUPPORT _IOR(WATCHDOG_IOCTL_BASE, 0, struct watchdog_info)
#define WDIOC_SETTIMEOUT _IOWR(WATCHDOG_IOCTL_BASE, 6, int)
#define WDIOC_GETTIMEOUT _IOR(WATCHDOG_IOCTL_BASE, 7, int) // 27
#define WDIOS_DISABLECARD 0x0001
#define WDIOS_ENABLECARD 0x0002
#define WDIOC_SETOPTIONS _IOR(WATCHDOG_IOCTL_BASE, 4, int)
#define WDIOC_KEEPALIVE _IOR(WATCHDOG_IOCTL_BASE, 5, int)

struct watchdog_info
{
  unsigned int options;          //options the card/driver supprots 19
  unsigned int firmware_version; //firmcard version of the card
  unsigned char identity[32];    //identity of the board 21
} wi;

void wdt::feed()
{
  static int counter = 0;

  if (fd > 0)
  {
    int ss;
    ioctl(fd, WDIOC_GETTIMEOUT, &ss);
    if (counter++ % 60 == 1)
      printf("\r\n\r\nkeep alive...feed wdt,%d\r\n", ss);
    ioctl(fd, WDIOC_KEEPALIVE, NULL);
  }
}
void wdt::stop()
{
  if (fd > 0)
  {

    //关闭
    int i = WDIOS_DISABLECARD;
    printf("stop wdt %d\n", ioctl(fd, WDIOC_SETOPTIONS, &i));
  }
}
wdt::~wdt()
{
  stop();
}
wdt::wdt(int timeout_s)
{
  fd = open("/dev/watchdog1", O_RDWR); //O_WRONLY);
  if (fd == -1)
  {
    int err = errno;
    printf("\n!!! FAILED to open /dev/watchdog, errno: %d, %s\n", err, strerror(err));

    fd = open("/dev/watchdog0", O_RDWR); //O_WRONLY);
    if (fd == -1)
    {
      int err = errno;
      printf("\n!!! FAILED to open /dev/watchdog0, errno: %d, %s\n", err, strerror(err));
      return;
    }
    //syslog(LOG_WARNING, "FAILED to open /dev/watchdog, errno: %d, %s", err, strerror(err));
  }
  else
    printf("open wdt,fd:%d\n", fd);
  //ioctl(wdt_fd,WDIOC_GETSUPPORT,&wi); dogtime
  ioctl(fd, WDIOC_GETSUPPORT, &wi);
  printf("%s(%d)..%d,%s\n", __func__, __LINE__, wi.options, wi.identity);
  ioctl(fd, WDIOC_SETTIMEOUT, &timeout_s);

  //打开
  int i = WDIOS_ENABLECARD;
  printf("start wdt %d\n", ioctl(fd, WDIOC_SETOPTIONS, &i));

  printf("\r\n\r\n%s(%d).settimeout.%d,fd:%d\n", __func__, __LINE__, timeout_s, fd);

  feed();
}
