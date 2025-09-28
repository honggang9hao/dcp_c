
#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <sys/ioctl.h>
#include <sys/file.h>
#include <linux/types.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <string.h>
#include <fcntl.h>
#include <time.h>
#include "driver.h"

#define TMC_SEND_MAX 261
#define TMC_RECE_MAX 265
#define TMC_I2C_MAX 4

static const char *default_i2c_Device = "/dev/i2c-4";

static uint8_t I2C_SLAVE_ADDR = 0x50; /* I2C slave address */
static int g_I2C_Fd = 0;

static TMS_DRIVER_OPS i2c_ops;
static TMS_DRIVER i2c_driver = {
    "I2C",
    &i2c_ops};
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
*@function tmc_i2c_crc
*@brief  对输入数据计算异或校验值
*@para[in] InBuf
*               待计算数据
*@para[in] len
*               待计算数据长度
*@para[out] 无
*@return 计算结果
*/
static unsigned char tmc_i2c_crc(unsigned char *InBuf, int len)
{
    unsigned char ret = 0;
    int i;

    for (i = 0; i < len; i++)
    {
        ret = ret ^ InBuf[i];
    }
    return ret;
}
/*
*@function I2C_Write
*@brief  向T9 设备写数据
*@para[in] TxBuf
*               待发送的数据
*@para[in] len
*               待发送的数据长度
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
static int I2C_Write(uint8_t *TxBuf, int len)
{
    int ret;
    int fd = g_I2C_Fd;
    struct i2c_rdwr_ioctl_data work_queue;

    work_queue.nmsgs = 1;
    work_queue.msgs = (struct i2c_msg *)malloc(work_queue.nmsgs * sizeof(struct i2c_msg));
    if (!work_queue.msgs)
    {
        printf("[%s] work_queue.msgs alloc error\n", __func__);
        return -1;
    }

    (work_queue.msgs[0]).addr = I2C_SLAVE_ADDR;
    (work_queue.msgs[0]).flags = 0; //write
    (work_queue.msgs[0]).len = (unsigned short)len;
    (work_queue.msgs[0]).buf = TxBuf;

    ret = ioctl(fd, I2C_RDWR, (unsigned long)&work_queue);

    if (work_queue.msgs != NULL)
    {
        free(work_queue.msgs);
        work_queue.msgs = NULL;
    }

    return (ret < 0) ? -1 : 0;
}
/*
*@function I2C_Read
*@brief  向T9 设备读数据
*@para[out] RxBuf
*               待读取的数据
*@para[in] len
*               待读取的数据长度
*@return 0:成功，-1:失败
*/
static int I2C_Read(uint8_t *RxBuf, int len)
{
    int ret;
    int fd = g_I2C_Fd;
    struct i2c_rdwr_ioctl_data work_queue;

    work_queue.nmsgs = 1;
    work_queue.msgs = (struct i2c_msg *)malloc(work_queue.nmsgs * sizeof(struct i2c_msg));
    if (!work_queue.msgs)
    {
        printf("[%s] work_queue.msgs alloc error\n", __func__);
        return -1;
    }
    (work_queue.msgs[0]).addr = I2C_SLAVE_ADDR;
    (work_queue.msgs[0]).flags = 1; //read
    (work_queue.msgs[0]).len = (unsigned short)len;
    (work_queue.msgs[0]).buf = RxBuf;

    ret = ioctl(fd, I2C_RDWR, (unsigned long)&work_queue);

    if (work_queue.msgs != NULL)
    {
        free(work_queue.msgs);
        work_queue.msgs = NULL;
    }

    return (ret < 0) ? -1 : 0;
}
/*
*@function tmc_i2c_send
*@brief  向T9 设备发送数据
*@para[in] TxBuf
*               待发送的数据
*@para[in] len
*               待发送的数据长度
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
static int tmc_i2c_send(uint8_t *TxBuf, int len)
{
    int i, ret;

    if (!g_I2C_Fd)
    {
        printf("[%s] device is not exist.\n", __func__);
        return -1;
    }

    if (len > TMC_SEND_MAX)
    {
        printf("[%s] sending data is too long.\n", __func__);
        return -1;
    }

    int outlen = len + TMC_I2C_MAX + 1;
    uint8_t outBuf[outlen];

    memset(outBuf, 0, outlen);

    outBuf[0] = (uint8_t)(I2C_SLAVE_ADDR << 1);
    outBuf[1] = 0xAA;
    outBuf[2] = len >> 8;
    outBuf[3] = len >> 0;
    memcpy(outBuf + 4, TxBuf, len);
    outBuf[outlen - 1] = tmc_i2c_crc(TxBuf, len);

    //print("Send", outBuf, outlen);

    return I2C_Write(outBuf + 1, outlen - 1);
}
/*
*@function tmc_i2c_receive
*@brief  接收T9 设备返回的数据
*@para[out] RxBuf
*               待接收的数据
*@para[out] len
*               待接收的数据长度
*@para[in] max_wait_time
*               接收数据最大等待时间，以秒为单位
*@return 0:成功，-1:失败
*/
static int tmc_i2c_receive(uint8_t *RxBuf, int *len, int max_wait_time)
{
    int findAA = 0;
    int count = DELAY_1_SEC * max_wait_time;
    unsigned int inlen;
    uint8_t crc;
    uint8_t sw1, sw2;
    uint8_t inBuf[TMC_RECE_MAX];

    if (!g_I2C_Fd)
    {
        printf("[%s] device is not exist.\n", __func__);
        return -1;
    }

    memset(inBuf, 0x00, TMC_RECE_MAX);

    delayT(200000); //200us

    while (count--)
    {
        I2C_Read(inBuf + 1, 3);
        if (inBuf[1] == 0xAA)
        {
            findAA = 1;
            break;
        }
        delayT(30000); //30us
    }

    if (findAA)
    {
        inlen = (inBuf[2] << 8) | (inBuf[3]);
        if (inlen < 2)
        {
            printf("[%s] inlen is invalid.\n", __func__);
            return -1;
        }

        if ((inlen + 5) > TMC_RECE_MAX)
        {
            printf("[%s] inlen is invalid.\n", __func__);
            return -1;
        }

        I2C_Read(inBuf + 4, inlen + 1);

        crc = tmc_i2c_crc(inBuf + 4, inlen);
        if (crc != inBuf[inlen + 4])
        {
            printf("[%s] crc check failed.\n", __func__);
            return -1;
        }

        if (RxBuf == NULL)
        {
            printf("[%s] RxBuf is nullptr.\n", __func__);
            return -1;
        }
        memcpy(RxBuf, inBuf + 4, inlen);
        sw1 = inBuf[inlen + 4 - 2];
        sw2 = inBuf[inlen + 4 - 1];
        if ((sw1 == 0x00) && (sw2 == 0x00))
        {
            printf("[%s] sw error.\n", __func__);
            return -1;
        }
        if (len)
        {
            *len = inlen;
        }

        inBuf[0] = (uint8_t)((I2C_SLAVE_ADDR << 1) | 0x01);
        //print("Recv", inBuf, inlen + 5);
        delayT(100000); //receive to send, delay 100us
        return 0;
    }
    else
    {
        printf("[%s] not receive tag 0xAA from I2C Slave.\n", __func__);
        return -1;
    }
}
/*
*@function i2c_init
*@brief  IIC 驱动初始化
*@para[in] device
*               IIC 驱动
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int i2c_init(char *device)
{
    int fd;
    int ret = 0;
    char *pDev;

    if (g_I2C_Fd)
    {
        return 1;
    }

    if (device == NULL)
    {
        pDev = (char *)default_i2c_Device;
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

    g_I2C_Fd = fd;

    ret = ioctl(fd, I2C_TENBIT, 0);
    if (ret < 0)
    {
        pabort("set i2c bit error.\n");
    }

    ret = ioctl(fd, I2C_SLAVE, I2C_SLAVE_ADDR);
    if (ret < 0)
    {
        pabort("set i2c address error.\n");
    }

    printf("I2C Open Success\n");

    return ret;
}

/*
*@function i2c_finish
*@brief  清除IIC 驱动初始化标志
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功，1:失败
*/
int i2c_finish()
{
    if (!g_I2C_Fd)
    {
        printf("[%s] device is not exist.\n", __func__);
        return -1;
    }

    close(g_I2C_Fd);
    g_I2C_Fd = 0;

    return SUCCEED;
}
/*
*@function i2c_reset
*@brief  IIC 设备复位，暂不支持
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功
*/
int i2c_reset()
{
    return SUCCEED;
}
/*
*@function i2c_wakeup
*@brief   T9 设备IIC 接口唤醒
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功，-1:失败
*/
int i2c_wakeup(void)
{
    unsigned char wkup = 0x55;

    if (!g_I2C_Fd)
    {
        printf("[%s] device is not exist.\n", __func__);
        return -1;
    }

    //print("I2C Wakeup", &wkup, 1);

    I2C_Write(&wkup, 1);

    return 0;
}
/*
*@function i2c_sleep
*@brief  T9 设备IIC 接口休眠，暂不支持外部休眠
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功
*/
int i2c_sleep(void)
{
    return SUCCEED;
}
/*
*@function i2c_transmit
*@brief  IIC 接口数据传输
*            发送或接收失败会触发重发机制
*            重发次数为3 次
*@para[in] pData
*                待发送的数据
*@para[out] pData
*                待接收的数据
*@return SUCCEED:成功，FAILED:失败
*/
int i2c_transmit(TRANSMIT_DATA *pData)
{
    int i, err, RETRY_COUNT = 3;

    for (i = 0; i < RETRY_COUNT; i++)
    {
        err = tmc_i2c_send(pData->tx, pData->tx_len);
        if (err)
        {
            continue;
        }

        err = tmc_i2c_receive(pData->rx, (int *)&pData->rx_len, pData->max_wait_time);
        if (err)
        {
            continue;
        }

        return SUCCEED;
    }
    return FAILED;
}
/*
*@function tms_get_i2c_driver
*@brief  获取T9 IIC 接口驱动 
*@para[in] void
*@para[out] 无
*@return 返回T9 IIC 接口驱动
*/
TMS_DRIVER *tms_get_i2c_driver(void)
{
    i2c_ops.init = i2c_init;
    i2c_ops.finish = i2c_finish;
    i2c_ops.reset = i2c_reset;
    i2c_ops.wakeup = i2c_wakeup;
    i2c_ops.sleep = i2c_sleep;
    i2c_ops.transmit = i2c_transmit;

    return &i2c_driver;
}
