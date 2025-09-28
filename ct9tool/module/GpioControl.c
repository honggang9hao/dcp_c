#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/types.h>
#include <sys/poll.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>
#include <termios.h>
#include <linux/input.h>
#include <linux/ioctl.h>
#include <pthread.h>
#include "GpioControl.h"
#include "LedControl.h"

#define MODEM_WAKEUP_HOST_GPIO 23 //module pin69
#define GPIO23_LOCKNAME "PIN69_Wakeup_host"
#define MCU_WAKEUP_MODEM_GPIO 7 //module pin72
#define GPIO7_LOCKNAME "PIN72_Wakeup_modem"
#define GPIO_SEELP_MODEM_MS 200

#define MAX_BUF 128

#define PIN72_ISR_LOCK system_power_lock(GPIO7_LOCKNAME)
#define PIN72_ISR_UNLOCK system_power_unlock(GPIO7_LOCKNAME)

#define PIN69_LOCK system_power_lock(GPIO23_LOCKNAME)
#define PIN69_UNLOCK system_power_unlock(GPIO23_LOCKNAME)

int lowPowerMode(int isSleep);

void system_power_lock(const char *lock_id)
{
    int fd;

    fd = open("/sys/power/wake_lock", O_WRONLY);
    if (fd < 0)
    {
        printf("wake_lock,error %d\n", fd);
        return;
    }

    write(fd, lock_id, strlen(lock_id));

    close(fd);
}
void system_power_unlock(const char *lock_id)
{
    int fd;
    fd = open("/sys/power/wake_unlock", O_WRONLY);
    if (fd < 0)
    {
        printf("wake_unlock,error %d\n", fd);
        return;
    }

    write(fd, lock_id, strlen(lock_id));

    close(fd);
}

int gpio_file_create(int gpio)
{
    int sfd = -1;
    char checkstr[50] = {0};
    char configstr[10] = {0};
    int reto, len;

    sprintf(checkstr, "/sys/class/gpio/gpio%d/value", gpio);
    if (0 == access(checkstr, F_OK))
    {
        return 0;
    }

    sfd = open("/sys/class/gpio/export", O_WRONLY);
    if (sfd < 0)
    {
        printf("%s:%d,open file error,%d\n", __FUNCTION__, __LINE__, sfd);
        return sfd;
    }

    len = sprintf(configstr, "%d", gpio);
    reto = write(sfd, configstr, len);

    if (reto != len)
    {
        printf("create gpio(%d) files:%d,%d,%d\n", gpio, __LINE__, len, reto);
        return reto;
    }
    usleep(1000);
    reto = access(checkstr, F_OK);
    if (0 > reto)
    {
        printf("%s:%d,gpio file(%s)not exist\n", __FUNCTION__, __LINE__, checkstr);
    }

    close(sfd);
    return reto;
}

int gpio_file_remove(int gpio)
{
    int sfd = -1;
    char checkstr[50] = {0};
    char configstr[10] = {0};
    int reto, len;

    sprintf(checkstr, "/sys/class/gpio/gpio%d/value", gpio);
    if (0 > access(checkstr, F_OK))
    {
        return 0;
    }

    sfd = open("/sys/class/gpio/unexport", O_WRONLY);

    if (sfd < 0)
    {
        printf("%s:%d,open file error,%d\n", __FUNCTION__, __LINE__, sfd);
        return sfd;
    }

    len = sprintf(configstr, "%d", gpio);
    reto = write(sfd, configstr, len);

    if (reto != len)
    {
        printf("%s:%d,%d,%d\n", __FUNCTION__, __LINE__, len, reto);
        return reto;
    }

    usleep(1000);
    reto = 0;
    if (0 == access(checkstr, F_OK))
    {
        printf("%s:%d,gpio file(%s)still exist\n", __FUNCTION__, __LINE__, checkstr);
        reto = -1;
    }

    close(sfd);
    return reto;
}

