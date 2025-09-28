

#include <string>
#include <iostream>

#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <iostream>
#include <string>
#include <vector>

#include "uart_lib.h"
#include "../frame/sys_init.h"

/*
uart 底层通信模块，实现RS422 数据收发
 */
/*
构造函数
模块初始化
*/
uartlib::uartlib()
{
    fd = -1;
    max_buf_len = 4096;
}
/*
析构函数
功能：关闭串口，释放资源
*/
uartlib::~uartlib()
{
    closedev();
}

/*
*函数名:	   opendev(char *devname,int baud,int databit,char parity,int stopbit,int uartNO)
*函数功能描述: 串口打开函数
*函数参数:	   参数1 char *devname,串口设备名，参数2 int baud,波特率，参数3 int databit,数据位，参数4 char parity,校验位，参数 5 int stopbit 停止位
*函数返回值:   返回串口设备句柄，打开成功返回大于0，否则返回-1
*/
int uartlib::opendev(char *devname, int baud, int databit, char parity, int stopbit, int uartNO)
{

    struct termios tios;
    speed_t speed;
    int flags;
    struct termios old_tios;

    uartno = uartNO;
    printf("%s(%d)....uartno:%d,dev:%s\n", __func__, __LINE__, uartno, devname);

    flags = O_RDWR | O_NOCTTY | O_NDELAY | O_EXCL;
#ifdef O_CLOEXEC
    flags |= O_CLOEXEC;
#endif
    fd = open(devname, flags);
    if (fd == -1)
    {
        printf("ERROR Can't open the device %s \n", devname);
        return -1;
    }
    /* Save */
    tcgetattr(fd, &(old_tios));
    memset(&tios, 0, sizeof(struct termios));

    /* C_ISPEED     Input baud (new interface)
       C_OSPEED     Output baud (new interface)
    */
    switch (baud)
    {
    case 110:
        speed = B110;
        break;
    case 300:
        speed = B300;
        break;
    case 600:
        speed = B600;
        break;
    case 1200:
        speed = B1200;
        break;
    case 2400:
        speed = B2400;
        break;
    case 4800:
        speed = B4800;
        break;
    case 9600:
        speed = B9600;
        break;
    case 19200:
        speed = B19200;
        break;
    case 38400:
        speed = B38400;
        break;
    case 57600:
        speed = B57600;
        break;
    case 115200:
        speed = B115200;
        break;
    case 921600:
        speed = B921600;
        break;

    default:
        speed = B9600;
    }
    /* Set the baud rate */
    if ((cfsetispeed(&tios, speed) < 0) ||
        (cfsetospeed(&tios, speed) < 0))
    {
        close(fd);
        fd = -1;
        return -1;
    }

    tios.c_cflag |= (CREAD | CLOCAL);
    /* CSIZE, HUPCL, CRTSCTS (hardware flow control) */

    tios.c_cflag &= ~CSIZE;
    switch (databit)
    {
    case 5:
        tios.c_cflag |= CS5;
        break;
    case 6:
        tios.c_cflag |= CS6;
        break;
    case 7:
        tios.c_cflag |= CS7;
        break;
    case 8:
    default:
        tios.c_cflag |= CS8;
        break;
    }

    /* Stop bit (1 or 2) */
    if (stopbit == 1)
        tios.c_cflag &= ~CSTOPB;
    else /* 2 */
        tios.c_cflag |= CSTOPB;

    /* PARENB       Enable parity bit
       PARODD       Use odd parity instead of even */
    if (parity == 'N')
    {
        /* None */
        tios.c_cflag &= ~PARENB;
    }
    else if (parity == 'E')
    {
        /* Even */
        tios.c_cflag |= PARENB;
        tios.c_cflag &= ~PARODD;
    }
    else
    {
        /* Odd */
        tios.c_cflag |= PARENB;
        tios.c_cflag |= PARODD;
    }

    /* Read the man page of termios if you need more information. */

    /* Raw input */
    tios.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG | ICRNL);

    if (parity == 'N')
    {
        /* None */
        tios.c_iflag &= ~INPCK;
    }
    else
    {
        tios.c_iflag |= INPCK;
    }

    /* Software flow control is disabled */
    tios.c_iflag &= ~(IXON | IXOFF | IXANY);

    /* Raw ouput */
    tios.c_oflag &= ~OPOST;

    tios.c_cc[VMIN] = 0;
    tios.c_cc[VTIME] = 250; //512;

    if (tcsetattr(fd, TCSANOW, &tios) < 0)
    {
        close(fd);
        fd = -1;
        return -1;
    }

    tcflush(fd, TCIOFLUSH);
    printf("open %s success fd=%d\n", devname, fd);

    return fd;
}

