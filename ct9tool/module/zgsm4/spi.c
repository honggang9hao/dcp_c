#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <sys/ioctl.h>
#include <sys/file.h>
#include <linux/types.h>
#include <linux/spi/spidev.h>
#include <string.h>
#include <fcntl.h>
#include <time.h>
#include "driver.h"

#define TMC_SEND_MAX 261
#define TMC_RECE_MAX 258
#define TMC_SPI_MAX 4

#define FRAME_TAG 0xAA
#define UNDEFINE_FRAME 0x99
#define WRONG_TAG 0xBB
#define WRONG_LEN 0xCC
#define WRONG_CRC 0xDD

static const char *default_spi_Device = "/dev/spidev3.0";

static unsigned char mode = 0;               /* SPI communicate use full duplex, CPOL = 0, CPHA = 0 */
static unsigned char bits = 8;               /* 8bits read&write , MSB First*/
static unsigned int speed = 1 * 1000 * 1000; /* set 1M transmit speed  4 * 1000 * 1000;*/

static unsigned int Delay = 20;
static int g_SPI_Fd = 0;

static TMS_DRIVER_OPS spi_ops;
static TMS_DRIVER spi_driver = {
    "SPI",
    &spi_ops};
/*
static void print(unsigned char *s, unsigned char *buff, unsigned int len)
{
#ifdef APDU_PRINT
    int i;
    printf("%s [Len:%d]", s, len);
    for (i = 0; i < len; i++)
    {
        if (i % 8 == 0)
        {
            printf("\n\t");
        }
        printf("0x%02X ", buff[i]);
    }
    printf("\n");
#else
    (void *)s;
    (void *)buff;
    (void *)len;
#endif

}
*/
static void pabort(const char *s)
{
    perror(s);
    abort();
}
/*
*@function delayT
*@brief  延时
*@para[in] ns
*               纳秒
*@para[out] 无
*@return void
*/
static void delayT(int ns)
{
    struct timespec ts, ts1;

    ts.tv_nsec = ns;
    ts.tv_sec = 0;
    nanosleep(&ts, &ts1);
}
/*
*@function tmc_spi_crc
*@brief  对输入数据计算异或校验值
*@para[in] InBuf
*               待计算数据
*@para[in] len
*               待计算数据长度
*@para[out] 无
*@return 计算结果
*/
static uint8_t tmc_spi_crc(uint8_t *InBuf, int len)
{
    uint8_t ret = 0;
    int i;

    for (i = 0; i < len; i++)
    {
        ret = ret ^ InBuf[i];
    }
    return ret;
}