int gpio_set_dir(unsigned int gpio, unsigned int out_flag)
{
    int fd;
    char buf[MAX_BUF];

    snprintf(buf, sizeof(buf), "/sys/class/gpio/gpio%d/direction", gpio);

    fd = open(buf, O_WRONLY);
    if (fd < 0)
    {
        printf("gpio(%d)/direction\n", gpio);
        return fd;
    }

    if (out_flag)
        write(fd, "out", 4);
    else
        write(fd, "in", 3);

    close(fd);
    return 0;
}

int gpio_get_dir(unsigned int gpio)
{
    int fd;
    int count;
    char buff[MAX_BUF];
    snprintf(buff, sizeof(buff), "/sys/class/gpio/gpio%d/direction", gpio);

    fd = open(buff, O_RDONLY);
    if (fd < 0)
    {
        printf("open gpio%d/direction faild\n", gpio);
        return -1;
    }
    memset(buff, 0, MAX_BUF);
    count = read(fd, buff, MAX_BUF);
    if (count == 0)
    {
        printf("read faild");
        close(fd);
        return -1;
    }
    buff[strlen(buff) - 1] = 0;
    if (strncmp(buff, "in", 3) == 0)
    {
        close(fd);
        return 0;
    }
    else
    {
        close(fd);
        return 1;
    }
}

int gpio_set_value(unsigned int gpio, unsigned int value)
{
    int fd;
    char buf[MAX_BUF];

    snprintf(buf, sizeof(buf), "/sys/class/gpio/gpio%d/value", gpio);

    fd = open(buf, O_WRONLY);
    if (fd < 0)
    {
        perror("gpio/set-value\n");
        return fd;
    }

    if (value)
        write(fd, "1", 2);
    else
        write(fd, "0", 2);

    close(fd);
    return 0;
}

int gpio_get_value(unsigned int gpio)
{
    int fd;
    int count;
    char buff[MAX_BUF];
    snprintf(buff, sizeof(buff), "/sys/class/gpio/gpio%d/value", gpio);

    fd = open(buff, O_RDONLY);
    if (fd < 0)
    {
        printf("open gpio%d/value faild\n", gpio);
        return -1;
    }
    memset(buff, 0, MAX_BUF);
    count = read(fd, buff, MAX_BUF);
    if (count == 0)
    {
        printf("read faild");
        close(fd);
        return -1;
    }
    buff[strlen(buff) - 1] = 0;
    if (strncmp(buff, "0", 2) == 0)
    {
        close(fd);
        return 0;
    }
    else
    {
        close(fd);
        return 1;
    }
}

int gpio_set_isr(unsigned gpio, int8_t edge)
{
    char fvalue_path[MAX_BUF];
    int fd = -1, ret = -1;
    if (edge < 0 || edge > 3)
    {
        printf("please input correct edge mode\n");
        return -1;
    }
    sprintf(fvalue_path, "/sys/class/gpio/gpio%d/edge", gpio);
    fd = open(fvalue_path, O_RDWR);
    if (fd < 0)
    {
        printf("gpio_set_isr write %s error %d\n", fvalue_path, ret);
        return fd;
    }

    switch (edge)
    {
    case GPIO_IRQ_NONE:
    {
        if ((ret = write(fd, "none", 5)) < 0)
        {
            close(fd);
            printf("gpio_set_isr write %s error,%d\n", fvalue_path, ret);
            return -1;
        }
    }
    break;

    case GPIO_IRQ_RISING:
    {
        if ((ret = write(fd, "rising", 7)) < 0)
        {
            close(fd);
            printf("gpio_set_isr write %s error,%d\n", fvalue_path, ret);
            return -1;
        }
    }
    break;

    case GPIO_IRQ_FALLING:
    {
        if ((ret = write(fd, "falling", 8)) < 0)
        {
            close(fd);
            printf("gpio_set_isr write %s error,%d\n", fvalue_path, ret);
            return -1;
        }
    }
    break;

    case GPIO_IRQ_BOTH:
    {
        if ((ret = write(fd, "both", 5)) < 0)
        {
            close(fd);
            printf("gpio_set_isr write %s error,%d\n", fvalue_path, ret);
            return -1;
        }
    }
    break;
    }
    close(fd);

    return 0;
}
#define MODEM_WAKEUP_MCU_TIME 100
int modem_ri_notify_mcu(void)
{
    PIN69_LOCK;
    gpio_set_value(MODEM_WAKEUP_HOST_GPIO, 1);
    poll(0, 0, MODEM_WAKEUP_MCU_TIME);
    gpio_set_value(MODEM_WAKEUP_HOST_GPIO, 0);
    PIN69_UNLOCK;
}
int gpio_can_wakeup(unsigned int gpio, unsigned int value)
{
    int fd;
    char buf[MAX_BUF];

    snprintf(buf, sizeof(buf), "/sys/class/gpio/gpio%d/can_wakeup", gpio);

    fd = open(buf, O_WRONLY);
    if (fd < 0)
    {
        perror("gpio/set-value");
        return fd;
    }

    if (value)
        write(fd, "1", 2);
    else
        write(fd, "0", 2);

    close(fd);
    return 0;
}

