#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "se.h"
#include "types.h"
#include "driver.h"
#include "common.h"

const char *software_ver = "V2.1.2_ZHONGMAN";

unsigned char sdk_init_flag = 0;
/*
*@function getLifecycle
*@brief 获取生命周期
*@para[out] LifeCyc 
*                  0 : 未创建文件系统或未创建成功
*                  1 : 已创建文件系统
*@return SUCCEED:成功，FAILED:失败
*/
int getLifecycle(unsigned char *LifeCyc)
{
    int rv = SUCCEED;
    unsigned char getLCS[] = {0x80, 0xB0, 0x00, 0x00, 0x03, 0x00, 0x01, 0x01};

    rv = sendApdu(getLCS, sizeof(getLCS));
    if (rv == ERR_SE_FILE_NOT_EXIST)
    {
        *LifeCyc = 0x00;
        return SUCCEED;
    }
    else if (rv != SUCCEED)
    {
        printf("[%s] %d :getLCS failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }
    if ((RecvBuf[0] == 0x00) || (RecvBuf[0] == 0x01))
    {
        *LifeCyc = RecvBuf[0];
    }
    else
    {
        printf("LifeCyc = %d \n", RecvBuf[0]);
    }

    //*LifeCyc = (RecvBuf[0] == 0x01) ? 0x01 : 0x00;

end:
    return rv;
}
/*
*@function buildFilesys
*@brief 创建文件系统
*@para[in] void
*@return SUCCEED:成功，FAILED:失败
*/
int buildFilesys(void)
{
    int rv, rst = FAILED;
    TRANSMIT_DATA apdu;
    unsigned int rlen = 0;
    int i, j, flag = 0;

    unsigned char createFilesys[] = {
        0x80, 0xE0, 0x00, 0x00, 0x12,
        0x84, 0x00, 0x01, 0x00, 0x0A, 0x00, 0x10, 0x0F, 0x00, // 10 sm4 file
        0x81, 0x00, 0x01, 0x00, 0x01, 0x00, 0x60, 0x0F, 0x00, // 1 sm2 file
    };
    unsigned char Filesys[] = {
        0x81, 0x00, 0x01, 0x00, 0x01, 0x00, 0x60, 0x0F, 0x00, // 1 sm2 file
        0x84, 0x00, 0x01, 0x00, 0x0A, 0x00, 0x10, 0x0F, 0x00, // 10 sm4 file
    };
    unsigned char enumFilesys[] = {0x80, 0xE2, 0x00, 0x00, 0x00};
    unsigned char fileinfo[FILE_INFO_DATA_LEN] = {0x00};
    unsigned char tempfilesys[SC_MAX_CACHE_SIZE];

    memcpy(apduBuf, enumFilesys, sizeof(enumFilesys));
    apdu.max_wait_time = 1;
    apdu.tx = apduBuf;
    apdu.tx_len = sizeof(enumFilesys);
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);

    if (rv == ERR_SE_USE_NOT_SATISFIED)
    { //have no filesys
        memcpy(apduBuf, createFilesys, sizeof(createFilesys));
        apdu.max_wait_time = 3;
        apdu.tx = apduBuf;
        apdu.tx_len = sizeof(createFilesys);
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :createFilesys failed %04X.\n", __func__, __LINE__, rv);
            return FAILED;
        }

        rv = sendApdu(enumFilesys, sizeof(enumFilesys));
        if (rv != SUCCEED)
        {
            printf("[%s] %d :enumFilesys failed2 %04X.\n", __func__, __LINE__, rv);
            return FAILED;
        }
        else
        {
            if (memcmp(&RecvBuf[0], Filesys, sizeof(Filesys)) != 0)
            {
                printf("[%s] %d :enumFilesys failed.\n", __func__, __LINE__);
                return FAILED;
            }
        }
    }
    else if (rv == SUCCEED)
    { // 判断文件系统是否完整
        rlen = apdu.rx_len;
        if (((rlen % FILE_INFO_DATA_LEN) != 0))
        { //判断enum返回的数据长度
            printf("[%s] %d :enumFilesys len is  %04X error .\n", __func__, __LINE__, rlen);
            return FAILED;
        }
        if (memcmp(&RecvBuf[0], Filesys, sizeof(Filesys)) == 0)
        {
            printf("[%s] %d :filesys is created.\n", __func__, __LINE__);
            return SUCCEED;
        }
        else
        { //必须和Filesys中的内容保持一致
            memcpy(tempfilesys, RecvBuf, rlen);
            for (i = 0; i < sizeof(Filesys); i += FILE_INFO_DATA_LEN)
            {
                memcpy(fileinfo, &Filesys[i], FILE_INFO_DATA_LEN);
                flag = 0;
                for (j = 0; j < rlen; j += FILE_INFO_DATA_LEN)
                {
                    if (memcmp(fileinfo, &tempfilesys[j], FILE_INFO_DATA_LEN) == 0)
                    {
                        flag = 1;
                        break;
                    }
                }
                if (flag != 1)
                { //0x80,0xE0,0x00,0x00,0x9,
                    memcpy(apduBuf, createFilesys, 4);
                    apduBuf[4] = FILE_INFO_DATA_LEN;
                    memcpy(&apduBuf[5], fileinfo, FILE_INFO_DATA_LEN);
                    apdu.max_wait_time = 3;
                    apdu.tx = apduBuf;
                    apdu.tx_len = FILE_INFO_DATA_LEN + APDU_HEADER_SIZE;
                    apdu.rx = RecvBuf;
                    apdu.rx_len = sizeof(RecvBuf);
                    rv = transmit_apdu(&apdu);
                    if (rv != SUCCEED)
                    {
                        printf("[%s] %d :createFilesys failed %04X.\n", __func__, __LINE__, rv);
                        return FAILED;
                    }
                }
            }
            //最后再check 一次
            rv = sendApdu(enumFilesys, sizeof(enumFilesys));
            if (rv != SUCCEED)
            {
                printf("[%s] %d :enumFilesys failed2 %04X.\n", __func__, __LINE__, rv);
                return FAILED;
            }
            else
            {
                if (memcmp(&RecvBuf[0], Filesys, sizeof(Filesys)) != 0)
                {
                    printf("[%s] %d :enumFilesys failed.\n", __func__, __LINE__);
                    return FAILED;
                }
            }
        }
    }
    else
    {
        printf("[%s] %d :enumFilesys failed1 %04X.\n", __func__, __LINE__, rv);
        return FAILED;
    }

    return SUCCEED;
}
/*
*@function personal
*@brief 创建文件系统
*@return SUCCEED:成功，FAILED:失败
*/
int personal(void)
{
    return buildFilesys();
}
/*
*@function isInitialize
*@brief 判断T9 SDK是否初始化
*@para[in] void
*@para[out] void
*@return SUCCEED:已初始化，FAILED:未初始化
*/
int isInitialize(void)
{
    if (!sdk_init_flag)
    {
        printf("The tms_initialize function should be executed first.\n");
        return FAILED;
    }
    return SUCCEED;
}
/*
*@function tms_initialize
*@brief  初始化 SDK，连接 T9 设备 
*            执行其他函数前必须执行此函数，tms_get_functionlist 除外
*@para[in] dev_name 
*                驱动的字符设备名称
*@para[in] deleteFlag 
*                 是否删除文件系统标志
*                0 : 不删除
*                1: 删除
*@para[out] void
*@return SUCCEED:成功，FAILED:失败
*/
int tms_initialize(char *dev_name, unsigned char deleteFlag)
{
    int rv;

    printf("<tms_initialize= %s sdk_init_flag=%d>\n", __func__, sdk_init_flag);

    if (!sdk_init_flag)
    {
        rv = Initialize_Driver(dev_name);
        if (rv != SUCCEED)
        {
            return FAILED;
        }

        sdk_init_flag = 1;
    }

    rv = patch();
    if (rv != SUCCEED)
    {
        printf("[%s] %d :patch failed %04X.\n", __func__, __LINE__, rv);
        return FAILED;
    }

    rv = personal();
    if (rv != SUCCEED)
    {
        return FAILED;
    }

    return SUCCEED;
}
/*
*@function tms_finalize
*@brief 释放 SDK 相关资源，断开与 T9 设备的连接。
*          执行此函数后，需要重新执行 tms_initialize 才可使用 SDK 其他接口
*@para[in] void
*@para[out] void
*@return SUCCEED:成功，FAILED:失败
*/
int tms_finalize(void)
{
    int rv;

    printf("<%s>\n", __func__);

    if (sdk_init_flag)
    {
        rv = Finalize_Driver();
        if (rv != SUCCEED)
        {
            return FAILED;
        }
        sdk_init_flag = 0;
    }

    return SUCCEED;
}
/*
*@function tms_get_keyfile_status
*@brief 获取HSM中密钥文件状态
*@para[in] fileID 密钥文件ID 
*@para[in] algtype 密钥算法类型
*                 SM2_FILE_TAG    0x81
*                 ECC_FILE_TAG    0x82
*                 RSA_FILE_TAG    0x83
*                 SM4_FILE_TAG    0x84
*                 AES_FILE_TAG     0x85
*@para[out] void
*@return SUCCEED:成功，FAILED:失败，
*             0x6A82 文件不存在，0x6974 密钥不存在
*/
int tms_get_keyfile_status(unsigned short fileID, unsigned char algtype)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;

    printf("<%s>\n", __func__);

    unsigned char get_key[] = {0x80, 0xEE, 0x00, 0x00, 0x03};
    if (isInitialize())
    {
        return FAILED;
    }
    if ((algtype < SM2_FILE_TAG) || (algtype > AES_FILE_TAG))
    {
        printf("[%s] %d :algtype is error.\n", __func__, __LINE__);
        return FAILED;
    }
    apdu.max_wait_time = 1;
    apdu.tx = apduBuf;

    apdu.tx_len = 0;
    apduBuf[apdu.tx_len++] = 0x80;
    apduBuf[apdu.tx_len++] = 0xEE;
    apduBuf[apdu.tx_len++] = 0x00;
    apduBuf[apdu.tx_len++] = 0x00;
    apduBuf[apdu.tx_len++] = 0x03;
    apduBuf[apdu.tx_len++] = algtype;
    apduBuf[apdu.tx_len++] = (unsigned char)(fileID >> 8);
    apduBuf[apdu.tx_len++] = (unsigned char)(fileID & 0x00FF);
    //  apdu.max_wait_time = 1;
    // apdu.tx = apduBuf;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        return rv;
    }
    if (!(apdu.rx[0] & 0x80))
    {
        printf("[%s] %d :ERR_NO_KEY_EXIST.\n", __func__, __LINE__);
        rv = ERR_NO_KEY_EXIST;
        return rv;
    }
    return rv;
}
/*
*@function tms_get_version
*@brief 获取版本号，SDK软件版本号+ 固件版本号
*@para[out] ver
*                  存放版本号的空间指针
*@para[out] ver_len
*                  版本号长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_get_version(unsigned char *ver, unsigned int *ver_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    int version_len = (int)(strlen(software_ver) + FIRMWARE_VER);

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (ver_len == NULL)
    {
        printf("[%s] %d :parameter ver_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (ver == NULL)
    { //返回实际响应长度
        *ver_len = version_len;
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*ver_len < version_len)
        {
            printf("[%s] %d :ver_len(%d) is less than %d bytes. \n", __func__, __LINE__, *ver_len, version_len);
            rv = FAILED;
            goto end;
        }
    }

    *ver_len = 0;

    apdu.tx_len = 0;
    apduBuf[apdu.tx_len++] = 0xFC;
    apduBuf[apdu.tx_len++] = 0xFF;
    apduBuf[apdu.tx_len++] = 0x0B;
    apduBuf[apdu.tx_len++] = 0x05;
    apduBuf[apdu.tx_len++] = 0x00;

    apdu.max_wait_time = 1;
    apdu.tx = apduBuf;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    if (apdu.rx_len)
    {
        if (ver)
        {
            strncpy((char *)ver, software_ver, strlen(software_ver));
            hex2Char(ver + strlen(software_ver), apdu.rx, apdu.rx_len);
        }

        if (ver_len)
        {
            *ver_len = strlen(software_ver) + FIRMWARE_VER;
        }
    }

end:

    return rv;
}
/*
*@function tms_get_rand
*@brief 获取随机数
*@para[out] rand
*                  存放随机数的空间指针
*@para[in] rand_len
*                  随机数长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_get_rand(unsigned char *rand, unsigned int rand_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char get_len;
    unsigned int remain_len = rand_len;
    unsigned int off = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (rand == NULL)
    {
        printf("[%s] %d :parameter rand is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (rand_len <= 0x00)
    {
        printf("[%s] %d :parameter rand_len(%d) is invalid.\n", __func__, __LINE__, rand_len);
        rv = FAILED;
        goto end;
    }

    apdu.max_wait_time = 1;
    apdu.tx = apduBuf;
    apdu.tx_len = 5;

    apduBuf[0] = 0x80;
    apduBuf[1] = 0x84;
    apduBuf[2] = 0x00;
    apduBuf[3] = 0x00;

    while (remain_len)
    {
        //set current random length
        get_len = (remain_len > 255) ? 255 : remain_len;
        apduBuf[4] = get_len;

        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }

        if (apdu.rx_len)
        {
            get_len = (apdu.rx_len > get_len) ? get_len : apdu.rx_len;
            if (rand)
            {
                memcpy(rand + off, apdu.rx, apdu.rx_len);
            }
        }
        off += get_len;
        remain_len -= get_len;
    }

end:

    return rv;
}
/*
*@function tms_write_data
*@brief 向安全存储区中写入数据 
*          最大支持 16K 字节数据存储功能
*@para[in] data
*               写入的数据
*@para[in] data_off
*               数据在存储区中的偏移
*@para[in] data_len
*               写入数据的长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_write_data(unsigned char *data, unsigned int data_off, unsigned int data_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    int len = 0, off = data_off, sendlen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (data == NULL)
    {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if ((data_off + data_len) > DATA_LEN)
    {
        printf("[%s] %d :data_off(%d) + data_len(%d) is greater than %d.\n", __func__, __LINE__, data_off, data_len, DATA_LEN);
        rv = FAILED;
        goto end;
    }

    while (len < data_len)
    {
        sendlen = (data_len - len) > BINARY_MAX_SIZE ? BINARY_MAX_SIZE : (data_len - len);

        apdu.tx_len = 0;
        apduBuf[apdu.tx_len++] = 0x80;
        apduBuf[apdu.tx_len++] = 0xD6;
        apduBuf[apdu.tx_len++] = (unsigned char)(off >> 8);
        apduBuf[apdu.tx_len++] = (unsigned char)(off & 0x00FF);
        apduBuf[apdu.tx_len++] = (unsigned char)(sendlen + 2);
        apduBuf[apdu.tx_len++] = (unsigned char)(DATA_STORAGE_ID >> 8);
        apduBuf[apdu.tx_len++] = (unsigned char)(DATA_STORAGE_ID & 0x00FF);
        memcpy(apduBuf + apdu.tx_len, data + len, sendlen);
        apdu.tx_len += sendlen;

        apdu.max_wait_time = 1;
        apdu.tx = apduBuf;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }

        off += sendlen;
        len += sendlen;
    }

end:

    return rv;
}
/*
int tms_write_data_ext(unsigned short fid,unsigned char *data, unsigned int data_off, unsigned int data_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    int len = 0,off = data_off,sendlen=0;

    printf("<%s>\n", __func__);

    if (isInitialize()) {
        rv = FAILED;
        goto end;
    }

    if (data == NULL) {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }
    if(fid == 0x0001)
    {
    	printf("[%s] %d :fid is error.\n", __func__, __LINE__);
    	rv = FAILED;
        goto end;
    }
    if ((data_off + data_len) > DATA_LEN) {
        printf("[%s] %d :data_off(%d) + data_len(%d) is greater than %d.\n", __func__, __LINE__, data_off, data_len, DATA_LEN);
        rv = FAILED;
        goto end;
    }

    while (len < data_len) {
        sendlen = (data_len - len) > BINARY_MAX_SIZE ? BINARY_MAX_SIZE : (data_len - len);
        
        apdu.tx_len = 0;
        apduBuf[apdu.tx_len++] = 0x80;
        apduBuf[apdu.tx_len++] = 0xD6;
        apduBuf[apdu.tx_len++] = (unsigned char)(off >> 8);
        apduBuf[apdu.tx_len++] = (unsigned char)(off & 0x00FF);
        apduBuf[apdu.tx_len++] = (unsigned char)(sendlen + 2);
        apduBuf[apdu.tx_len++] = (unsigned char)(fid >> 8);
        apduBuf[apdu.tx_len++] = (unsigned char)(fid & 0x00FF);
        memcpy(apduBuf + apdu.tx_len, data + len, sendlen);
        apdu.tx_len += sendlen;

        apdu.max_wait_time = 1;
        apdu.tx = apduBuf;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if(rv != SUCCEED)    {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }

        off += sendlen;
        len += sendlen;
    }

end:
    
    return rv;
}
*/
/*
*@function tms_read_data
*@brief 从安全存储区中获取数据 
*@para[out] data
*               读取的数据
*@para[in] data_off
*               数据在存储区中的偏移
*@para[in] data_len
*               读取数据的长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_read_data(unsigned char *data, unsigned int data_off, unsigned int data_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    int len = 0, off = data_off, readlen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if ((data_off + data_len) > DATA_LEN)
    {
        printf("[%s] %d :data_off(%d) + data_len(%d) is greater than %d.\n", __func__, __LINE__, data_off, data_len, DATA_LEN);
        rv = FAILED;
        goto end;
    }

    if (data == NULL)
    {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    while (len < data_len)
    {
        readlen = (data_len - len) > APDU_BODY_MAX_SIZE ? APDU_BODY_MAX_SIZE : (data_len - len);

        apdu.tx_len = 0;
        apduBuf[apdu.tx_len++] = 0x80;
        apduBuf[apdu.tx_len++] = 0xB0;
        apduBuf[apdu.tx_len++] = (unsigned char)(off >> 8);
        apduBuf[apdu.tx_len++] = (unsigned char)(off & 0x00FF);
        apduBuf[apdu.tx_len++] = 0x03;
        apduBuf[apdu.tx_len++] = (unsigned char)(DATA_STORAGE_ID >> 8);
        apduBuf[apdu.tx_len++] = (unsigned char)(DATA_STORAGE_ID & 0x00FF);
        apduBuf[apdu.tx_len++] = (unsigned char)readlen;

        apdu.max_wait_time = 1;
        apdu.tx = apduBuf;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }

        if (apdu.rx_len)
        {
            if (data)
            {
                memcpy(data + len, apdu.rx, apdu.rx_len);
            }
        }

        off += readlen;
        len += readlen;
    }

end:

    return rv;
}
/*
int tms_read_data_ext(unsigned short fid,unsigned char *data, unsigned int data_off, unsigned int data_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    int len = 0,off = data_off, readlen=0;

    printf("<%s>\n", __func__);

    if (isInitialize()) {
        rv = FAILED;
        goto end;
    }

    if ((data_off + data_len) > DATA_LEN) {
        printf("[%s] %d :data_off(%d) + data_len(%d) is greater than %d.\n", __func__, __LINE__, data_off, data_len, DATA_LEN);
        rv = FAILED;
        goto end;
    }

    if (data == NULL) {
        printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    while (len < data_len) {
        readlen = (data_len - len) > APDU_BODY_MAX_SIZE ? APDU_BODY_MAX_SIZE : (data_len - len);
        
        apdu.tx_len = 0;
        apduBuf[apdu.tx_len++] = 0x80;
        apduBuf[apdu.tx_len++] = 0xB0;
        apduBuf[apdu.tx_len++] = (unsigned char)(off >> 8);
        apduBuf[apdu.tx_len++] = (unsigned char)(off & 0x00FF);
        apduBuf[apdu.tx_len++] = 0x03;
        apduBuf[apdu.tx_len++] = (unsigned char)(fid >> 8);
        apduBuf[apdu.tx_len++] = (unsigned char)(fid & 0x00FF);
        apduBuf[apdu.tx_len++] = (unsigned char)readlen;

        apdu.max_wait_time = 1;
        apdu.tx = apduBuf;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if(rv != SUCCEED)    {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }

        if(apdu.rx_len) {
            if (data) {
                memcpy(data + len, apdu.rx, apdu.rx_len);
            }
        }

        off += readlen;
        len += readlen;
    }

end:
    
    return rv;
}
*/
TMS_FUNCTION_LIST t9_function_list = {
    tms_initialize,
    tms_finalize,
    tms_get_version,
    tms_get_rand,
    tms_write_data,
    //   tms_write_data_ext,
    tms_read_data,
    //  tms_read_data_ext,
    tms_sm2_genkeypair,
    tms_sm2_import_pubkey,
    tms_sm2_import_prikey,
    tms_sm2_export_pubkey,
    tms_sm2_encrypt,
    tms_sm2_decrypt,
    tms_sm2_with_sm3_signature,
    tms_sm2_with_sm3_verify,
    tms_sm2_signature,
    tms_sm2_verify,
    tms_sm2_ext_encrypt,
    tms_sm2_ext_decrypt,
    tms_sm2_ext_signature,
    tms_sm2_ext_verify,
    tms_rsa_genkeypair,
    tms_rsa_import_pubkey,
    tms_rsa_import_prikey,
    tms_rsa_export_pubkey,
    tms_rsa_encrypt,
    tms_rsa_decrypt,
    tms_rsa_signature,
    tms_rsa_verify,
    tms_ecc_genkeypair,
    tms_ecc_import_pubkey,
    tms_ecc_import_prikey,
    tms_ecc_export_pubkey,
    tms_ecc_signature,
    tms_ecc_verify,
    tms_sm4_genkey,
    tms_sm4_import_key,
    tms_sm4_init_ext,
    tms_sm4_init,
    tms_sm4_update,
    tms_sm4_final,
    tms_aes_genkey,
    tms_aes_import_key,
    tms_aes_init_ext,
    tms_aes_init,
    tms_aes_update,
    tms_aes_final,
    tms_sm3_init,
    tms_sm3_update,
    tms_sm3_final,
    tms_sm3,
    tms_sha256_init,
    tms_sha256_update,
    tms_sha256_final,
    tms_sha256,
    tms_kdf_hmac_sha256,
    tms_get_keyfile_status,
};
/*
*@function tms_get_functionlist
*@brief 获取 SDK 支持的函数指针列表
*@para[out] ppFunctionList
*                  函数指针列表
*@para[out] void
*@return SUCCEED:成功，FAILED:失败
*/
int tms_get_functionlist(TMS_FUNCTION_LIST_PTR_PTR ppFunctionList)
{
    printf("<%s>\n", __func__);

    if (ppFunctionList == NULL)
    {
        printf("[%s] %d :parameter ppFunctionList is null.\n", __func__, __LINE__);
        return FAILED;
    }
    *ppFunctionList = &t9_function_list;

    return SUCCEED;
}
