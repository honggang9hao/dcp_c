#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "se.h"
#include "common.h"
#include "driver.h"
/*
*@function tms_sha256_init
*@brief 初始化 SHA256 算法
*@para[in] void
*@para[out] void
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sha256_init(void)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int off = 0, len = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    //set apdu header
    buf[0] = 0x80;
    buf[1] = 0xFC;
    buf[2] = PKG_FIRST; //first block
    buf[3] = HASH_SHA256;
    buf[4] = 0x00;

    apdu.max_wait_time = 1;
    apdu.tx = buf;
    apdu.tx_len = APDU_HEADER_SIZE;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

end:

    return rv;
}
/*
*@function tms_sha256_update
*@brief 计算消息的 SHA256  摘要
*@para[in] data
*                待哈希的消息
*@para[in] data_len
*                待哈希的消息长度
*@para[out] void
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sha256_update(unsigned char *data, unsigned int data_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int off = 0, len = 0;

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

    if (data_len <= 0x00)
    {
        printf("[%s] %d :parameter data_len(%d) is invalid.\n", __func__, __LINE__, data_len);
        rv = FAILED;
        goto end;
    }

    //set apdu header
    buf[0] = 0x80;
    buf[1] = 0xFC;
    buf[2] = PKG_MID; //mid block
    buf[3] = HASH_SHA256;

    if (data_len <= APDU_BODY_MAX_SIZE)
    {
        buf[4] = (unsigned char)data_len;
        memcpy(buf + APDU_HEADER_SIZE, data, data_len);

        apdu.max_wait_time = 1;
        apdu.tx = buf;
        apdu.tx_len = data_len + APDU_HEADER_SIZE;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }
    }
    else
    {
        while (off < data_len)
        {

            if ((data_len - off) > APDU_BODY_MAX_SIZE)
            {
                len = APDU_BODY_MAX_SIZE;
            }
            else
            {
                len = (data_len - off);
            }

            buf[4] = (unsigned char)len;
            memcpy(buf + APDU_HEADER_SIZE, data + off, len);
            off += len;

            apdu.max_wait_time = 1;
            apdu.tx = buf;
            apdu.tx_len = APDU_HEADER_SIZE + len;
            apdu.rx = RecvBuf;
            apdu.rx_len = sizeof(RecvBuf);
            rv = transmit_apdu(&apdu);
            if (rv != SUCCEED)
            {
                printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
                rv = FAILED;
                goto end;
            }
        }
    }

end:

    return rv;
}
/*
*@function tms_sha256_final
*@brief 计算消息的 SHA256 哈希
*@para[in] data
*                待哈希的消息
*@para[in] data_len
*                待哈希的消息长度
*@para[out] hash
*               哈希结果
*@para[out] hash_len
*               哈希结果长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sha256_final(unsigned char *data, unsigned int data_len, unsigned char *hash, unsigned int *hash_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int off = 0, len = 0;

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

    if (data_len <= 0x00)
    {
        printf("[%s] %d :parameter data_len(%d) is invalid.\n", __func__, __LINE__, data_len);
        rv = FAILED;
        goto end;
    }

    if (hash_len == NULL)
    {
        printf("[%s] %d :parameter hash_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (hash == NULL)
    { //返回实际响应长度
        *hash_len = SHA256_HASH_SIZE;
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*hash_len < SHA256_HASH_SIZE)
        {
            printf("[%s] %d :hash_len(%d) is less than %d bytes. \n", __func__, __LINE__, *hash_len, SHA256_HASH_SIZE);
            rv = FAILED;
            goto end;
        }
    }

    *hash_len = 0;

    //set apdu header
    buf[0] = 0x80;
    buf[1] = 0xFC;
    buf[2] = PKG_MID; //mid block
    buf[3] = HASH_SHA256;

    if (data_len <= APDU_BODY_MAX_SIZE)
    {
        buf[2] = PKG_LAST; //last block
        buf[4] = (unsigned char)data_len;
        memcpy(buf + APDU_HEADER_SIZE, data, data_len);

        apdu.max_wait_time = 1;
        apdu.tx = buf;
        apdu.tx_len = data_len + APDU_HEADER_SIZE;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }
    }
    else
    {
        while (off < data_len)
        {

            if ((data_len - off) > APDU_BODY_MAX_SIZE)
            {
                len = APDU_BODY_MAX_SIZE;
            }
            else
            {
                len = (data_len - off);
                buf[2] = PKG_LAST; //last block
            }

            buf[4] = (unsigned char)len;
            memcpy(buf + APDU_HEADER_SIZE, data + off, len);
            off += len;

            apdu.max_wait_time = 1;
            apdu.tx = buf;
            apdu.tx_len = APDU_HEADER_SIZE + len;
            apdu.rx = RecvBuf;
            apdu.rx_len = sizeof(RecvBuf);
            rv = transmit_apdu(&apdu);
            if (rv != SUCCEED)
            {
                printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
                rv = FAILED;
                goto end;
            }
        }
    }

    if (apdu.rx_len)
    {
        if (hash)
        {
            memcpy(hash, apdu.rx, apdu.rx_len);
        }

        if (hash_len)
        {
            *hash_len = apdu.rx_len;
        }
    }

end:

    return rv;
}

/*
*@function tms_sha256
*@brief 计算消息的 SHA256 哈希，适用于一次性计算
*@para[in] data
*                待哈希的消息
*@para[in] data_len
*                待哈希的消息长度
*@para[out] hash
*               哈希结果
*@para[out] hash_len
*               哈希结果长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_sha256(unsigned char *data, unsigned int data_len, unsigned char *hash, unsigned int *hash_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int off = 0, len = 0;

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

    if (data_len <= 0x00)
    {
        printf("[%s] %d :parameter data_len(%d) is invalid.\n", __func__, __LINE__, data_len);
        rv = FAILED;
        goto end;
    }

    if (hash_len == NULL)
    {
        printf("[%s] %d :parameter hash_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (hash == NULL)
    { //返回实际响应长度
        *hash_len = SHA256_HASH_SIZE;
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*hash_len < SHA256_HASH_SIZE)
        {
            printf("[%s] %d :hash_len(%d) is less than %d bytes. \n", __func__, __LINE__, *hash_len, SHA256_HASH_SIZE);
            rv = FAILED;
            goto end;
        }
    }

    *hash_len = 0;

    //set apdu header
    buf[0] = 0x80;
    buf[1] = 0xFC;
    buf[2] = PKG_UNIQUE;
    buf[3] = HASH_SHA256;

    if (data_len <= APDU_BODY_MAX_SIZE)
    {
        buf[4] = (unsigned char)data_len;
        memcpy(buf + APDU_HEADER_SIZE, data, data_len);

        apdu.max_wait_time = 1;
        apdu.tx = buf;
        apdu.tx_len = data_len + APDU_HEADER_SIZE;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            rv = FAILED;
            goto end;
        }
    }
    else
    {
        while (off < data_len)
        {

            if ((data_len - off) > APDU_BODY_MAX_SIZE)
            {
                len = APDU_BODY_MAX_SIZE;
                if (off == 0x00)
                {
                    buf[2] = PKG_FIRST; //first block
                }
                else
                {
                    buf[2] = PKG_MID; //mid block
                }
            }
            else
            {
                len = (data_len - off);
                buf[2] = PKG_LAST; //last block
            }

            buf[4] = (unsigned char)len;
            memcpy(buf + APDU_HEADER_SIZE, data + off, len);
            off += len;

            apdu.max_wait_time = 1;
            apdu.tx = buf;
            apdu.tx_len = APDU_HEADER_SIZE + len;
            apdu.rx = RecvBuf;
            apdu.rx_len = sizeof(RecvBuf);
            rv = transmit_apdu(&apdu);
            if (rv != SUCCEED)
            {
                printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
                rv = FAILED;
                goto end;
            }
        }
    }

    if (apdu.rx_len)
    {
        if (hash)
        {
            memcpy(hash, apdu.rx, apdu.rx_len);
        }

        if (hash_len)
        {
            *hash_len = apdu.rx_len;
        }
    }

end:

    return rv;
}

/*
 *@function tms_kdf_hmac_sha256
 *@brief  基于SHA256-HMAC的密钥扩展
 *           
 *@para[in] rootkeyid(SM4)
 *          原始密钥长度
 *@para[in] salt
 *          盐
 *@para[in] saltlen
 *          盐的长度
 *@para[in] info
 *          info
 *@para[in] info_len
 *          info长度
 *@para[in] L
 *          扩展密钥长度
 *@para[in] sessionkeyid(SM4)
 *          将扩展结果存入sessionkeyid指定的文件中
 */