int gpio_init()
{
    int ret;
    ret = gpio_file_create(MODEM_WAKEUP_HOST_GPIO);
    ret += gpio_set_dir(MODEM_WAKEUP_HOST_GPIO, 1);
    ret += gpio_set_value(MODEM_WAKEUP_HOST_GPIO, 0);

    ret += gpio_file_create(MCU_WAKEUP_MODEM_GPIO);
    ret += gpio_set_dir(MCU_WAKEUP_MODEM_GPIO, 0);
    ret += gpio_set_isr(MCU_WAKEUP_MODEM_GPIO, 3);
    ret += gpio_can_wakeup(MCU_WAKEUP_MODEM_GPIO, 1);
    return ret;
}

void gpio_dtr_deinit(void)
{
    if (gpio_file_remove(MCU_WAKEUP_MODEM_GPIO) != 0)
        printf("gpio DTR Deinit error\n");
}

int lowPowerMode(int isSleep)
{
    return 0;
    // 0:go to sleep, unlock system
    if (isSleep == 0)
    {
        lte_led_off(1);
        wifi_led_off(1);

        PIN72_ISR_UNLOCK;
    }
    else // wake up sys, lock system
    {
        if (lteLedStatus == 1)
        {
            lte_led_on();
        }
        else if (lteLedStatus == 2)
        {
            lte_led_off(0);
        }
        else
        {
            lte_led_blink(500, 500);
        }

        if (wifiLedStatus == 1)
        {
            wifi_led_on();
        }
        else if (wifiLedStatus == 2)
        {
            wifi_led_off(0);
        }
        else
        {
            wifi_led_blink(500, 500);
        }

        PIN72_ISR_LOCK;
    }

    return 0;
}

