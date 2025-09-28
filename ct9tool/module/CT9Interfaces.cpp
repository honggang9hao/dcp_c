#include "CT9Interfaces.h"

unsigned char publicKey[SM2_PUBKEY_SIZE] = {
    0x7a, 0xec, 0x6a, 0x75, 0xa8, 0x1d, 0x03, 0x74,
    0x3b, 0x50, 0x45, 0x65, 0xc3, 0x94, 0x46, 0x7e,
    0xcd, 0x98, 0x1d, 0x97, 0x13, 0x34, 0x68, 0xbe,
    0x9f, 0x36, 0x3c, 0x65, 0x1c, 0x38, 0xef, 0xa8,
    0xbc, 0x79, 0x70, 0xee, 0x50, 0x87, 0x84, 0x0c,
    0x60, 0xc8, 0xe7, 0x88, 0x1d, 0xea, 0x33, 0x3c,
    0x9e, 0x0f, 0x15, 0x9b, 0x70, 0x8b, 0x0e, 0xab,
    0x87, 0x25, 0xc8, 0x79, 0xcf, 0x79, 0x9f, 0x46
    /*
    0x98, 0x91, 0x8f, 0xba, 0x91, 0xcd, 0x13, 0x45,
    0x15, 0x5f, 0xfe, 0x53, 0xfc, 0xc9, 0x98, 0x3f,
    0x5f, 0xbc, 0xa4, 0x19, 0x0a, 0xb9, 0x20, 0x87,
    0x11, 0x79, 0x6d, 0x5e, 0xce, 0xa1, 0x93, 0x53,
    0x68, 0x12, 0x0f, 0xa8, 0x13, 0x4e, 0xa5, 0x1c,
    0xe4, 0x5d, 0xa7, 0xc3, 0x00, 0xc9, 0xd5, 0xfc,
    0xf5, 0xf8, 0xbf, 0xe6, 0x5c, 0xe2, 0x41, 0xb4,
    0x05, 0x30, 0x5c, 0xd0, 0xd9, 0x7c, 0x62, 0xc6*/
};
/*
*@function CreatSM4
*@brief  SM4密钥创建
*@para[out] data
*               SM2加密数据

*@ret
*@return SUCCEED:成功，FAILED:失败
*/
int CT9Interfaces::CreatSM4(int dcpcode, char *data)
{
    unsigned char rand[16];
    unsigned char buf1[128];
    unsigned int len1 = 0;
    if (SUCCEED != tms_initialize("/dev/spidev3.0", 0))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }
    if (SUCCEED != tms_sm2_genkeypair(0x0001))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }
    if (SUCCEED != tms_sm2_import_pubkey(0x0001, publicKey, sizeof(publicKey)))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }

    if (SUCCEED != tms_get_rand(rand, 16))
    {
        printf("tms_get_rand failed\n");
        return FAILED;
    }
    printf("rand:\n");
    for (size_t k = 0; k < 16; k++)
    {
        printf("%02x", rand[k]);
    }
    printf("\n");
    len1 = sizeof(buf1);
    if (SUCCEED != tms_sm2_encrypt(rand, 16, buf1, &len1, 0x0001))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }
    /***************增加sm2 公钥对随机数加密 导出密文**************/
    printf("\nbak_len=%d\n", len1);
    for (size_t k = 0; k < len1; k++)
    {
        printf("%02x", buf1[k]);
    }
    if (SM4CreatFileBIN(dcpcode, buf1, len1) == FAILED)
    {
        printf("%d error.\n", __LINE__);
    }

    memcpy(data, buf1, sizeof(buf1));
    if (SUCCEED != tms_sm4_genkey(0x0002))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }
    if (SUCCEED != tms_sm4_import_key(rand, sizeof(rand), 0x0002))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }
    return SUCCEED;
}
int CT9Interfaces::CT9SPIini(void)
{
    if (SUCCEED != tms_initialize("/dev/spidev3.0", 0))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }
}
/*
*@function SM4init
*@brief  SM4 分散
*@para[out] data
*           时间分撒数据  
*@ret
*@return SUCCEED:成功，FAILED:失败
*/
int CT9Interfaces::SM4init(unsigned char *date)
{
    if (SUCCEED != tms_kdf_hmac_sha256(0x0002, date, 3, date, 3, 0x0000))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }
    return SUCCEED;
}