/*
*@function SPI_Write
*@brief  向T9 设备写数据
*@para[in] TxBuf
*               待发送的数据
*@para[in] len
*               待发送的数据长度
*@para[out] 无
*@return 0:成功，-1:失败
*/
static int SPI_Write(uint8_t *TxBuf, int len)
{
    int ret;
    int fd = g_SPI_Fd;
    struct spi_ioc_transfer tr =
        {
            .tx_buf = (unsigned long)TxBuf,
            .rx_buf = (unsigned long)TxBuf,
            .len = (unsigned int)len,
            .speed_hz = speed,
            .delay_usecs = (__u16)Delay,
            .bits_per_word = bits,
        };

    if (spi_ops.cs_pull_down)
    {
        spi_ops.cs_pull_down();
    }

    ret = ioctl(fd, SPI_IOC_MESSAGE(1), &tr);

    if (spi_ops.cs_pull_up)
    {
        spi_ops.cs_pull_up();
    }

    if (ret < 0)
    {
        printf("[%s] ioctl return %d\n", __func__, ret);
        return -1;
    }

    return 0;
}
/*
*@function SPI_Read
*@brief  向T9 设备读数据
*@para[out] RxBuf
*               待读取的数据
*@para[in] len
*               待读取的数据长度
*@return 0:成功，-1:失败
*/
static int SPI_Read(uint8_t *RxBuf, int len)
{
    int ret;
    int fd = g_SPI_Fd;
    struct spi_ioc_transfer tr = {
        .tx_buf = (unsigned long)RxBuf,
        .rx_buf = (unsigned long)RxBuf,
        .len = (unsigned int)len,
        .speed_hz = speed,
        .delay_usecs = (__u16)Delay,
        .bits_per_word = bits,
    };

    if (spi_ops.cs_pull_down)
    {
        spi_ops.cs_pull_down();
    }

    ret = ioctl(fd, SPI_IOC_MESSAGE(1), &tr);

    if (spi_ops.cs_pull_up)
    {
        spi_ops.cs_pull_up();
    }

    if (ret < 0)
    {
        printf("[%s] ioctl return %d\n", __func__, ret);
        return -1;
    }

    return 0;
}
/*
*@function tmc_spi_send
*@brief  向T9 设备发送数据
*@para[in] TxBuf
*               待发送的数据
*@para[in] len
*               待发送的数据长度
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
static int tmc_spi_send(uint8_t *TxBuf, int len)
{
    if (!g_SPI_Fd)
    {
        printf("[%s] device is not exist.\n", __func__);
        return -1;
    }

    if (len > TMC_SEND_MAX)
    {
        printf("[%s] sending data is too long.\n", __func__);
        return -1;
    }

    int outlen = len + TMC_SPI_MAX;
    uint8_t outBuf[outlen];

    memset(outBuf, 0, outlen);

    outBuf[0] = FRAME_TAG;
    outBuf[1] = len >> 8;
    outBuf[2] = len >> 0;
    memcpy(outBuf + 3, TxBuf, len);
    outBuf[outlen - 1] = tmc_spi_crc(TxBuf, len);

    //print("Send", outBuf, outlen);

    return SPI_Write(outBuf, outlen);
}
/*
*@function tmc_spi_receive
*@brief  接收T9 设备返回的数据
*@para[out] RxBuf
*               待接收的数据
*@para[out] len
*               待接收的数据长度
*@para[in] max_wait_time
*               接收数据最大等待时间，以秒为单位
*@return 0:成功，-1:失败
*/
static int tmc_spi_receive(uint8_t *RxBuf, int *len, int max_wait_time)
{
    int flag = 0;
    int findAA = 0;
    int count = DELAY_1_SEC * max_wait_time;
    unsigned int inlen;
    uint8_t sw1, sw2;
    uint8_t crc;
    uint8_t inBuf[TMC_RECE_MAX + TMC_SPI_MAX];

    if (!g_SPI_Fd)
    {
        printf("[%s] device is not exist.\n", __func__);
        return -1;
    }

    memset(inBuf, 0, TMC_RECE_MAX + TMC_SPI_MAX);

    delayT(200000); //200us

    while (count--)
    {
        if (SPI_Read(inBuf, 1) < 0)
        {
            return -1;
        }

        if (inBuf[0] == FRAME_TAG)
        {
            findAA = 1;
            break;
        }
        else if (inBuf[0] == UNDEFINE_FRAME)
        {
            printf("[%s] undefine frame. return %02X\n", __func__, inBuf[0]);
            delayT(3000000);
            return -1;
        }
        else if (inBuf[0] == WRONG_TAG)
        {
            printf("[%s] wrong tag. return %02X\n", __func__, inBuf[0]);
            delayT(3000000);
            return -1;
        }
        else if (inBuf[0] == WRONG_LEN)
        {
            printf("[%s] wrong len. return %02X\n", __func__, inBuf[0]);
            delayT(3000000);
            return -1;
        }
        else if (inBuf[0] == WRONG_CRC)
        {
            printf("[%s] wrong crc. return %02X\n", __func__, inBuf[0]);
            delayT(3000000);
            return -1;
        }
        else if (inBuf[0] == 0xFF)
        {
            //busy
        }
        else
        {
            if (flag <= 10)
            {
                printf("[%s] SPI return %02X\n"

                       ,
                       __func__, inBuf[0]);
                flag++;
            }
        }

        delayT(30000); //30us
    }

    if (findAA)
    {
        if (SPI_Read(inBuf + 1, 2) < 0)
        {
            return -1;
        }
        inlen = (inBuf[1] << 8) | (inBuf[2]);

        if (inlen < 2)
        {
            printf("[%s] inlen is invalid.\n", __func__);
            return -1;
        }

        if ((inlen + 4) > (TMC_RECE_MAX + TMC_SPI_MAX))
        {
            printf("[%s] inlen is invalid.\n", __func__);
            return -1;
        }

        if (SPI_Read(inBuf + 3, inlen + 1) < 0)
        {
            return -1;
        }

        crc = tmc_spi_crc(inBuf + 3, inlen);
        if (crc != inBuf[inlen + 3])
        {
            printf("[%s] crc check failed.\n", __func__);
            return -1;
        }

        if (RxBuf == NULL)
        {
            printf("[%s] RxBuf is nullptr.\n", __func__);
            return -1;
        }
        memcpy(RxBuf, inBuf + 3, inlen);
        sw1 = inBuf[inlen + 3 - 2];
        sw2 = inBuf[inlen + 3 - 1];
        if ((sw1 == 0x00) && (sw2 == 0x00))
        {
            printf("[%s] sw error.\n", __func__);
            return -1;
        }
        if (len)
        {
            *len = inlen;
        }

        //print("Recv", inBuf, inlen + 4);

        delayT(100000); //receive to send, delay 100us
        return 0;
    }
    else
    {
        printf("[%s] not receive tag 0xAA from SPI Slave.\n", __func__);
        return -1;
    }
}

