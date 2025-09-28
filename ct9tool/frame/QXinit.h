#ifndef __IQXZDINIT_H__
#define __IQXZDINIT_H__
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ISysConfig.h"
#include "Dcpinit.h"
typedef enum //
{
    AAA,    //
    AAAa,   //
    AAAa24, //
    AAAb,   //
    AAAc,   //
    AAAc24, //
    AAAd,   //
    AAAi,   //
    AAAk24, //

    ADA,  //
    ADAc, //
    ADAd, //
    ADAi, //
    ADB,  //
    ADC,  //

    AEA,    //
    AEB,    //
    AEBi,   //
    AEC,    //
    AED,    //
    AEEb,   //
    AEF,    //
    AEGa,   //
    AEH,    //
    AEI,    //
    AFA,    //
    AFAa,   //
    AFAe,   //
    AFAe12, //
    AFAe6,  //
    AFAf,   //
    AFB,    //
    AFBi,   //
    AFC,    //
    AFD,    //
    AFDa,   //
    AFDb,   //
    AGA,    //
    AGAa,   //
    AGAb,   //
    AGAc,   //
    AGAd,   //
    AGAk24, //
    AGAk3,  //
    AGB,    //

    AHA,   //
    AHB,   //
    AHB12, //
    AHB24, //
    AHB3,  //
    AHB6,  //
    AHL,   //
    AZG,   //
    AZJ,   //
    AZT,   //
    AZV,   //
    AZW,   //
} ENUM_QX;

#define QXZDCOUT 57

typedef struct
{
    char Version[10];      //版本号
    char QZ[10];           //区站
    char LAT[10];          //维度
    char LONG[10];         //经度
    char Altitude[10];     //海拔高度
    char Service_type[10]; //ST服务类型
    char Equidenf[10];     //设备标识
    char EquID[10];        //设备ID
    char Date[15];         //时间
    char Frameidenf[10];   //帧标识
    char QXCout;           //观测要素数量
    char StatCout;         //状态要素
} QXFRAME_HEAD;
typedef struct
{
    char QXname[7];
} QXSTRUCT;
/*
static QXSTRUCT QXData{

    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
    {"FFFF"},
};*/
class IQXZDInterfaces
{

private:
    //CIni m_CInt;

    void Init(void);
    char m_DelQXpos[20];   //气象字典没有的元素
    char m_QXZDStatus[60]; //气象字典状态
public:
    QXSTRUCT S_QXData[QXZDCOUT];
    char m_MinRainCout; //整分数据雨量计数 注意5分钟对齐
    IDcpInterfaces m_IDcpInterfaces;
    DCP_BUFR_4_Frame m_bufr4;
    char m_BUFR[1024];
    IQXZDInterfaces();
    ~IQXZDInterfaces();
    QXFRAME_HEAD m_Frame_head;
    char m_QXzdStatus[60]; //气象字典状态码
    int QXZDTransform(char *data, int len, char *ZD, int *ZDlen);
    void Getqxdata(char *data, int k, char *buf);
    int ReadFileQXData(char *startdate, char *enddate, char *data, int *len);
    void DcpBufRHeadInit(void);
    void DcpBufRInit(void);
};
#endif // _IQXZDINIT_H_