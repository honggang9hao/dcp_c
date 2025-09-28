
#pragma once
#include "../basic/basic_function.h"
#include <string>
#include <iostream>
#include "ISysConfig.h"
using namespace std;

#define pamfile "sys_para.bin"

#define SOFT_VER "1.0.0"
#define LOG_DIR "/mnt/mmcblk0p1/log/"
#define DATA_DIR "/mnt/mmcblk0p1/data"
#define DATA_DIR1 "/mnt/mmcblk0p1/data/QXdata/"
#define DATA_DIR2 "/mnt/mmcblk0p1/data/DCPdata/"
#define DATA_RECORD_DIR "/mnt/mmcblk0p1/data/record"
#define DATA_RECEIVER_DIR "/mnt/mmcblk0p1/data/receiver"
#define SAVE_APPEND_MODE 1
#define SAVE_OFFSET_MODE 0

enum
{
  DEV_ADDR_RECEIVE_CH1 = 1, //接收机 ch=1
  DEV_ADDR_RECEIVE_CH2,     //接收机 ch=2
  DEV_ADDR_RECEIVE_CH3,     //接收机 ch=3
  DEV_ADDR_RECEIVE_CH4,     //接收机 ch=4
  DEV_ADDR_RECEIVE_CH5,     //接收机 ch=5
  DEV_ADDR_RECEIVE_CH6,     //接收机 ch=6
  DEV_ADDR_RECEIVE_CH7,     //接收机 ch=7
  DEV_ADDR_RECEIVE_CH8,     //接收机 ch=8

  DEV_ADDR_SPECTRUM_ANALYZER = 0x10, //频谱仪
  DEV_ADDR_TRAMSMITER = 0x20,        //发射机
  DEV_ADDR_MID_CONTROLLER = 0x30,    //中控板
  DEV_ADDR_RADIOSONDE = 0x40,        //探空仪
  DEV_ADDR_BASIC_MEASURE_BOX = 0x50, //基测箱

};

#define MAX_RPC_MSG_LEN 512

enum _msg_type
{
  RPC_MSG_TYPE_UART_DATA = 0, //串口数据
  RPC_MSG_TYPE_TCP_DATA,      //TCP 数据
  RPC_MSG_TYPE_UDP_DATA,      //UDP 数据

  UARTNO_0 = 0,
  UARTNO_1 = 1,
  UARTNO_2 = 2,
  UARTNO_3 = 3,
  UARTNO_4 = 4,
  UARTNO_5 = 5,
};

enum _dev_type
{
  DEV_UNKNOWN = 0,      //未知
  DEV_RECIEVER,         //RS232 接收机
  DEV_SPECTRUMANALYZER, //RS232 连接频谱仪
  DEV_BMB,              //基测箱
  DEV_COMMANDER,        //接上位机的一个调试串口
  DEV_QXHUADCP_1,       //华大DCP设备
  DEV_QXHUAYUN_1,       //气象站设备 华大

};

enum _net_type
{
  NETTYPE_RJ45 = 0,  //有线
  NETTYPE_FIBER = 1, //光口
  NETTYPE_4G,        //4G
};

#pragma pack(push, 1)

#define MAX_TCP_LINK_NUM 2    //最大可连接2路
#define MAX_WORK_FREQ_POINT 8 //接收机 最大工作频点8个
typedef struct _defpam
{
  struct
  {
    char sn[48];
    int id;
    char qz[8];
    char devtype[8]; //设备标识
    int DCPCODE;     //DCP唯一码
  } baseinfo;
  struct
  {
    int mode; //0：手动分配，1：dhcp自动
    char ip[32];
    char route[32];
    char localSub[32];     //子网掩码
    char localGateway[32]; //网关
  } eth0_info;
  // struct{
  //  U8 g4_valid;//4G模块是否启用
  //  };
  struct
  {
    char svip[64];
    int port;
    U8 valid; //是否打开有效
  } m_tcp_link[MAX_TCP_LINK_NUM];

  struct
  {
    long int lon; //经度
    long int lat; //纬度
    long int alt; //海拔高度
  } m_gps_info;

  struct
  {
    struct
    {
      long int freq;
    } m_freq_point[MAX_WORK_FREQ_POINT]; //这是接收机的多个频点的工作参数

    struct
    {
      int fixed;
      int fixed_len;
    } m_fixedlength_info[MAX_WORK_FREQ_POINT];

    struct
    {
      int afc;
    } m_switch_info[MAX_WORK_FREQ_POINT];

    int numchannel;  //通道数量
  } m_receiver_info; //接收机的参数

  struct
  {

    int scan;
    struct
    {
      int mode;
      int bandwidth;
    } scan_mode;
  } m_freq_scaner_info; //扫描仪的参数

  //     struct{
  //  int numchannel;
  //  int bandwidth;
  // }m_reciever_info;

  struct
  {
    char querryapi[128];
    char updateapi[128];
    // U8 valid;//是否启用升级
  } m_update_sv; //升级服务器的地址，可通过http、或者tcp去升级

  struct
  {
    int pcdateonoff;
    int scanafchexmode;
  } m_datasend_mode;

} s_defpam_t;

typedef struct _tmpdata
{

  struct
  {
    int free_space_M;
    int total_space_M;

    char imei[32];
    char ccid[32];
    int g4_rssi; //4G 信号强度
    bool get_imei_ok;

    float lon;       //实际经纬度
    float lat;       //实际经纬度
    bool gps_pos_ok; //是否经纬度定位成功

    int nettype; //0-RJ45 1-光口 2-4G

    bool eth_getip_ok; //eth0 是否获取到了iP
    char appname[32];  //不带路径的

    float inner_temp; //板温

    int command_from_web_index;

  } misc_t;

  struct
  {
    int inner_temp;  //内部温度
    int inner_power; //内部电压
    int outer_power; //外部电压

    //接收的最近一帧数据
    char hex_data[512]; //最近一帧的接收机接收到的数据

  } m_receive_state_t;

  struct
  {
    //如果涉及到指令翻译并下发到其他模块的情况，通过此结构体来交换指令
    struct
    {
      int uart_no; //如果是网口，uart_no=10
      U8 cmd[128];
      int cmd_len;
      U8 target_type; //发送设备类型
      U8 pam;         //额外的一个参数
      U8 sendCounter; //发送次数--如果没有收到返回，得多发送几次
      bool fill;      //是否有指令填充了
    } sender;
    struct
    {
      int uart_no; //如果是网口，uart_no=10
      U8 data[512];
      int data_len;
      bool fill;                   //是否有指令填充了
      U8 data_if_no_response[512]; //如果没有外设，则在超时之后，也得给服务器一个一个反馈
      U8 data_len_if_no_response;
    } acker; //反馈者是谁
  } m_ex_cmd_t;

} s_tmpdata_t;

#pragma pack(pop)
void sysinit(void);
void paminit(void);
void creatpam(void);
void savepam(void);
void readpam(void);
void mymkdir(char *path);
void ReadSystemConfigPara(void);
int get_adc_voltage(int *voltage);
int get_I2C_Temperature(int *Temperature);
extern s_defpam_t m_defpam_t;
extern s_tmpdata_t m_tmpdata_t;