/*
*@function spi_init
*@brief  SPI  驱动初始化
*@para[in] device
*               SPI 驱动
*@para[out] 无
*@return 大于或等于0:成功，-1:失败
*/
int spi_init(char *device)
{
    int fd;
    int ret;
    char *pDev;

    if (g_SPI_Fd)
    {
        return 1;
    }

    if (device == NULL)
    {
        pDev = (char *)default_spi_Device;
    }
    else
    {
        pDev = device;
    }

    fd = open(pDev, O_RDWR);
    if (fd < 0)
    {
        printf("[%s] open the device: %s failed.\n", __func__, pDev);
        abort();
    }
    else
    {
        if (flock(fd, LOCK_EX | LOCK_NB))
        {
            printf("the device was locked.\n");
            sleep(3);
            while (flock(fd, LOCK_EX | LOCK_NB) == 0)
            {
                printf("wait for unlock.\n");
                sleep(3);
            }
        }
    }

    g_SPI_Fd = fd;

    ret = ioctl(fd, SPI_IOC_WR_MODE, &mode);
    if (ret < 0)
    {
        pabort("can't set spi mode.\n");
    }

    ret = ioctl(fd, SPI_IOC_RD_MODE, &mode);
    if (ret < 0)
    {
        pabort("can't get spi mode.\n");
    }

    ret = ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits);
    if (ret < 0)
    {
        pabort("can't set bits per word.\n");
    }

    ret = ioctl(fd, SPI_IOC_RD_BITS_PER_WORD, &bits);
    if (ret < 0)
    {
        pabort("can't get bits per word.\n");
    }

    ret = ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);
    if (ret < 0)
    {
        pabort("can't set max speed hz.\n");
    }

    ret = ioctl(fd, SPI_IOC_RD_MAX_SPEED_HZ, &speed);
    if (ret < 0)
    {
        pabort("can't get max speed hz.\n");
    }

    if (speed >= (1 * 1000 * 1000))
    {
        printf("SPI Open Success: mode=%d, %d bits, %d MHz\n", mode, bits, speed / 1000 / 1000);
    }
    else
    {
        printf("SPI Open Success: mode=%d, %d bits, %d KHz\n", mode, bits, speed / 1000);
    }

    return ret;
}
/*
*@function spi_finish
*@brief  清除SPI 驱动初始化标志
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功，1:失败
*/
int spi_finish()
{
    if (!g_SPI_Fd)
    {
        printf("[%s] device is not exist.\n", __func__);
        return -1;
    }

    close(g_SPI_Fd);
    g_SPI_Fd = 0;

    return SUCCEED;
}
/*
*@function spi_reset
*@brief  SPI 设备复位，暂不支持
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功
*/
int spi_reset()
{
    return SUCCEED;
}
/*
*@function spi_wakeup
*@brief   T9 设备SPI 接口唤醒
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功，-1:失败
*/
int spi_wakeup(void)
{
    int ret = 0;
    uint8_t wakeup = 0x55;

    if (!g_SPI_Fd)
    {
        printf("[%s] device is not exist.\n", __func__);
        return -1;
    }

    //print("Wakeup", &wakeup, 1);

    ret = SPI_Write(&wakeup, 1);
    if (ret < 0)
    {
        printf("[%s] wakeup failed\n", __func__);
        return ret;
    }

    delayT(200000); //200us

    return SUCCEED;
}
/*
*@function spi_sleep
*@brief  T9 设备SPI 接口休眠
*@para[in] void
*@para[out] 无
*@return 0:成功，-1:失败
*/
int spi_sleep(void)
{
    uint8_t sendbuf[2] = {0x02, 0x02};
    uint8_t recebuf[2];
    int len;
    int ret = 0;

    if (!g_SPI_Fd)
    {
        printf("[%s] device is not exist.\n", __func__);
        return -1;
    }

    ret = tmc_spi_send(sendbuf, 2);
    if (ret != 0)
    {
        return ret;
    }

    ret = tmc_spi_receive(recebuf, &len, 1);
    if (ret != 0)
    {
        return ret;
    }

    if ((len != 2) || ((recebuf[0] != 0x90) || (recebuf[1] != 0x00)))
    {
        printf("[%s] sleep failed.\n", __func__);
        return -1;
    }

    return 0;
}
/*
*@function spi_transmit
*@brief  SPI 接口数据传输
*            发送或接收失败会触发重发机制
*            重发次数为3 次
*@para[in] pData
*                待发送的数据
*@para[out] pData
*                待接收的数据
*@return SUCCEED:成功，FAILED:失败
*/
int spi_transmit(TRANSMIT_DATA *pData)
{
    int i, err, RETRY_COUNT = 3;

    for (i = 0; i < RETRY_COUNT; i++)
    {
        err = tmc_spi_send(pData->tx, pData->tx_len);
        if (err)
        {
            continue;
        }

        err = tmc_spi_receive(pData->rx, (int *)&pData->rx_len, pData->max_wait_time);
        if (err)
        {
            continue;
        }

        return SUCCEED;
    }
    return FAILED;
}
/*
void set_spi_cs_pull(void(*pull_up)(void),  void(*pull_down)(void))
{
    spi_ops.cs_pull_up = pull_up;
    spi_ops.cs_pull_down = pull_down;
}
*/
/*
*@function tms_get_spi_driver
*@brief  获取T9 SPI 接口驱动 
*@para[in] void
*@para[out] 无
*@return 返回T9 SPI 接口驱动
*/
TMS_DRIVER *tms_get_spi_driver(void)
{
    spi_ops.init = spi_init;
    spi_ops.finish = spi_finish;
    spi_ops.reset = spi_reset;
    spi_ops.wakeup = spi_wakeup;
    spi_ops.sleep = spi_sleep;
    spi_ops.transmit = spi_transmit;

    return &spi_driver;
}
