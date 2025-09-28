
#include "io_ctrl.h"

using namespace std;

s_led_state m_led_state[MAX_LED_NUM];

io_ctrl::io_ctrl()
{

  init();

  for (int i = 0; i < MAX_LED_NUM; i++)
  {
    m_led_state[i].state = LED_OFF;
    m_led_state[i].counter = 0;
  }
}
io_ctrl::~io_ctrl()
{
}
void io_ctrl::init()
{
  //总共有5个led 控制
  /*
int gpio_no=87; 
gpio_export(gpio_no);gpio_direction(gpio_no,OUT); 
gpio_no=88;
gpio_export(gpio_no);gpio_direction(gpio_no,OUT);
gpio_no=89;
gpio_export(gpio_no);gpio_direction(gpio_no,OUT);
gpio_no=90;
gpio_export(gpio_no);gpio_direction(gpio_no,OUT);
gpio_no=91;
gpio_export(gpio_no);gpio_direction(gpio_no,OUT);

gpio_no=133;//4G控制管脚
gpio_export(gpio_no);gpio_direction(gpio_no,OUT);gpio_write(gpio_no,HIGH);
gpio_no=135;//USB hub 控制管脚
gpio_export(gpio_no);gpio_direction(gpio_no,OUT);gpio_write(gpio_no,HIGH);

gpio_no=72;//外设IO控制 DO_1
gpio_export(gpio_no);gpio_direction(gpio_no,OUT);
gpio_no=71;//外设IO控制 DO_2
gpio_export(gpio_no);gpio_direction(gpio_no,OUT);

gpio_no=70;//电平检测 DI_1 --端子上是第二个
gpio_export(gpio_no);gpio_direction(gpio_no,IN);
gpio_no=69;//电平检测 DI_2 --端子上是第二个
gpio_export(gpio_no);gpio_direction(gpio_no,IN);
*/
}

int io_ctrl::gpio_export(int pin)
{
  char buffer[10];
  int len;
  int fd;

  fd = open("/sys/class/gpio/export", O_WRONLY);
  if (fd < 0)
  {
    fprintf(stderr, "Failed to open export for writing!\n");
    return (-1);
  }

  len = snprintf(buffer, 10, "%d", pin);
  if (write(fd, buffer, len) < 0)
  {
    fprintf(stderr, "Fail to export gpio!");
    return -1;
  }

  close(fd);
}
int io_ctrl::gpio_unexport(int pin)
{
  char buffer[10];
  int len;
  int fd;

  fd = open("/sys/class/gpio/unexport", O_WRONLY);
  if (fd < 0)
  {
    fprintf(stderr, "Failed to open unexport for writing!\n");
    return -1;
  }

  len = snprintf(buffer, 10, "%d", pin);
  if (write(fd, buffer, len) < 0)
  {
    fprintf(stderr, "Fail to unexport gpio!");
    return -1;
  }

  close(fd);
  return 0;
}
int io_ctrl::gpio_direction(int pin, int dir)
{
  static const char dir_str[] = "in\0out";
  char path[64];
  int fd;

  snprintf(path, 64, "/sys/class/gpio/gpio%d/direction", pin);
  fd = open(path, O_WRONLY);
  if (fd < 0)
  {
    fprintf(stderr, "failed to open gpio direction for writing!\n");
    return -1;
  }

  if (write(fd, &dir_str[dir == IN ? 0 : 3], dir == IN ? 2 : 3) < 0)
  {
    fprintf(stderr, "failed to set direction!\n");
    return -1;
  }

  close(fd);
  return 0;
}
int io_ctrl::gpio_write(int pin, int value)
{
  static const char values_str[] = "01";
  char path[64];
  int fd;

  snprintf(path, 64, "/sys/class/gpio/gpio%d/value", pin);
  fd = open(path, O_WRONLY);
  if (fd < 0)
  {
    fprintf(stderr, "failed to open gpio value for writing! %u\n", pin);
    return -1;
  }

  if (write(fd, &values_str[value == LOW ? 0 : 1], 1) < 0)
  {
    fprintf(stderr, "failed to write value!\n");
    return -1;
  }

  close(fd);
  return 0;
}

int io_ctrl::gpio_read(int pin)
{
  char path[64];
  char value_str[3];
  int fd;

  snprintf(path, 64, "/sys/class/gpio/gpio%d/value", pin);
  fd = open(path, O_RDONLY);
  if (fd < 0)
  {
    fprintf(stderr, "failed to open gpio value for reading!\n");
    return -1;
  }

  if (read(fd, value_str, 3) < 0)
  {
    fprintf(stderr, "failed to read value!\n");
    return -1;
  }

  close(fd);
  return (atoi(value_str));
}
void io_ctrl::led_on(int no)
{
  int gpio_no = no + 87;
  gpio_write(gpio_no, LOW);
}
void io_ctrl::led_off(int no)
{
  int gpio_no = no + 87;
  gpio_write(gpio_no, HIGH);
}
void io_ctrl::led_on_all()
{
  led_on(0);
  led_on(1);
  led_on(2);
  led_on(3);
  led_on(4);
}
void io_ctrl::led_off_all()
{
  led_off(0);
  led_off(1);
  led_off(2);
  led_off(3);
  led_off(4);
}

void io_ctrl::g4_power_on()
{
  int gpio_no = 133;
  gpio_write(gpio_no, HIGH);
}
void io_ctrl::g4_power_off()
{
  int gpio_no = 133;
  gpio_write(gpio_no, LOW);
}

void io_ctrl::usb_power_on()
{
  int gpio_no = 135;
  gpio_write(gpio_no, HIGH);
}
void io_ctrl::usb_power_off()
{
  int gpio_no = 135;
  gpio_write(gpio_no, LOW);
}

void io_ctrl::gpio_DO1_output(int sta)
{
  int gpio_no = 72;
  gpio_write(gpio_no, sta);
}
void io_ctrl::gpio_DO2_output(int sta)
{
  int gpio_no = 71;
  gpio_write(gpio_no, sta);
}
int io_ctrl::gpio_DI1_read(void)
{
  int gpio_no = 69; //端子上是第一个
  return gpio_read(gpio_no);
}
int io_ctrl::gpio_DI2_read(void)
{
  int gpio_no = 70; //端子上是第二个
  return gpio_read(gpio_no);
}

void io_ctrl::_run()
{
  char info[128];
  memset(info, 0, 128);
  sprintf(info, "%s %s %u\n", __FILE__, __func__, pthread_self());
  log_add(LOG_DIR, INFO, info);

  while (1)
  {
    usleep(500 * 1000);
    check_led_state();
  }
}
void io_ctrl::check_led_state()
{
  for (int i = 0; i < MAX_LED_NUM; i++)
  {
    if (m_led_state[i].state == LED_OFF)
    {
      led_off(i);
    }
    else if (m_led_state[i].state == LED_ON)
    {
      led_on(i);
    }
    else if (m_led_state[i].state == LED_SLOW_FLASH)
    {
      if (m_led_state[i].counter++ % 2 == 0)
      {
        led_off(i);
      }
      else
      {
        led_on(i);
      }
      if (m_led_state[i].counter > 8)
      {
        m_led_state[i].counter = 0;
        m_led_state[i].state = LED_OFF;
      }
    }
  }
}
void io_ctrl::set_led_state(int no, int state)
{

  if (no >= 0 && no < MAX_LED_NUM)
  {
    m_led_state[no].state = state;
    m_led_state[no].counter = 0;
  }
  return;
}