/*
*函数名:	   closedev()
*函数功能描述: 串口关闭函数
*函数参数:	   参数无
*函数返回值:   返回无
*/
void uartlib::closedev()
{
    if (fd > 0)
    {
        close(fd);
    }
}

/*
*函数名:	   readdata(char *rbuf,int *rlen)
*函数功能描述: 串口监听读取
*函数参数:	   参数1char*rbuf,接收数据，参数2，int *rlen,接收数据长度 
*函数返回值:   返回值无
*/
void uartlib::readdata(char *rbuf, int *rlen)
{

    int ret = 0;
    int max_fd = 0;

    fd_set rfdsUart;
    struct timeval timeout;
    long long stamp1;
    long long stamp2;
    if (fd <= 0)
    {
        *rlen = 0;
        sleep(5); //串口打开失败，则这里休眠颜色5秒返回，避免无休止进入接收状态
        return;
    }

    timeout.tv_sec = 0; //1
    timeout.tv_usec = 0;

    FD_ZERO(&rfdsUart);
    FD_SET(fd, &rfdsUart);

    max_fd = 0;
    max_fd = fd + 1;
    char buf[16] = {0};
    int count = 0;
    if (select(max_fd, &rfdsUart, NULL, NULL, &timeout) > 0)
    {
        stamp1 = getMilliseconds();
        stamp2 = stamp1;
        if (FD_ISSET(fd, &rfdsUart))
        {
            //usleep(300);
            while ((stamp2 - stamp1) <= 300) //帧超时1500字节计算 105ms 发送完成
            {
                usleep(10);
                /* code */
                stamp2 = getMilliseconds();
                int leng = read(fd, buf, sizeof(rbuf));
                if (8 == leng)
                {
                    memcpy(rbuf + count, buf, 8);
                    count += 8;
                    if (count >= 4096)
                    {
                        *rlen = 0;
                        return;
                    }
                }
                if (leng > 0 && leng < 8)
                {
                    memcpy(rbuf + count, buf, leng);
                    count += leng;
                    if (count >= 4096)
                    {
                        *rlen = 0;
                        return;
                    }
                }
            }
        }
    }
    *rlen = count;
    return;

    // while (select(max_fd, &rfdsUart, NULL, NULL, &timeout) > 0)
    // {
    //     if (FD_ISSET(fd, &rfdsUart))
    //     {
    //         usleep(300);
    //         int leng = read(fd, buf, sizeof(rbuf));
    //         if (8 == leng)
    //         {
    //             memcpy(rbuf + count, buf, 8);
    //             count += 8;
    //             if (count >= 4096)
    //             {
    //                 *rlen = 0;
    //                 return;
    //             }
    //         }
    //         if (leng > 0 && leng < 8)
    //         {
    //             memcpy(rbuf + count, buf, leng);
    //             count += leng;
    //             if (count >= 4096)
    //             {
    //                 *rlen = 0;
    //                 return;
    //             }
    //         }
    //     }
    // }
    // *rlen = count;
    // return;
    // //设置句柄让内核监听
    // ret = select(max_fd, &rfdsUart, NULL, NULL, &timeout);
    // switch (ret)
    // {
    // case -1:
    //     perror("uart select");
    //     break;
    // case 0: /*printf("time out\r\n")*/
    //     break;
    // default:

    //     //FD_ISSET(fd, &set); /*在调用select()函数后，用FD_ISSET来检测fd在fdset集合中的状态是否变化返回整型，当检测到fd状态发生变化时返回真，否则，返回假（0）*/
    //     if (FD_ISSET(fd, &rfdsUart))
    //     {
    //         usleep(200);
    //         //char testbuf[128];
    //         //   memset(rbuf,0,256);
    //         int len = read(fd, rbuf, max_buf_len);
    //         *rlen = len;
    //         //	printf("%s(%d) fd:%d.....%d %s\n",__func__,__LINE__,fd,len,rbuf);
    //     }
    //     break;
    // }
    // return;
}

/*
*函数名:	   senddata(char* buf, int len)
*函数功能描述: 串口发送函数
*函数参数:	   参数1 char*buf,发送的数据指针，参数2，int len,发送数据长度)
*函数返回值:   返回值，发送成功，返回发送字节长度，发送失败返回-1
*/
int uartlib::senddata(char *buf, int len)
{

    int ret;
    //printf("senddata...fd:%d, buf=%s ,len:%d\n", fd, buf, len);
    if (fd <= 0)
        return -1;
    if (len < 1)
        return -1;
    ret = write(fd, buf, len);

    return ret;
}

long long uartlib::getMilliseconds()
{
    struct timespec currentTime;
    clock_gettime(CLOCK_MONOTONIC, &currentTime);
    long long milliseconds = currentTime.tv_sec * 1000LL + currentTime.tv_nsec / 1000000LL;
    return milliseconds;
}