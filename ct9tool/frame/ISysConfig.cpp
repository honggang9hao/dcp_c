#include "ISysConfig.h"

char ISysConfig::CONFIG[40] = {"/system/etc/config.ini"};     ///mnt/mmcblk0p1/config.ini"
char ISysConfig::QXCONFIG[40] = {"/system/etc/QXconfig.ini"}; ///mnt/mmcblk0p1/QXconfig.ini
char ISysConfig::ETH0_STATIC_NETWORK[60] = {"/etc/systemd/network/10-static-eth0.network"};
char ISysConfig::ETH1_STATIC_NETWORK[60] = {"/etc/systemd/network/11-staitc-eth1.network"};
//
int ISysConfig::Sys_CONFIG_Set(char *config)
{
    snprintf(CONFIG, 40, "%sconfig.ini", config);
}

/**************************************************************** 
 * 函数名：      Sys_IDSet 设置设备ID 
 * 入口参数：    ID 设备ID
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_IDSet(int ID)
{
    char temp[10];
    sprintf(temp, "%u", ID);
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"DEV_ID", (char *)temp);
}
/**************************************************************** 
 * 函数名：      Sys_QZSet 设置设备站点编号 
 * 入口参数：    FREQ 工作频点
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_QZSet(char *QZ)
{
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"QZ", (char *)QZ);
}

/**************************************************************** 
 * 函数名：      Sys_DevTypeSet 设置设备标识
 * 入口参数：    DevType 设备标识
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_DevTypeSet(char *DevType)
{
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"DEVTYPE", (char *)DevType);
}
/**************************************************************** 
 * 函数名：      Sys_SNSet 设置设备序列号
 * 入口参数：    SN 序列号
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_SNSet(char *SN)
{
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"SN", (char *)SN);
}
/**************************************************************** 
 * 函数名：      Sys_ServerIPSet 设置服务器 ip
 * 入口参数：    ip 服务器 ip
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_ServerIPSet(char *ip)
{
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"SERVERIP", (char *)ip);
}
/**************************************************************** 
 * 函数名：      Sys_ServerPortSet 设置服务器端口
 * 入口参数：    port 服务器端口
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_ServerPortSet(int port)
{
    char temp[10];
    sprintf(temp, "%u", port);
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"SERVERPORT", (char *)temp);
}
/**************************************************************** 
 * 函数名：      Sys_BDServerSet 设置北斗中心号
 * 入口参数：    Num 中心号
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_BDServerSet(int Num)
{
    char temp[10];
    sprintf(temp, "%u", Num);
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"BDSERVER", (char *)temp);
}
//设置信道号
int ISysConfig::Sys_FREQNOSet(int Num)
{
    char temp[10];
    sprintf(temp, "%u", Num);
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"FREQNO", (char *)temp);
}
//设置业务数据时隙号
int ISysConfig::Sys_TIMEZONENOSet(int Num)
{
    char temp[10];
    sprintf(temp, "%u", Num);
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"TIMEZONENO", (char *)temp);
}
//设置状态时隙号
int ISysConfig::STATETIMEZONENO(int Num)
{
    char temp[10];
    sprintf(temp, "%u", Num);
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"STATETIMEZONENO", (char *)temp);
}
/**************************************************************** 
 * 函数名：      Sys_BDServerSet DCP唯一码设置
 * 入口参数：    Num  DCP唯一码
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_DCPADDRNOSet(int Num)
{
    char temp[10];
    sprintf(temp, "%u", Num);
    return m_CInt.WriteCfgFile((char *)CONFIG, (char *)"DCPADDRNO", (char *)temp);
}
/****************************************************************读取*****************************************************/

/**************************************************************** 
 * 函数名：      Sys_DIGet 读取设备ID号
 * 入口参数：    di ID号
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_IDGet(int *di)
{
    int length;
    char temp[10];
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"DEV_ID", (char *)temp, &length);
    *di = atoi(temp);
    //printf("path:%s,rc:%d id:%d",CONFIG,rc,atoi(temp));
    return rc;
}
/**************************************************************** 
 * 函数名：      Sys_DevTypeGet 读取社保标识
 * 入口参数：    DevType 标识
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_DevTypeGet(char *DevType)
{
    int length;
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"DEVTYPE", (char *)DevType, &length);
    printf("DevType:%s\n", DevType);
    return rc;
}

/**************************************************************** 
 * 函数名：      Sys_QZGet 读取设备站点编号
 * 入口参数：    QZ 站点编号
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_QZGet(char *QZ)
{
    int length;
    char temp[10];
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"QZ", (char *)QZ, &length);

    //printf("path:%s,rc:%d id:%d",CONFIG,rc,atoi(temp));
    return rc;
}
/**************************************************************** 
 * 函数名：      Sys_SNGet 读取设备序列号
 * 入口参数：    QZ 站点编号
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_SNGet(char *SN)
{
    int length;
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"SN", (char *)SN, &length);
    printf("SN:%s +%s\n", CONFIG, SN);
    return rc;
}

/**************************************************************** 
 * 函数名：      Sys_ServerIPGet 获取服务器 ip
 * 入口参数：    ip 服务器 ip
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_ServerIPGet(char *ip)
{
    int length;
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"SERVERIP", (char *)ip, &length);
    return rc;
}

/**************************************************************** 
 * 函数名：      Sys_ServerPortGet 获取服务器端口
 * 入口参数：    port 端口
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_ServerPortGet(int *port)
{
    int length;
    char temp[10];
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"SERVERPORT", (char *)temp, &length);
    *port = atoi(temp);
    return rc;
}
/**************************************************************** 
 * 函数名：      Sys_BDServerGet 获取北斗中心号
 * 入口参数：    Num 中心号
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_BDServerGet(int *Num)
{
    int length;
    char temp[10];
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"BDSERVER", (char *)temp, &length);
    *Num = atoi(temp);
    return rc;
}
/**************************************************************** 
 * 函数名：      Sys_QZGet 读取设备站点编号
 * 入口参数：    QZ 站点编号
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_ZDNameGet(int pos, char *ZDName)
{
    int length;
    char temp[10];
    sprintf(temp, "ZD%d", pos);
    int rc = m_CInt.ReadCfgFile((char *)QXCONFIG, temp, (char *)ZDName, &length);
    return rc;
}
/**************************************************************** 
 * 函数名：      Sys_FREQNOGet 获取信道号
 * 入口参数：    Num 信道号
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_FREQNOGet(int *Num)
{
    int length;
    char temp[10];
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"FREQNO", (char *)temp, &length);
    *Num = atoi(temp);
    return rc;
}
//获取业务时隙号
int ISysConfig::Sys_TIMEZONENOGet(int *Num)
{
    int length;
    char temp[10];
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"TIMEZONENO", (char *)temp, &length);
    *Num = atoi(temp);
    return rc;
}
//获取状态时隙号
int ISysConfig::Sys_STATETIMEZONENOGet(int *Num)
{
    int length;
    char temp[10];
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"STATETIMEZONENO", (char *)temp, &length);
    *Num = atoi(temp);
    return rc;
}
/**************************************************************** 
 * 函数名：      Sys_FREQNOGet 获取DCP唯一码
 * 入口参数：    Num 唯一码
 * 返回值：      成功返回  0 
 *             否则返回   其他 
 *****************************************************************/
int ISysConfig::Sys_DCPADDRNOGet(int *Num)
{
    int length;
    char temp[10];
    int rc = m_CInt.ReadCfgFile((char *)CONFIG, (char *)"DCPADDRNO", (char *)temp, &length);
    *Num = atoi(temp);
    return rc;
}