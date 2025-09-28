
#pragma once

#include <string>
#include <stdint.h>
#include <sys/ipc.h>
#include <sys/signal.h>
#include <sys/msg.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>

#include <termios.h> /* POSIX terminal control definitions */
#include <fcntl.h>	 /* File control definitions */
#include <iostream>

#include "../basic/basic_thread.h"
#include "../basic/basic_function.h"
#include "../basic/uart_lib.h"
#include "../frame/sys_init.h"
#include "io_ctrl.h"
#include "../frame/QXinit.h"
#include "../frame/Dcpinit.h"
#include "../module/CT9Interfaces.h"
#include "GpioControl.h"
#define IN_BUF_LEN 256
#define DCP_HD_AWAKEN 12
#pragma pack(1)
typedef struct
{
	uint8_t head[2];
	uint8_t serial;
	uint8_t msgtype;
	uint8_t FC;
	uint16_t Len;
	uint8_t Data[IN_BUF_LEN];

} DCP_RAME_DATA; //DCP帧
#pragma pack()

#pragma pack(1)
typedef struct
{
	uint8_t State;
	uint32_t Freq;
	uint8_t Power;
	uint8_t Mode;
	uint8_t Type[10];
	uint8_t Ver[20];
	uint8_t Back[20];
} DCP_STATE_INFO; //DCP帧
#pragma pack()

class device : public thread, public basiclibfunc
{
public:
	virtual void _run(); //
	explicit device(int type, string dev, int baud, int uartno);
	~device();

public:
	uartlib m_uart_lib;	  //
	int8_t m_Dcp_SD_Flag; //DCP 5分钟数据bufr采集解析完成标记
	IQXZDInterfaces m_qxinte;
	DCP_RAME_DATA m_structSFrame;
	DCP_RAME_DATA m_structRFrame; //接收缓冲
	DCP_STATE_INFO m_dcpinfo;

private:
	string m_dev;
	//----------------串口接收缓存
	char buf[4096];
	int buflen;
	uint8_t m_serial; //序号
	struct tm systime0;
	CT9Interfaces m_CT9;
	struct
	{
		string dev;
		int uartno;
		int baud;
	} m_uart_info;

public:
	struct tm systime;
	int devtype;
	void init(string dev, int baud, int uartno);
	void writecmd(char *data, int len);
	void UserEntironmentInit();
	void msgdeal(char *buf, int len);
	struct
	{
		bool received_flag; //是否有接收到数据
		string data;
		char BUFR[512];
		uint16_t length;
	} m_new_data_in_t;
	struct
	{
		bool received_flag;
		char BUFR[512];
		uint16_t length;
	} m_dcp_data_in_t;

	void check_msg(string &msg)
	{
		if (m_new_data_in_t.received_flag == false)
			return;
		msg = m_new_data_in_t.data;
		m_new_data_in_t.received_flag = false;
	}
	void check_dcpmsg(char *buf, uint16_t *length)
	{
		if (m_dcp_data_in_t.received_flag == false)
			return;
		memcpy(buf, &m_dcp_data_in_t.BUFR, m_dcp_data_in_t.length);
		*length = m_dcp_data_in_t.length;
		m_dcp_data_in_t.received_flag = false;
	}

	io_ctrl *p_io_ctrl_t;
	void setmodule(io_ctrl *p)
	{
		p_io_ctrl_t = p;
	}

	DCP_HEART_DATA m_DcpHeart;
	bool UART_SendFrame(uint8_t msgtype, uint8_t ucFC, uint16_t Len, uint8_t *aData);
	bool UART_CheckFrame(uint8_t *pData, uint16_t len);
	void Agreement(DCP_RAME_DATA *frame);
	void Agreement_hf(char *redata);
	void DCPSend(uint32_t time, uint32_t addr, uint8_t *data);
	void DCPSetup(uint32_t freq, uint8_t power, uint8_t mode, uint8_t time);
	void DCPGetInfo(void);
	void DCP_Awaken(void);
	void DCPHeartSend(void);
	void DCPdataInsetfile(char *data, uint16_t length);

	void DCP_CH_Set(char mode, uint16_t *ch);
	void DCP_ST_Set(char mode, char *STime);
	void DCP_POWER_Set(char mode, char PowerID);
};