/*
*@function SM4Encrypt
*@brief  SM4数据加密
*@para[out] data  明文
*          endata 密文  
*@ret
*@return SUCCEED:成功，FAILED:失败
*/
int CT9Interfaces::SM4Encrypt(unsigned char *iv, unsigned char *data, unsigned char *endata)
{
    unsigned int len1, len2 = 112;
    if (SUCCEED != tms_sm4_init(0x0000, iv, 16, 0))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }

    if (SUCCEED != tms_sm4_update(data, 112, endata, &len2))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }
    /*
    if (SUCCEED != tms_sm4_final(data, 128, endata, &len2))
    {
        printf("%d error.\n", __LINE__);
        return FAILED;
    }*/
    return SUCCEED;
}

/*
*@function SM4CreatFileBIN
*@brief  SM4数据加密
*@para[out] data  明文
*          endata 密文  
*@ret
*@return SUCCEED:成功，FAILED:失败
*/
int CT9Interfaces::SM4CreatFileBIN(int dcpcode, unsigned char *data, int len)
{
    char filepath[128];
    printf("\nlen=%d\n", len);
    for (size_t k = 0; k < len; k++)
    {
        printf("%02x", data[k]);
    }
    printf("\n");
    sprintf(filepath, "%s%X.bin", BINFILEPATH, dcpcode);

    // 打开（或创建）文件以写入二进制数据
    FILE *file = fopen(filepath, "wb"); // "wb" 表示以二进制写入模式打开文件
    if (file == NULL)
    {
        perror("Failed to open file");
        return FAILED;
    }

    // 写入数据
    size_t written = fwrite(data, sizeof(char), len, file);
    if (written != len)
    {
        perror("Failed to write to file");
        fclose(file); // 发生错误时关闭文件
        return FAILED;
    }
    return SUCCEED;
}
void CT9Interfaces::test(void)
{
    unsigned char in1[BUFF_MAX_SIZE];
    unsigned int len1;
    unsigned char out1[BUFF_MAX_SIZE];
    unsigned int len2;
    unsigned char in2[BUFF_MAX_SIZE];
    unsigned int len3;
    unsigned char out2[BUFF_MAX_SIZE];
    unsigned int len4;

    unsigned char sm4Key[16] = {
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
    unsigned char iv[16] = {
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};

    if (SUCCEED != tms_initialize("/dev/spidev3.0", 0)) //"/dev/spidev1.0"
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    printf(" \ntms_initialize ok \n");
    if (SUCCEED != tms_sm4_genkey(0x0001))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    printf(" tms_sm4_genkey ok \n");
    if (SUCCEED != tms_sm4_import_key(sm4Key, sizeof(sm4Key), 0x0002))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    printf(" tms_sm4_import_key ok \n");

    memset(in1, 0x11, sizeof(in1));
    memset(in2, 0x22, sizeof(in2));

    //sm4 ecb encrypt
    if (SUCCEED != tms_sm4_init(0x0000, NULL, 0, 0))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    printf(" tms_sm4_init ok \n");
    len1 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(in1, sizeof(in1), out1, &len1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    printf(" tms_sm4_update ok \n");
    len2 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(in2, sizeof(in2), out2, &len2))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    printf(" tms_sm4_final ok \n");
    // sm4 ecb decrypt
    if (SUCCEED != tms_sm4_init(0x0001, NULL, 0, 1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    printf(" encrypt ok \n");
    len3 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(out1, len1, out1, &len3))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    printf(" tms_sm4_update ok \n");
    len4 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(out2, len2, out2, &len4))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    printf(" tms_sm4_final ok \n");
    if (memcmp(out1, in1, sizeof(in1)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    if (memcmp(out2, in2, sizeof(in2)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    // sm4 cbc encrypt
    if (SUCCEED != tms_sm4_init(0x0001, iv, sizeof(iv), 0))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len1 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(in1, sizeof(in1), out1, &len1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len2 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(in2, sizeof(in2), out2, &len2))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    // sm4 cbc decrypt
    if (SUCCEED != tms_sm4_init(0x0001, iv, sizeof(iv), 1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len3 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(out1, len1, out1, &len3))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len4 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(out2, len2, out2, &len4))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    if (memcmp(out1, in1, sizeof(in1)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    if (memcmp(out2, in2, sizeof(in2)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    // sm4 ecb encrypt
    if (SUCCEED != tms_sm4_init(0x0002, NULL, 0, 0))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len1 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(in1, sizeof(in1), out1, &len1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len2 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(in2, sizeof(in2), out2, &len2))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    // sm4 ecb decrypt
    if (SUCCEED != tms_sm4_init(0x0002, NULL, 0, 1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len3 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(out1, len1, out1, &len3))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len4 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(out2, len2, out2, &len4))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    if (memcmp(out1, in1, sizeof(in1)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    if (memcmp(out2, in2, sizeof(in2)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    // sm4 cbc encrypt
    if (SUCCEED != tms_sm4_init(0x0002, iv, sizeof(iv), 0))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len1 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(in1, sizeof(in1), out1, &len1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len2 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(in2, sizeof(in2), out2, &len2))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    // sm4 cbc decrypt
    if (SUCCEED != tms_sm4_init(0x0002, iv, sizeof(iv), 1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len3 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(out1, len1, out1, &len3))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len4 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(out2, len2, out2, &len4))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    if (memcmp(out1, in1, sizeof(in1)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    if (memcmp(out2, in2, sizeof(in2)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    // sm4 ecb encrypt
    if (SUCCEED != tms_sm4_init_ext(sm4Key, sizeof(sm4Key), NULL, 0, 0))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len1 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(in1, sizeof(in1), out1, &len1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len2 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(in2, sizeof(in2), out2, &len2))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    // sm4 ecb decrypt
    if (SUCCEED != tms_sm4_init_ext(sm4Key, sizeof(sm4Key), NULL, 0, 1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len3 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(out1, len1, out1, &len3))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len4 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(out2, len2, out2, &len4))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    if (memcmp(out1, in1, sizeof(in1)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    if (memcmp(out2, in2, sizeof(in2)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    // sm4 cbc encrypt
    if (SUCCEED != tms_sm4_init_ext(sm4Key, sizeof(sm4Key), iv, sizeof(iv), 0))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len1 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(in1, sizeof(in1), out1, &len1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len2 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(in2, sizeof(in2), out2, &len2))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    // sm4 cbc decrypt
    if (SUCCEED != tms_sm4_init_ext(sm4Key, sizeof(sm4Key), iv, sizeof(iv), 1))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len3 = sizeof(out1);
    if (SUCCEED != tms_sm4_update(out1, len1, out1, &len3))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    len4 = sizeof(out2);
    if (SUCCEED != tms_sm4_final(out2, len2, out2, &len4))
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

    if (memcmp(out1, in1, sizeof(in1)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }
    if (memcmp(out2, in2, sizeof(in2)) != 0)
    {
        printf("%d error.\n", __LINE__);
        goto err;
    }

err:
    if (SUCCEED != tms_finalize())
    {
        printf("%d error.\n", __LINE__);
        return;
    }
}
void CT9Interfaces::Setsm2publickey(char *Key)
{
    memcpy(&publicKey, &Key[0], 64);
    printf("\n");
    for (size_t i = 0; i < 64; i++)
    {
        printf("%02X", publicKey[i]);
    }
}