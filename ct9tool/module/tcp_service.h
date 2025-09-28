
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
#include "../basic/tcp_service_lib.h"
#include "../frame/sys_init.h"

class tcp_service : public thread, public basiclibfunc
{
public:
	virtual void _run(); //
	explicit tcp_service(char *local, int port);
	~tcp_service();

public:
	string svip;
	int port;
	char m_localip[128];
	tcpservicelib *p_tcpservicelib; //

private:
	char buf[2048];
	int buflen;

	char msg[2048];
	int rlen;

	int uartno;
	int baud;

	struct tm systime;

public:
	void init(char *local, int port);
	void msgdeal(char *buf, int len);
	struct
	{
		bool received_flag; //是否有接收到数据
		char data[4096];
	} m_new_data_in_t;
	void check_msg(string &msg)
	{
		if (m_new_data_in_t.received_flag == false)
			return;
		msg.clear();
		msg = m_new_data_in_t.data;
		printf("msg=%s\n", msg.c_str());
		m_new_data_in_t.received_flag = false;
	}
};