void *gipo_wakeup_init(void *cmdpipefd)
{
    int ret = 0;
    int fd;
    char fvalue_path[MAX_BUF] = {0};
    struct pollfd read_pollfd[2];
    int ch_time = -1;
    int init_cmdpipefd = *(int *)cmdpipefd;
    if (gpio_init() != 0)
    {
        printf("gpio_init error\n");
        pthread_exit((void *)-1);
    }

    sprintf(fvalue_path, "/sys/class/gpio/gpio%d/value", MCU_WAKEUP_MODEM_GPIO);
    fd = open(fvalue_path, O_RDONLY | O_NONBLOCK);
    if (fd < 0)
    {
        printf("open %s,fd error %d\n", fvalue_path, fd);
        pthread_exit((void *)-2);
    }

    memset(&read_pollfd, 0, sizeof(read_pollfd));
    read_pollfd[0].fd = fd;
    read_pollfd[0].events = (POLLERR | POLLPRI);
    read_pollfd[1].fd = init_cmdpipefd;
    read_pollfd[1].events = POLLIN;

    while (1)
    {
        printf("polling,time = %d\n", ch_time);
        ret = poll(read_pollfd, 2, ch_time);
        if (ret < 0)
        {
            break;
        }
        if ((ret == 0) && (ch_time == GPIO_SEELP_MODEM_MS))
        {
            char rbuff[3] = {0};
            int lvalue = 0;
            read_pollfd[0].revents = 0;
            ret = lseek(fd, (off_t)0, SEEK_SET);
            ret += read(fd, rbuff, 3);
            printf("Timeout GPIO is %s\n", rbuff);
            lvalue = atoi(rbuff);
            if (!lvalue)
            {
                PIN72_ISR_UNLOCK;
                printf("goto sleep\n");
            }
            else
            {
                printf("wakeup on\n");
            }
            ch_time = -1;
        }
        if ((read_pollfd[0].revents & read_pollfd[0].events) == read_pollfd[0].events)
        {
            char rbuff[3] = {0};
            int lvalue = 0;
            read_pollfd[0].revents = 0;
            PIN72_ISR_LOCK;
            lseek(fd, (off_t)0, SEEK_SET);
            read(fd, rbuff, 3);
            ch_time = GPIO_SEELP_MODEM_MS; //wait 200ms
        }
        if (read_pollfd[1].revents & read_pollfd[1].events)
        {
            char rbuff[30] = {0};
            read_pollfd[1].revents = 0;
            ret += read(read_pollfd[1].fd, rbuff, 30);
            if (!strncmp(rbuff, "exit", 5))
            {
                break;
            }
        }
    }
    close(fd);
    printf("DTR interrupt exit ok\n");
    return ((void *)0);
}

#if 0

int main(int argc, char *argv[])
{
	int ret = 0;
	int fd;
	char fvalue_path[MAX_BUF]={0};
	struct pollfd read_pollfd;
	int ch_time = -1;

	if(gpio_init() != 0){
		printf("gpio_init error\n");
		return -1;
	}

	sprintf(fvalue_path,"/sys/class/gpio/gpio%d/value",MCU_WAKEUP_MODEM_GPIO);
	fd = open(fvalue_path,O_RDONLY|O_NONBLOCK);
	if(fd< 0){
		printf("open %s,fd error %d\n",fvalue_path,fd);
		return -1;
	}

	memset(&read_pollfd,0,sizeof(read_pollfd));
	read_pollfd.fd=fd;
	read_pollfd.events = (POLLERR |POLLPRI);

	while(1){
		printf("polling,time = %d\n",ch_time);
		ret = poll(&read_pollfd, 1, ch_time);
		if(ret < 0){
			break;
		}
		if((ret == 0) && (ch_time == GPIO_SEELP_MODEM_MS)){
			char rbuff[3]={0};
			int lvalue = 0;
			read_pollfd.revents = 0;
			ret = lseek(fd,(off_t)0, SEEK_SET);
			ret += read(fd,rbuff,3);
			printf("Timeout GPIO is %s\n", rbuff);
			lvalue = atoi(rbuff);
			if(!lvalue){
				PIN72_ISR_UNLOCK;
				printf("goto sleep\n");
			}else{
				printf("wakeup on\n");
			}
			ch_time = -1;
		}
		if((read_pollfd.revents & read_pollfd.events) == read_pollfd.events){
			char rbuff[3]={0};
			int lvalue = 0;
			read_pollfd.revents = 0;
			PIN72_ISR_LOCK;
			ret = lseek(fd,(off_t)0, SEEK_SET);
			ret += read(fd,rbuff,3);
			printf("GPIO is %s\n", rbuff);
			lvalue = atoi(rbuff);
			if(!lvalue){
				ch_time = GPIO_SEELP_MODEM_MS;//wait 100ms
			}else{
				ch_time = -1;
			}
		}
	}
	return ret;
}
#endif
