#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "driver.h"
#include "types.h"

TMS_DRIVER *driver = NULL;
/*
*@function tms_get_driver
*@brief 获取设备
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
TMS_DRIVER *tms_get_driver(void)
{
#ifdef ENABLE_SPI
    return tms_get_spi_driver();
#elif defined(ENABLE_I2C)
    return tms_get_i2c_driver();
#endif
}
/*
*@function Initialize_Driver
*@brief 初始化T9 设备
*@para[in] dev_name
*          设备名称
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int Initialize_Driver(char *dev_name)
{
    int rv;

    if (driver != NULL)
    {
        printf("sdk is using the %s driver.\n", driver->name);
        return SUCCEED;
    }

    driver = tms_get_driver();

    if (driver->ops->init != NULL)
    {
        rv = driver->ops->init(dev_name);
        if (rv == FAILED)
        {
            printf("[ERROR] : %s driver's init failed.\n", driver->name);
            return FAILED;
        }
    }
    else
    {
        printf("[ERROR] : could not find %s driver's init.\n", driver->name);
        return FAILED;
    }

    if (driver->ops->wakeup != NULL)
    {
        rv = driver->ops->wakeup();
        if (rv == FAILED)
        {
            printf("[ERROR] : %s driver's wakeup failed.\n", driver->name);
            return FAILED;
        }
    }

    printf("sdk is using the %s driver da.\n", driver->name);
    return SUCCEED;
}
/*
*@function Finalize_Driver
*@brief  使T9  设备休眠
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int Finalize_Driver(void)
{
    int rv;

    if (driver->ops->sleep != NULL)
    {
        printf("Sleep\n");
        rv = driver->ops->sleep();
        if (rv == FAILED)
        {
            printf("[ERROR] : %s driver's sleep failed.\n", driver->name);
            return FAILED;
        }
    }

    if (driver->ops->finish != NULL)
    {
        rv = driver->ops->finish();
        if (rv == FAILED)
        {
            printf("[ERROR] : %s driver's finish failed.\n", driver->name);
            return FAILED;
        }
    }
    else
    {
        printf("[ERROR] : could not find %s driver's finish.\n", driver->name);
        return FAILED;
    }

    printf("sdk's %s driver is closed.\n", driver->name);

    driver = NULL;

    return SUCCEED;
}
/*
*@function Driver_Transmit
*@brief  数据传输
*@para[in] pData
*                传输给T9 的数据
*@para[out] pData
*                T9  响应的数据
*@return SUCCEED:成功，FAILED:失败
*/
int Driver_Transmit(TRANSMIT_DATA *pData)
{
    int rv;

    if (pData == NULL)
    {
        printf("[ERROR] : %s driver's transmit data is null.\n", driver->name);
        return FAILED;
    }

    if (driver->ops->transmit != NULL)
    {
        rv = driver->ops->transmit(pData);
        if (rv == FAILED)
        {
            printf("[ERROR] : %s driver's transmit failed.\n", driver->name);
            return FAILED;
        }
    }
    else
    {
        printf("[ERROR] : could not find %s driver's transmit.\n", driver->name);
        return FAILED;
    }

    return SUCCEED;
}

/*
*@function Driver_wakeup
*@brief 唤醒T9 设备
*@para[in] void
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int Driver_wakeup(void)
{
    int rv = SUCCEED;

    if (driver->ops->wakeup != NULL)
    {
        rv = driver->ops->wakeup();
        if (rv == FAILED)
        {
            printf("[ERROR] : %s driver's wakeup failed.\n", driver->name);
            return FAILED;
        }
    }
    return SUCCEED;
}