int tms_kdf_hmac_sha256(unsigned int rootkeyid, unsigned char *salt, unsigned int saltlen, unsigned char *info, unsigned int info_len, unsigned int sessionkeyid)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;
    int dataoff = 0;
    unsigned char blocknum = 0;
    int off = 0, len = 0;
    unsigned char *databak = NULL;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }
    if (saltlen > 0)
    {
        if (salt == NULL)
        {
            printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
            rv = FAILED;
            goto end;
        }
    }
    if (info_len > 0)
    {
        if (info == NULL)
        {
            printf("[%s] %d :parameter data is null.\n", __func__, __LINE__);
            rv = FAILED;
            goto end;
        }
    }
    if (sessionkeyid != 0x00)
    {
        printf("[%s] %d :sessionkeyid  is error.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    dataLen = 8 + saltlen + info_len; //8 = 2bytes rootkeyfid+2bytes sessionkeyfid +2bytes len of salt+2bytes len of info
    if (dataLen > 2048)
    {
        printf("[%s] %d :space is not enough .\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }
    databak = (unsigned char *)malloc(dataLen);
    if (databak == NULL)
    {
        printf("[%s] %d :databak malloc error.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }
    databak[dataoff++] = (unsigned char)(rootkeyid >> 8);
    databak[dataoff++] = (unsigned char)(rootkeyid);
    databak[dataoff++] = (unsigned char)(sessionkeyid >> 8);
    databak[dataoff++] = (unsigned char)(sessionkeyid);
    databak[dataoff++] = (unsigned char)(saltlen >> 8);
    databak[dataoff++] = (unsigned char)(saltlen);
    memcpy(databak + dataoff, salt, saltlen);
    dataoff += saltlen;
    databak[dataoff++] = (unsigned char)(info_len >> 8);
    databak[dataoff++] = (unsigned char)(info_len);
    memcpy(databak + dataoff, info, info_len);
    dataoff += info_len;
    //set apdu header
    buf[0] = 0x80;
    buf[1] = 0xFB;
    buf[2] = PKG_UNIQUE;
    buf[3] = blocknum;

    if (dataLen <= APDU_BODY_MAX_SIZE)
    {
        buf[4] = (unsigned char)dataLen;
        memcpy(buf + APDU_HEADER_SIZE, databak, dataLen);

        apdu.max_wait_time = 1;
        apdu.tx = buf;
        apdu.tx_len = dataLen + APDU_HEADER_SIZE;
        apdu.rx = RecvBuf;
        apdu.rx_len = sizeof(RecvBuf);
        rv = transmit_apdu(&apdu);
        if (rv != SUCCEED)
        {
            printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
            //rv = FAILED;
            goto end;
        }
    }
    else
    {
        while (off < dataLen)
        {

            if ((dataLen - off) > APDU_BODY_MAX_SIZE)
            {
                len = APDU_BODY_MAX_SIZE;
                if (off == 0x00)
                {
                    buf[2] = PKG_FIRST; //first block
                }
                else
                {
                    buf[2] = PKG_MID; //mid block
                }
            }
            else
            {
                len = (dataLen - off);
                buf[2] = PKG_LAST; //last block
            }
            buf[3] = blocknum;
            blocknum++;
            buf[4] = (unsigned char)len;
            memcpy(buf + APDU_HEADER_SIZE, databak + off, len);
            off += len;

            apdu.max_wait_time = 1;
            apdu.tx = buf;
            apdu.tx_len = APDU_HEADER_SIZE + len;
            apdu.rx = RecvBuf;
            apdu.rx_len = sizeof(RecvBuf);
            rv = transmit_apdu(&apdu);
            if (rv != SUCCEED)
            {
                printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
                //  rv = FAILED;
                goto end;
            }
        }
    }

end:

    return rv;
}
