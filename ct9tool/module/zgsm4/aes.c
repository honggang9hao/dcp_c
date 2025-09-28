#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "se.h"
#include "types.h"
#include "driver.h"
#include "common.h"

#define MODE_ECB 0xAA
#define MODE_CBC 0x55
#define FILE_KEY 0x00
#define EXT_KEY 0x01

unsigned char flag_aes;
unsigned char init_mode_aes;
/*
*@function tms_aes_genkey
*@brief 向指定文件中生成AES密钥
*          再次对同一文件执行，将会覆盖原有密钥
*@para[in] keyid
*                AES 的文件 ID
*@para[in] aes_bit_len
*                AES 密钥 bit 位数，支持 128 位和 256 位
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int tms_aes_genkey(unsigned short keyid, unsigned int aes_bit_len)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    //set apdu header
    buf[0] = 0x80;
    buf[1] = 0xA0;
    buf[2] = 0x00;
    buf[3] = 0x00;

    //set apdu body
    apduBuf[dataLen++] = AES_FILE_TAG;
    apduBuf[dataLen++] = (unsigned char)(keyid >> 8);
    apduBuf[dataLen++] = (unsigned char)(keyid & 0x00FF);
    apduBuf[dataLen++] = (unsigned char)(aes_bit_len >> 3);

    buf[4] = (unsigned char)dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);
    apdu.max_wait_time = 1;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.tx = buf;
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
*@function tms_aes_import_key
*@brief 向指定文件中导入AES 密钥
*          再次对同一文件执行，将会覆盖原有密钥
*@para[in] keyval
*                AES密钥值
*@para[in] key_len
*                AES密钥长度
*@para[in] keyid
*                AES的文件 ID
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int tms_aes_import_key(unsigned char *keyval, unsigned int key_len, unsigned short keyid)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (keyval == NULL)
    {
        printf("[%s] %d :parameter keyval is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if ((key_len != SYM_BLOCK_LEN) && (key_len != (SYM_BLOCK_LEN * 2)))
    {
        printf("[%s] %d :parameter key_len(%d) is invalid.\n", __func__, __LINE__, key_len);
        rv = FAILED;
        goto end;
    }

    //set apdu header
    buf[0] = 0x80;
    buf[1] = 0xA4;
    buf[2] = 0x00;
    buf[3] = 0x00;

    //set apdu body
    apduBuf[dataLen++] = AES_FILE_TAG;
    apduBuf[dataLen++] = (unsigned char)(keyid >> 8);
    apduBuf[dataLen++] = (unsigned char)(keyid & 0x00FF);
    memcpy(apduBuf + dataLen, keyval, key_len);
    dataLen += key_len;

    buf[4] = (unsigned char)dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);
    apdu.max_wait_time = 1;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.tx = buf;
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
*@function tms_aes_init_ext
*@brief 使用外部AES 密钥初始化 AES 算法，
*          当初始向量为 NULL 时，使用 ECB 模式，
*          当初始向量不为 NULL 时，使用 CBC 模式
*@para[in] keyval
*                AES 密钥值
*@para[in] key_len
*                AES 密钥长度
*@para[in] iv_val
*                初始向量
*@para[in] iv_len
*                初始向量长度
*@para[in] enc 
*                加密：0；解密：1
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int tms_aes_init_ext(unsigned char *key_val, unsigned int key_len,
                     unsigned char *iv_val, unsigned int iv_len, unsigned int enc)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (key_val == NULL)
    {
        printf("[%s] %d :parameter keyval is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if ((key_len != SYM_BLOCK_LEN) && (key_len != (SYM_BLOCK_LEN * 2)))
    {
        printf("[%s] %d :parameter key_len(%d) is invalid.\n", __func__, __LINE__, key_len);
        rv = FAILED;
        goto end;
    }

    if (iv_val != NULL)
    { //CBC mode
        if (iv_len != SYM_BLOCK_LEN)
        {
            printf("[%s] %d :cbc mode parameter iv_len(%d) is invalid.\n", __func__, __LINE__, iv_len);
            rv = FAILED;
            goto end;
        }
    }

    if (enc != 0x00 && enc != 0x01)
    {
        printf("[%s] %d :parameter enc(%d) is invalid.\n", __func__, __LINE__, enc);
        rv = FAILED;
        goto end;
    }

    if (iv_val == NULL)
    {
        //ECB模式

        //set apdu header
        buf[0] = 0x80;
        buf[1] = 0x64;
        buf[2] = PKG_FIRST;
        buf[3] = EXT_KEY;

        //set apdu body
        dataLen = 0;
        apduBuf[dataLen++] = enc;
        apduBuf[dataLen++] = 0x00;
        apduBuf[dataLen++] = key_len;
        memcpy(apduBuf + dataLen, key_val, key_len);
        dataLen += key_len;
        flag_aes = MODE_ECB;
    }
    else
    {
        //CBC模式

        //set apdu header
        buf[0] = 0x80;
        buf[1] = 0x66;
        buf[2] = PKG_FIRST;
        buf[3] = EXT_KEY;

        //set apdu body
        dataLen = 0;
        apduBuf[dataLen++] = enc;
        apduBuf[dataLen++] = 0x00;
        apduBuf[dataLen++] = key_len;
        memcpy(apduBuf + dataLen, key_val, key_len);
        dataLen += key_len;
        memcpy(apduBuf + dataLen, iv_val, iv_len);
        dataLen += iv_len;
        flag_aes = MODE_CBC;
    }

    buf[4] = (unsigned char)dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.tx = buf;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    init_mode_aes = EXT_KEY;

end:

    return rv;
}
/*
*@function tms_aes_init
*@brief 使用指定文件中的AES 密钥初始化 AES 算法，
*           当初始向量为 NULL 时， 使用 ECB 模式，
*           当初始向量不为 NULL 时，使用 CBC 模式
*@para[in] keyid
*                AES 的文件 ID
*@para[in] iv_val
*                初始向量
*@para[in] iv_len
*                初始向量长度
*@para[in] enc 
*                加密：0；解密：1
*@para[out] 无
*@return SUCCEED:成功，FAILED:失败
*/
int tms_aes_init(unsigned short keyid, unsigned char *iv_val, unsigned int iv_len, unsigned int enc)
{
    int rv = SUCCEED;
    TRANSMIT_DATA apdu;
    unsigned char buf[APDU_BUFFER_MAX_SIZE] = {0};
    int dataLen = 0;

    printf("<%s>\n", __func__);

    if (isInitialize())
    {
        rv = FAILED;
        goto end;
    }

    if (iv_val != NULL)
    { //CBC mode
        if (iv_len != SYM_BLOCK_LEN)
        {
            printf("[%s] %d :cbc mode parameter iv_len(%d) is invalid.\n", __func__, __LINE__, iv_len);
            rv = FAILED;
            goto end;
        }
    }

    if (enc != 0x00 && enc != 0x01)
    {
        printf("[%s] %d :parameter enc(%d) is invalid.\n", __func__, __LINE__, enc);
        rv = FAILED;
        goto end;
    }

    if (iv_val == NULL)
    {
        //ECB模式

        //set apdu header
        buf[0] = 0x80;
        buf[1] = 0x64;
        buf[2] = PKG_FIRST;
        buf[3] = FILE_KEY;

        //set apdu body
        dataLen = 0;
        apduBuf[dataLen++] = enc;
        apduBuf[dataLen++] = (unsigned char)(keyid >> 8);
        apduBuf[dataLen++] = (unsigned char)(keyid & 0x00FF);
        flag_aes = MODE_ECB;
    }
    else
    {
        //CBC模式

        //set apdu header
        buf[0] = 0x80;
        buf[1] = 0x66;
        buf[2] = PKG_FIRST;
        buf[3] = FILE_KEY;

        //set apdu body
        dataLen = 0;
        apduBuf[dataLen++] = enc;
        apduBuf[dataLen++] = (unsigned char)(keyid >> 8);
        apduBuf[dataLen++] = (unsigned char)(keyid & 0x00FF);
        memcpy(apduBuf + dataLen, iv_val, iv_len);
        dataLen += iv_len;
        flag_aes = MODE_CBC;
    }

    buf[4] = (unsigned char)dataLen;
    memcpy(buf + APDU_HEADER_SIZE, apduBuf, dataLen);

    apdu.max_wait_time = 1;
    apdu.tx_len = APDU_HEADER_SIZE + dataLen;
    apdu.tx = buf;
    apdu.rx = RecvBuf;
    apdu.rx_len = sizeof(RecvBuf);
    rv = transmit_apdu(&apdu);
    if (rv != SUCCEED)
    {
        printf("[%s] %d :transmit_apdu failed %04X.\n", __func__, __LINE__, rv);
        rv = FAILED;
        goto end;
    }

    init_mode_aes = FILE_KEY;

end:

    return rv;
}
/*
*@function tms_aes_update
*@brief 使用 tms_aes_init 或 tms_aes_init_ext 设置的环境进行AES 运算，
*           输入数 据长度需要为 16 字节的整数倍
*@para[in] indata
*                输入数据
*@para[in] indata_len
*                输入数据长度
*@para[out] outdata
*                输出数据
*@para[out] outdata_len
*                输出数据长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_aes_update(unsigned char *indata, unsigned int indata_len,
                   unsigned char *outdata, unsigned int *outdata_len)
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

    if (indata == NULL)
    {
        printf("[%s] %d :parameter indata is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if ((indata_len <= 0x00) || (indata_len % SYM_BLOCK_LEN != 0))
    {
        printf("[%s] %d :parameter indata_len(%d) is invalid.\n", __func__, __LINE__, indata_len);
        rv = FAILED;
        goto end;
    }

    if (outdata_len == NULL)
    {
        printf("[%s] %d :parameter outdata_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (outdata == NULL)
    { //返回实际响应长度
        *outdata_len = indata_len;
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*outdata_len < indata_len)
        {
            printf("[%s] %d :outdata_len(%d) is less than %d bytes. \n", __func__, __LINE__, *outdata_len, indata_len);
            rv = FAILED;
            goto end;
        }
    }

    *outdata_len = 0;

    if (flag_aes == MODE_ECB)
    {
        //set apdu header
        buf[0] = 0x80;
        buf[1] = 0x64;
        buf[2] = PKG_MID;
        buf[3] = init_mode_aes;
    }
    else
    {
        //set apdu header
        buf[0] = 0x80;
        buf[1] = 0x66;
        buf[2] = PKG_MID;
        buf[3] = init_mode_aes;
    }

    if (indata_len <= SYM_BODY_MAX_SIZE)
    {
        buf[4] = (unsigned char)indata_len;
        memcpy(buf + APDU_HEADER_SIZE, indata, indata_len);

        apdu.max_wait_time = 1;
        apdu.tx = buf;
        apdu.tx_len = APDU_HEADER_SIZE + indata_len;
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
            if (outdata)
            {
                memcpy(outdata, apdu.rx, apdu.rx_len);
            }
            if (outdata_len)
            {
                *outdata_len = apdu.rx_len;
            }
        }
    }
    else
    {
        while (off < indata_len)
        {

            if ((indata_len - off) >= SYM_BODY_MAX_SIZE)
            {
                len = SYM_BODY_MAX_SIZE;
            }
            else
            {
                len = (indata_len - off);
            }

            buf[4] = (unsigned char)len;
            memcpy(buf + APDU_HEADER_SIZE, indata + off, len);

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

            if (apdu.rx_len)
            {
                if (outdata)
                {
                    memcpy(outdata + off, apdu.rx, apdu.rx_len);
                }
                if (outdata_len)
                {
                    *outdata_len += apdu.rx_len;
                }
            }
            off += len;
        }
    }

end:

    return rv;
}
/*
*@function tms_aes_final
*@brief 使用 tms_aes_init 或 tms_aes_init_ext 设置的环境进行AES 运算，
*           输入数 据长度需要为 16 字节的整数倍
*@para[in] indata
*                输入数据
*@para[in] indata_len
*                输入数据长度
*@para[out] outdata
*                输出数据
*@para[out] outdata_len
*                输出数据长度
*@return SUCCEED:成功，FAILED:失败
*/
int tms_aes_final(unsigned char *indata, unsigned int indata_len,
                  unsigned char *outdata, unsigned int *outdata_len)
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

    if (indata == NULL)
    {
        printf("[%s] %d :parameter indata is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if ((indata_len <= 0x00) || (indata_len % SYM_BLOCK_LEN != 0))
    {
        printf("[%s] %d :parameter indata_len(%d) is invalid.\n", __func__, __LINE__, indata_len);
        rv = FAILED;
        goto end;
    }

    if (outdata_len == NULL)
    {
        printf("[%s] %d :parameter outdata_len is null.\n", __func__, __LINE__);
        rv = FAILED;
        goto end;
    }

    if (outdata == NULL)
    { //返回实际响应长度
        *outdata_len = indata_len;
        goto end;
    }
    else
    { //判断输出Buffer是否足够大
        if (*outdata_len < indata_len)
        {
            printf("[%s] %d :outdata_len(%d) is less than %d bytes. \n", __func__, __LINE__, *outdata_len, indata_len);
            rv = FAILED;
            goto end;
        }
    }

    *outdata_len = 0;

    if (flag_aes == MODE_ECB)
    {
        //set apdu header
        buf[0] = 0x80;
        buf[1] = 0x64;
        buf[2] = PKG_MID;
        buf[3] = init_mode_aes;
    }
    else
    {
        //set apdu header
        buf[0] = 0x80;
        buf[1] = 0x66;
        buf[2] = PKG_MID;
        buf[3] = init_mode_aes;
    }

    if (indata_len <= SYM_BODY_MAX_SIZE)
    {
        buf[2] = PKG_LAST;
        buf[4] = (unsigned char)indata_len;
        memcpy(buf + APDU_HEADER_SIZE, indata, indata_len);

        apdu.max_wait_time = 1;
        apdu.tx = buf;
        apdu.tx_len = APDU_HEADER_SIZE + indata_len;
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
            if (outdata)
            {
                memcpy(outdata, apdu.rx, apdu.rx_len);
            }
            if (outdata_len)
            {
                *outdata_len = apdu.rx_len;
            }
        }
    }
    else
    {

        while (off < indata_len)
        {

            if ((indata_len - off) >= SYM_BODY_MAX_SIZE)
            {
                len = SYM_BODY_MAX_SIZE;
            }
            else
            {
                buf[2] = PKG_LAST;
                len = (indata_len - off);
            }

            buf[4] = (unsigned char)len;
            memcpy(buf + APDU_HEADER_SIZE, indata + off, len);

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

            if (apdu.rx_len)
            {
                if (outdata)
                {
                    memcpy(outdata + off, apdu.rx, apdu.rx_len);
                }
                if (outdata_len)
                {
                    *outdata_len += apdu.rx_len;
                }
            }
            off += len;
        }
    }

end:

    return rv;
}
