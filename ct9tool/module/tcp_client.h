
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
#include "../basic/tcp_client_lib.h"
#include "../frame/sys_init.h"
#include "../frame/ISysConfig.h"
class tcpclient : public thread, public basiclibfunc
{
public:
	virtual void _run(); //
	explicit tcpclient(uint8_t mode, string localip, string svip, int port);
	~tcpclient();

public:
	string svip;
	string m_localip;
	int port;
	tcpclientlib *p_tcpclientlib; //
	uint32_t m_tminCout;
	LOGONST m_logon;

private:
	char buf[1028];
	int buflen;

	char msg[2048];
	int rlen;

	int uartno;
	int baud;

	struct tm systime;
	uint8_t m_mode;

public:
	void init(string localip, string svip, int port);
	void writecmd(char *data, int len); //

	void processmsg(U8 *data, int len);
	void do_first_linked(); //第一次连接上服务器做的事情
	void do_DevGetMinData();
	void msgdeal(char *buf, int len);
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
	long long getMilliseconds();
};
