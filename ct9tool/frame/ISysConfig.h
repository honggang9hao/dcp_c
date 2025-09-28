
#ifndef __ISYSCONFIG_H__
#define __ISYSCONFIG_H__
#include "CIni.h"

#include <unistd.h>

struct LOGONST
{
    char DevNo[6];
    char RegionNO[12];
    char SN[37];
    char date[20];
};

class ISysConfig
{
private:
    CIni m_CInt;

public:
    static char CONFIG[40];
    static char QXCONFIG[40];
    static char ETH0_STATIC_NETWORK[60];
    static char ETH1_STATIC_NETWORK[60];
    static int Sys_CONFIG_Set(char *config);

    /************************设置**********************/
    //设置设备ID号
    int Sys_IDSet(int ID);
    //设置设备站点编号
    int Sys_QZSet(char *QZ);
    //设置设备标识
    int Sys_DevTypeSet(char *DevType);
    //设置设备序列号
    int Sys_SNSet(char *SN);
    //设置服务器 ip
    int Sys_ServerIPSet(char *ip);
    //设置服务器端口
    int Sys_ServerPortSet(int port);
    //设置北斗中心号
    int Sys_BDServerSet(int Num);
    //设置信道号
    int Sys_FREQNOSet(int Num);
    //设置业务数据时隙号
    int Sys_TIMEZONENOSet(int Num);
    //设置状态时隙号
    int STATETIMEZONENO(int Num);
    //DCP唯一码设置
    int Sys_DCPADDRNOSet(int Num);

    /************************读取**********************/
    //读取设备ID号
    int Sys_IDGet(int *di);
    //读取设备标识
    int Sys_DevTypeGet(char *DevType);
    //读取设备站点编号
    int Sys_QZGet(char *QZ);
    //读取设备序列号
    int Sys_SNGet(char *SN);
    //获取服务器 ip
    int Sys_ServerIPGet(char *ip);
    //获取服务器端口
    int Sys_ServerPortGet(int *port);
    //获取北斗中心号
    int Sys_BDServerGet(int *Num);
    //读取气象字典数据
    int Sys_ZDNameGet(int pos, char *ZDName);
    //获取信道号
    int Sys_FREQNOGet(int *Num);
    //获取业务时隙号
    int Sys_TIMEZONENOGet(int *Num);
    //获取状态时隙号
    int Sys_STATETIMEZONENOGet(int *Num);
    //获取DCP唯一码设置
    int Sys_DCPADDRNOGet(int *Num);
};
#endif // _ISYSCONFIG_H_