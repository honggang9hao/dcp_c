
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

#define MT1310_VCC_RX_CTR 26 //GPIO 26
typedef struct
{
	uint32_t SendID;  //远端收方ID
	char Freq;		  //1-5 l0-l4
	char ConfirmMode; //入站确认模式 1 不需要确认 2 需要确认
	char DataType;	  //数据编码类型 1 汉字 2 代码 3 混编 4 压缩汉字 5压缩代码
} BD_SEND_FRAME_HEAD;

class device2 : public thread, public basiclibfunc
{
public:
	virtual void _run(); //
	explicit device2(string dev, int baud, int uartNo);
	~device2();

public:
	uartlib m_uart_lib; //
private:
	//----------------串口接收缓存
	char buf[2048];
	int buflen;
	//-------------------发送到消息中心的报文
	char msg[2048];
	int rlen;

	char dictionary_tmp[300]; //数据字典的临时生成区
	int dictionary_len;

	struct tm systime0;

	struct
	{
		short T;
		short P;
		short U;

	} m_recieve_bmb_info_t;

	struct
	{
		string dev;
		int uartno;
		int baud;
	} m_uart_info;

	struct
	{
		string dev;
		string NO;
		string SN;
		string DATE;
	} m_HY3000;

public:
	BD_SEND_FRAME_HEAD m_BDsend;
	int devtype;
	void init(string dev, int baud, int uartno);
	void writecmd(char *data, int len);

	void processmsg(U8 *data, int len);
	void creat_dictionary_ascii(int devtype);

	void querry_bmb_id(U8 *rbuf, int &len);
	void check_dev_type();
	void processmsg_bmb_ack(U8 *data, int len);
	void processmsg_sonde_ack(U8 *data, int len);

	struct
	{
		bool received_flag; //是否有接收到数据
		string data;
	} m_new_data_in_t;

	void check_msg(string &msg)
	{
		if (m_new_data_in_t.received_flag == false)
			return;
		msg = m_new_data_in_t.data;
		m_new_data_in_t.received_flag = false;
	}

	io_ctrl *p_io_ctrl_t;
	void setmodule(io_ctrl *p)
	{
		p_io_ctrl_t = p;
	}
	void BDsendFrame(char *data);
};
