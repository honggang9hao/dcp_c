/*************************************************************************
所有的命令列表及处理函数
************************************************************************/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include "command_list.h"
#include "../frame/sys_init.h"
#include "../basic/basic_function.h"
#include <string>
#include "../frame/QXinit.h"
#include "../CWin/driver.h"
using namespace std;
extern s_defpam_t m_defpam_t;
extern s_tmpdata_t m_tmpdata_t;
extern basiclibfunc m_basic_func_t;

extern char szPath[128];
int command_index = 0xFF;
char atrcebuf[512];
static bcm_control_t bcm_control[] =
	{

		{"DI", &cmd_di},

		{"QZ", &cmd_qz},

		{"ID", &cmd_id},
		{"SETNET", &cmd_setnet},
		{"LONG", &cmd_long},
		{"LAT", &cmd_lat},
		{"ALT", &cmd_alt},
		{"SS", &cmd_ss},
		{"STAT", &cmd_stat},

		{"AUTOCHECK", &cmd_autocheck},
		{"HELP", &cmd_help},
		{"RESET", &cmd_reset},
		{"READDATA", &cmd_readdata},

		{"FREQ", &cmd_freq},
		{"FIXEDLENGTH", &cmd_fixedlength},
		{"SWITCHAFC", &cmd_switchafc},

		{"SWITCHSCAN", &cmd_switchscan},
		{"NUMCHANNEL", &cmd_numchannel},

		{"BANDWIDTH", &cmd_bandwidth},
		{"DATETIME", &cmd_datetime},
		{"POWER", &cmd_power},

		{"IPMODE", &cmd_ipmode},
		{"IP", &cmd_ip},
		{"ROUTE", &cmd_route},

		{"RESTORE", &cmd_restore},

		{"SONDE_NUM", &cmd_sonde_num},
		{"SONDE_FREQ", &cmd_sonde_freq},
		{"SONDE_WORKMODE", &cmd_sonde_workmode},
		{"SONDE_TIMESLOT", &cmd_sonde_timeslot},
		{"SONDE_TRANSPOWER", &cmd_sonde_transpower},
		{"SONDE_RATIO", &cmd_sonde_ratio},
		{"SONDE_BAUD", &cmd_sonde_baud},

		{"SETSTATE", &cmd_setstate},   //基测箱
		{"BGED", &cmd_setdateonoff},   //接收器数据往服务发送启动停止控制
		{"TCHEX", &cmd_setscanafchex}, //设置pc与扫频、探空 透传 0：全部关闭 1：扫频开启 2：探空开启

		{"DOWN", &cmd_QXdown},		//气象字典数据下载
		{"SN", &cmd_sn},			//sn号读取
		{"G4INFO", &cmd_Get4Ginfo}, //4G模块信息
		{"SVIP", &cmd_svip},		//读取服务器IP
};

int getSeparator(char *rcvdata)
{
	int i = 0;
	for (i = 0; i < strlen(rcvdata); i++)
	{
		if ((rcvdata[i] == ' ') || (rcvdata[i] == ',') || (rcvdata[i] == 0x0D) || (rcvdata[i] == 0x0A))
		{
			break;
		}
	}
	return i;
}

int rec_pkt_deal(char *data, char *rbuf)
{
	int i, j;
	int ret = 0;
	char *p = NULL;
	char data_II[64] = {0};
	int index;
	int commandNum = sizeof(bcm_control) / sizeof(bcm_control_t);

	index = getSeparator(data);
	if (index > 20)
	{
		return sprintf(rbuf, "<BAD COMMAND>\r\n");
	}
	else
	{
		memset(data_II, 0, 64);
		memcpy(data_II, data, index);
		str2STR(data_II, index); //命令转大写
	}

	printf(" command:%s\n", data_II);
	//printf(" data_II : %02x %02x\n", data[0], data[1]);
	if (data[0] == 0x0d && data[1] == 0x0a)
	{

		return sprintf(rbuf, "\r\n");
	}

	for (i = 0; i < commandNum; i++)
	{
		if (0 == strcmp(data_II, bcm_control[i].name))
		{
			ret = (bcm_control[i].action)(data, rbuf);
			command_index = i;
			//printf(" rbuf:%s\n",rbuf);
			return ret;
		}
	}

	return sprintf(rbuf, "\r\n"); //<BAD COMMAND>
}
void str2STR(char *buf, int len)
{
	if (len > 0)
		for (int i = 0; i < len; i++)
		{
			if (buf[i] >= 'a' && buf[i] <= 'z')
				buf[i] = buf[i] - 32;
		}
}
int check_digit(char *p, int len)
{
	int i;
	for (i = 0; i < len; i++)
	{
		if (0 == isdigit(*(p + i)))
		{
			return -1;
		}
	}
	return 0;
}
int check_data(int year, int month, int date)
{
	int month_data[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	if ((((year % 4) == 0) && ((year % 100) != 0)) || ((year % 400) == 0))
	{
		//闰月
		month_data[2] = 29;
	}

	if (date > month_data[month])
		return -1;

	return 0;
}

int cmd_di(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<DI,%s,%03d,BADCOMMAND>\r\n",m_defpam_t.baseinfo.devtype , m_defpam_t.baseinfo.id);
	}
	else
	{

		if (strstr(buf, ",YALL,FFF"))
		{
			return sprintf(rbuf, "<DI,%s,%03d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
		}
		else
			goto err;
	}
err:
	return sprintf(rbuf, "<DI,%s,%03d,BADCOMMAND>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_qz(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char qz_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,\r\n],%[^,\r\n],%[^,\r\n]", devtype, id_s, qz_s);
		if (ret == 3) //设置
		{
			// cout<<" command "<<buf<<" len "<< strlen(buf)<<endl;

			// cout<<" devtype "<<devtype<<" "<<strlen(devtype)<<endl;
			// cout<<" id_s "<<id_s<<" "<<strlen(id_s)<<endl;
			// cout<<" qz_s "<<qz_s<<" "<<strlen(qz_s)<<endl;

			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
#if 0
			for(i=0; i<strlen(id_s); i++)
			{
				if(0 == isdigit(id_s[i]))
				{
					goto err;
				}
			}
#else
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;
#endif

			if (strlen(qz_s) != 5)
				goto err;
			for (i = 0; i < strlen(qz_s); i++)
			{
				if (0 == isdigit(qz_s[i]))
				{
					goto err;
				}
			}

			memcpy(m_defpam_t.baseinfo.qz, qz_s, 5);
			ISysConfig configtemp;
			configtemp.Sys_QZSet(m_defpam_t.baseinfo.qz);
			//savepam();
			return sprintf(rbuf, "<QZ,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
		}
		else if (ret == 2) //读取
		{

#if 0
			if(strlen(devtype)!=4)goto err;
			if(memcmp(devtype,"YSRP",4)) goto err;
	 
			if(strlen(id_s)!=3)goto err;
#if 0
			for(i=0; i<strlen(id_s); i++)
			{
				if(0 == isdigit(id_s[i]))
				{
					goto err;
				}
			}
#else
			if(atoi(id_s)!=m_defpam_t.baseinfo.id )goto err;
#endif
#endif

			//不管参数对不对，都认为是读取吧
			return sprintf(rbuf, "<QZ,%s,%03d,%s>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.baseinfo.qz);
		}
	}

err:
	return sprintf(rbuf, "<QZ,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_id(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char qz_s[64] = {0};
		char id_new_s[32] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%[^,\r\n]", devtype, id_s, id_new_s);
		if (ret == 3) //设置
		{
			cout << " devtype " << devtype << endl;
			cout << " id_s " << id_s << endl;
			cout << " id_new_s " << id_new_s << endl;

			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
#if 0
			for(i=0; i<strlen(id_s); i++)
			{
				if(0 == isdigit(id_s[i]))
				{
					goto err;
				}
			}
#else
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;
#endif

			if (strlen(id_new_s) != 3)
				goto err;
			for (i = 0; i < strlen(id_new_s); i++)
			{
				if (0 == isdigit(id_new_s[i]))
				{
					goto err;
				}
			}
			sprintf(rbuf, "<ID,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);

			m_defpam_t.baseinfo.id = atoi(id_new_s);
			ISysConfig configtemp;
			configtemp.Sys_IDSet(m_defpam_t.baseinfo.id);
			//savepam();
			return strlen(rbuf);
		}
		else if (ret == 2) //读取
		{

#if 0
			if(strlen(devtype)!=4)goto err;
			if(memcmp(devtype,"YSRP",4)) goto err;
	 
			if(strlen(id_s)!=3)goto err;
#if 0
			for(i=0; i<strlen(id_s); i++)
			{
				if(0 == isdigit(id_s[i]))
				{
					goto err;
				}
			}
#else
			if(atoi(id_s)!=m_defpam_t.baseinfo.id )goto err;
#endif
#endif

			//不管参数对不对，都认为是读取吧
			return sprintf(rbuf, "<ID,%s,%03d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
		}
	}

err:
	return sprintf(rbuf, "<ID,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}

int cmd_setnet(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char qz_s[64] = {0};
		char ip_s[32] = {0};
		char port_s[8] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,],%[^,\r\n],%[^,\r\n]", devtype, id_s, ip_s, port_s);
		// cout<<" ret "<<ret<<endl;
		// cout<<devtype<<" "<<id_s<<" "<<ip_s<<" "<<port_s<<endl;

		if (ret == 4) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;

			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			for (i = 0; i < strlen(ip_s); i++)
			{
				if (0 != isdigit(ip_s[i]) || ip_s[i] == '.')
				{
				}
				else
					goto err;
			}

			for (i = 0; i < strlen(port_s); i++)
			{
				if (0 == isdigit(port_s[i]))
					goto err;
			}

			memset(m_defpam_t.m_tcp_link[0].svip, 0, 32);
			memcpy(m_defpam_t.m_tcp_link[0].svip, ip_s, strlen(ip_s));
			m_defpam_t.m_tcp_link[0].port = atoi(port_s);

			ISysConfig configtemp;
			configtemp.Sys_ServerIPSet(m_defpam_t.m_tcp_link[0].svip);
			configtemp.Sys_ServerPortSet(m_defpam_t.m_tcp_link[0].port);
			//savepam();
			return sprintf(rbuf, "<SETNET,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
		}
		else //if(ret==3)//读取
		{

#if 0
			if(strlen(devtype)!=4)goto err;
			if(memcmp(devtype,"YSRP",4)) goto err;
	 
			if(strlen(id_s)!=3)goto err;
#if 0
			for(i=0; i<strlen(id_s); i++)
			{
				if(0 == isdigit(id_s[i]))
				{
					goto err;
				}
			}
#else
			if(atoi(id_s)!=m_defpam_t.baseinfo.id )goto err;
#endif
#endif

			//不管参数对不对，都认为是读取吧
			return sprintf(rbuf, "<SETNET,%s,%03d,%s,%d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.m_tcp_link[0].svip, m_defpam_t.m_tcp_link[0].port);
		}
	}

err:
	return sprintf(rbuf, "<SETNET,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_long(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char long_s[32] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%[^,\r\n]", devtype, id_s, long_s);
		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			if (strlen(long_s) != 9)
				goto err;
			for (i = 0; i < strlen(long_s); i++)
			{
				if (0 == isdigit(long_s[i]))
				{
					goto err;
				}
			}
			cout << id_s << " " << long_s << " " << strlen(long_s) << endl;
			m_defpam_t.m_gps_info.lon = atoi(long_s);
			//ISysConfig configtemp;
			//configtemp.Sys_LongSet(m_defpam_t.m_gps_info.lon);

			//savepam();
			return sprintf(rbuf, "<LONG,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
		}
		else if (ret == 2) //读取
		{
			//不管参数对不对，都认为是读取吧
			return sprintf(rbuf, "<LONG,%s,%03d,%u>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.m_gps_info.lon);
		}
	}

err:
	return sprintf(rbuf, "<LONG,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}

int cmd_lat(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char lat_s[32] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%[^,\r\n]", devtype, id_s, lat_s);
		if (ret == 3) //设置
		{
			//printf("devtype:%s id_s:%s lat_s:%s id:%d \n", devtype,id_s,lat_s,m_defpam_t.baseinfo.id);
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;
			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;
			if (strlen(lat_s) != 8)
				goto err;

			for (i = 0; i < strlen(lat_s); i++)
			{
				if (0 == isdigit(lat_s[i]))
				{
					goto err;
				}
			}
			m_defpam_t.m_gps_info.lat = atoi(lat_s);
			//ISysConfig configtemp;
			//configtemp.Sys_LATSet(m_defpam_t.m_gps_info.lat);
			//savepam();
			return sprintf(rbuf, "<LAT,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
		}
		else if (ret == 2) //读取
		{
			//不管参数对不对，都认为是读取吧
			return sprintf(rbuf, "<LAT,%s,%03d,%u>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.m_gps_info.lat);
		}
	}

err:
	return sprintf(rbuf, "<LAT,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}

int cmd_alt(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char alt_s[32] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%[^,\r\n]", devtype, id_s, alt_s);
		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			for (i = 0; i < strlen(alt_s); i++)
			{
				if (0 == isdigit(alt_s[i]))
				{
					goto err;
				}
			}
			m_defpam_t.m_gps_info.alt = atoi(alt_s);
			//ISysConfig configtemp;
			//configtemp.Sys_ALTSet(m_defpam_t.m_gps_info.alt);
			//savepam();
			return sprintf(rbuf, "<ALT,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
		}
		else if (ret == 2) //读取
		{
			//不管参数对不对，都认为是读取吧
			return sprintf(rbuf, "<ALT,%s,%03d,%u>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.m_gps_info.alt);
		}
	}

err:
	return sprintf(rbuf, "<ALT,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}

int cmd_ss(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,\r\n],%[^,\r\n]", devtype, id_s);
		if (ret == 2) //查询
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			//不管参数对不对，都认为是读取

			int rlen = sprintf(rbuf, "<SS,%s,%03d,DI,%s,QZ,%s,ID,%03d,SN,%s,", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.qz, m_defpam_t.baseinfo.id, m_defpam_t.baseinfo.sn);

			//	rlen +=sprintf(rbuf+rlen, ",SETNET,%s,%d,SWITCHAFC,%d,SWITCHSCAN,%d,BANDWITCH,%d",m_defpam_t.m_tcp_link[0].svip,m_defpam_t.m_tcp_link[0].port,m_defpam_t.m_switch_info.afc,m_defpam_t.m_reciever_info.bandwidth);

			rlen += sprintf(rbuf + rlen, "LAT,%u,LONG,%u,ALT,%d,FREQ,0,%u,%u,%u,%u,%u,%u,%u,%u>\r\n", m_defpam_t.m_gps_info.lat, m_defpam_t.m_gps_info.lon, m_defpam_t.m_gps_info.alt,
							m_defpam_t.m_receiver_info.m_freq_point[0].freq, m_defpam_t.m_receiver_info.m_freq_point[1].freq, m_defpam_t.m_receiver_info.m_freq_point[2].freq, m_defpam_t.m_receiver_info.m_freq_point[3].freq,
							m_defpam_t.m_receiver_info.m_freq_point[4].freq, m_defpam_t.m_receiver_info.m_freq_point[5].freq, m_defpam_t.m_receiver_info.m_freq_point[6].freq, m_defpam_t.m_receiver_info.m_freq_point[7].freq);

			return rlen;
		}
	}

err:
	return sprintf(rbuf, "<SS,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}

int cmd_stat(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,\r\n],%[^,\r\n]", devtype, id_s);
		if (ret == 2) //查询
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			return sprintf(rbuf, "<STAT,%s,%03d,%d,%d,%d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id,
						   m_tmpdata_t.m_receive_state_t.inner_temp,
						   m_tmpdata_t.m_receive_state_t.inner_power,
						   m_tmpdata_t.m_receive_state_t.outer_power);
		}
	}

err:
	return sprintf(rbuf, "<STAT,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_autocheck(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,],%s", devtype, id_s);
		if (ret == 2) //查询
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			return sprintf(rbuf, "<AUTOCHECK,T,%s,%s,%s,%03d,%s>\r\n", m_defpam_t.baseinfo.devtype, "001", m_defpam_t.baseinfo.qz, m_defpam_t.baseinfo.id,
						   m_defpam_t.baseinfo.sn);
		}
	}

err:
	return sprintf(rbuf, "<AUTOCHECK,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_help(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,],%s", devtype, id_s);
		if (ret == 2) //查询
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			int commandNum = sizeof(bcm_control) / sizeof(bcm_control_t);
			int rlen = 0;

			rlen = sprintf(rbuf, "<HELP,%s,%03d,", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);

			for (i = 0; i < commandNum; i++)
			{
				if (i == 0)
				{
					rlen += sprintf(rbuf + rlen, "%s,", bcm_control[i].name);
				}
				else if ((i + 1) == commandNum)
				{
					rlen += sprintf(rbuf + rlen, "%s>\r\n", bcm_control[i].name);
				}
				else
					rlen += sprintf(rbuf + rlen, "%s,", bcm_control[i].name);
			}

			return rlen;
		}
	}

err:
	return sprintf(rbuf, "<HELP,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_reset(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,],%s", devtype, id_s);
		if (ret == 2) //设置
		{
			if (strlen(devtype) != 4)
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			if (!memcmp(devtype, "YSRP", 4))
			{
				system("reboot");
				return 0;
			}
			else if (!memcmp(devtype, "YSND", 4))
			{
				//探空仪
				int index = 0;
				m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
				m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
				m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
				m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xEE;

				m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
				m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
				m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_BMB;

				m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
					snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<RESET,%s,%03d,no response>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);

				return 0;
			}
		}
	}

err:
	return sprintf(rbuf, "<RESET,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_restore(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,],%s", devtype, id_s);
		if (ret == 2) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			char cmd[128];
			snprintf(cmd, sizeof(cmd), "rm %s", szPath);
			system(cmd);
			system("reboot");
		}
	}

err:
	return sprintf(rbuf, "<RESTORE,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_readdata(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,],%s", devtype, id_s);
		if (ret == 2) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			return sprintf(rbuf, "<READDATA,%s,%s,%03d,%s>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.qz, m_defpam_t.baseinfo.id,
						   m_tmpdata_t.m_receive_state_t.hex_data);
		}
	}

err:
	return sprintf(rbuf, "<READDATA,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}

int cmd_freq(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;
	printf("p=%s\n", buf);
	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char ch_s[32] = {0};
		char freq_s[32] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,],%[^,\r\n],%[^,\r\n]", devtype, id_s, ch_s, freq_s);
		if (ret == 4) //设置
		{
			printf("p=%sdevtype:%s id_s:%s ch_s:%s freq_s:%s\n", p, devtype, id_s, ch_s, freq_s);
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			if (strlen(ch_s) != 1)
				goto err;
			if (atoi(ch_s) < 1)
				goto err;
			if (atoi(ch_s) > 8)
				goto err;

			for (i = 0; i < strlen(freq_s); i++)
			{
				if (0 == isdigit(freq_s[i]))
					goto err;
			}

			printf("tankong command:%d freq:%s\n", ret, freq_s);
			m_defpam_t.m_receiver_info.m_freq_point[atoi(ch_s) - 1].freq = atoi(freq_s);
			//ISysConfig configtemp;
			//configtemp.Sys_R_FREQSet(&m_defpam_t.m_receiver_info.m_freq_point[0].freq);

			//savepam();
			//需要将此指令下发到实际的接收机里去 这里需要做一个转换

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x00;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x07;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = atoi(ch_s); //通道
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x01;		 //命令字
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = m_defpam_t.m_receiver_info.m_freq_point[atoi(ch_s) - 1].freq >> 24;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = m_defpam_t.m_receiver_info.m_freq_point[atoi(ch_s) - 1].freq >> 16;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = m_defpam_t.m_receiver_info.m_freq_point[atoi(ch_s) - 1].freq >> 8;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = m_defpam_t.m_receiver_info.m_freq_point[atoi(ch_s) - 1].freq;

			U8 sum = 255 - m_basic_func_t.calc_sum(m_tmpdata_t.m_ex_cmd_t.sender.cmd + 3, index - 3) + 1;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = sum;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;

			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_RECIEVER;
			m_tmpdata_t.m_ex_cmd_t.sender.pam = atoi(ch_s); //通道

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<FREQ,%s,%03d,no response>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
			printf("send :%s \n", m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response);
			//
			return 0; // sprintf(rbuf, "<FREQ,%s,%03d,T>\r\n",m_defpam_t.baseinfo.devtype , m_defpam_t.baseinfo.id);
		}
		else if (ret == 3) //读取
		{

			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			//	if(strlen(ch_s)!=1)goto err;
			//	 cout<<devtype<<" "<<id_s<<" "<<ch_s<<" "<<endl;
			if (atoi(ch_s) < 0)
				goto err;
			//	cout<<devtype<<" "<<id_s<<" "<<ch_s<<" "<<endl;
			if (atoi(ch_s) > 8)
				goto err;

			if (atoi(ch_s) == 0) //全部
			{
				return sprintf(rbuf, "<FREQ,%s,%03d,%d,%u,%u,%u,%u,%u,%u,%u,%u>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, atoi(ch_s),
							   m_defpam_t.m_receiver_info.m_freq_point[0].freq, m_defpam_t.m_receiver_info.m_freq_point[1].freq, m_defpam_t.m_receiver_info.m_freq_point[2].freq, m_defpam_t.m_receiver_info.m_freq_point[3].freq,
							   m_defpam_t.m_receiver_info.m_freq_point[4].freq, m_defpam_t.m_receiver_info.m_freq_point[5].freq, m_defpam_t.m_receiver_info.m_freq_point[6].freq, m_defpam_t.m_receiver_info.m_freq_point[7].freq);
			}

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x00;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x03;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = atoi(ch_s); //通道
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x02;		 //命令字

			U8 sum = 255 - m_basic_func_t.calc_sum(m_tmpdata_t.m_ex_cmd_t.sender.cmd + 3, index - 3) + 1;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = sum;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_RECIEVER;
			m_tmpdata_t.m_ex_cmd_t.sender.pam = atoi(ch_s); //通道

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<FREQ,%s,%03d,no response>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
			printf("send :%s \n", m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response);
			//不管参数对不对，都认为是读取吧
			return 0; //sprintf(rbuf, "<FREQ,%s,%03d,%d,%u>\r\n",m_defpam_t.baseinfo.devtype , m_defpam_t.baseinfo.id, atoi(ch_s),m_defpam_t.m_receiver_info.m_freq_point[atoi(ch_s)-1].freq);
		}
	}

err:
	return sprintf(rbuf, "<FREQ,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}

int cmd_fixedlength(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int ch = 1;
		int fixed;
		int fixed_len;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d,%d", devtype, id_s, &fixed, &fixed_len);

		printf("ret:%d devtype:%s id_s:%s fixed:%d fixed_len:%d\n", ret, devtype, id_s, fixed, fixed_len);
		if (ret == 4) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			//if(ch<1) goto err;
			//if(ch>8) goto err;

			if (fixed != 0 && fixed != 1)
				goto err;

			if (fixed_len < 10 || fixed_len > 200)
				goto err;
			for (size_t i = 0; i < 8; i++)
			{
				m_defpam_t.m_receiver_info.m_fixedlength_info[i].fixed = fixed;
				m_defpam_t.m_receiver_info.m_fixedlength_info[i].fixed_len = fixed_len;
			}

			//ISysConfig configtemp;
			//configtemp.Sys_AFC_FIXEDSet(fixed, fixed_len);
			//  savepam();

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x00;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x05;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = ch;   //通道改为默认1
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x06; //命令字
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = fixed;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = fixed_len;
			U8 sum = 255 - m_basic_func_t.calc_sum(m_tmpdata_t.m_ex_cmd_t.sender.cmd + 3, index - 3) + 1;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = sum;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_RECIEVER;
			m_tmpdata_t.m_ex_cmd_t.sender.pam = ch; //通道

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<FIXEDLENGTH,%s,%03d,no response>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);

			return 0;
			//return sprintf(rbuf, "<FIXEDLENGTH,%s,%03d,T>\r\n",m_defpam_t.baseinfo.devtype ,m_defpam_t.baseinfo.id);
		}
		else if (ret == 2) //读取
		{

			if (ch == 0) //全部
			{
				return sprintf(rbuf, "<FIXEDLENGTH,%s,%03d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, ch,
							   1, m_defpam_t.m_receiver_info.m_fixedlength_info[0].fixed, m_defpam_t.m_receiver_info.m_fixedlength_info[0].fixed_len,
							   2, m_defpam_t.m_receiver_info.m_fixedlength_info[1].fixed, m_defpam_t.m_receiver_info.m_fixedlength_info[1].fixed_len,
							   3, m_defpam_t.m_receiver_info.m_fixedlength_info[2].fixed, m_defpam_t.m_receiver_info.m_fixedlength_info[2].fixed_len,
							   4, m_defpam_t.m_receiver_info.m_fixedlength_info[3].fixed, m_defpam_t.m_receiver_info.m_fixedlength_info[3].fixed_len,
							   5, m_defpam_t.m_receiver_info.m_fixedlength_info[4].fixed, m_defpam_t.m_receiver_info.m_fixedlength_info[4].fixed_len,
							   6, m_defpam_t.m_receiver_info.m_fixedlength_info[5].fixed, m_defpam_t.m_receiver_info.m_fixedlength_info[5].fixed_len,
							   7, m_defpam_t.m_receiver_info.m_fixedlength_info[6].fixed, m_defpam_t.m_receiver_info.m_fixedlength_info[6].fixed_len,
							   8, m_defpam_t.m_receiver_info.m_fixedlength_info[7].fixed, m_defpam_t.m_receiver_info.m_fixedlength_info[7].fixed_len);
			}

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x00;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x03;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = ch; //通道
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x07;

			U8 sum = 255 - m_basic_func_t.calc_sum(m_tmpdata_t.m_ex_cmd_t.sender.cmd + 3, index - 3) + 1;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = sum;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;

			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_RECIEVER;
			m_tmpdata_t.m_ex_cmd_t.sender.pam = ch; //通道

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<FIXEDLENGTH,%s,%03d,no response>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);

			return 0;
			//不管参数对不对，都认为是读取吧
			// 	return sprintf(rbuf, "<FIXEDLENGTH,%s,%03d,%d,%d>\r\n",m_defpam_t.baseinfo.devtype , m_defpam_t.baseinfo.id,m_defpam_t.m_receiver_info.m_fixedlength_info.fixed,m_defpam_t.m_receiver_info.m_fixedlength_info.fixed_len);
		}
	}

err:
	return sprintf(rbuf, "<FIXEDLENGTH,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_switchafc(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char ch_s[32];
		int afc;
		int ch = 1;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &afc);

		//cout<<" devetype "<<devtype<<endl;
		//cout<<" id_s "<<id_s<<endl;
		//cout<<" ch_s "<<ch_s<<endl;
		//cout<<" afc "<<afc<<endl;
		//ch=atoi(ch_s);

		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			//if(ch<1)goto err;
			//if(ch>8)goto err;

			if (afc != 0 && afc != 1)
				goto err;

			m_defpam_t.m_receiver_info.m_switch_info[ch - 1].afc = afc;
			//ISysConfig configtemp;
			//configtemp.Sys_AFC_SWITCHAFCSet(afc);

			// savepam();

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x00;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x04;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = ch;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x03; //命令字
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = afc;
			U8 sum = 255 - m_basic_func_t.calc_sum(m_tmpdata_t.m_ex_cmd_t.sender.cmd + 3, index - 3) + 1;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = sum;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_RECIEVER;

			m_tmpdata_t.m_ex_cmd_t.sender.pam = ch; //通道

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<SWITCHAFC,%s,%03d,no response>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);

			return 0; //sprintf(rbuf, "<SWITCHAFC,%s,%03d,T>\r\n",m_defpam_t.baseinfo.devtype , m_defpam_t.baseinfo.id);
		}
		else if (ret == 2) //读取  不让查询afc，所以这里就这么返回
		{

			if (ch == 0) //全部
			{
				return sprintf(rbuf, "<SWITCHAFC,%s,%03d,%d,%d,%d,%d,%d,%d,%d,%d,%d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, ch,
							   m_defpam_t.m_receiver_info.m_switch_info[0].afc, m_defpam_t.m_receiver_info.m_switch_info[1],
							   m_defpam_t.m_receiver_info.m_switch_info[2].afc, m_defpam_t.m_receiver_info.m_switch_info[3],
							   m_defpam_t.m_receiver_info.m_switch_info[4].afc, m_defpam_t.m_receiver_info.m_switch_info[5],
							   m_defpam_t.m_receiver_info.m_switch_info[6].afc, m_defpam_t.m_receiver_info.m_switch_info[7]);
			}

			if (ch < 1)
				goto err;
			if (ch > 8)
				goto err;
			//不管参数对不对，都认为是读取吧
			return sprintf(rbuf, "<SWITCHAFC,%s,%03d,%03d,%d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, ch, m_defpam_t.m_receiver_info.m_switch_info[ch - 1].afc);
		}
	}

err:
	return sprintf(rbuf, "<SWITCHAFC,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}

int cmd_switchscan(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int scan;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &scan);
		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			if (scan != 0 && scan != 1)
				goto err;

			m_defpam_t.m_freq_scaner_info.scan = scan;
			//ISysConfig configtemp;
			//configtemp.Sys_SWITCHSCANSet(scan);
			//savepam();

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x00;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x04;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x10; //频谱仪地址
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x51; //命令字
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = scan;

			U8 sum = 255 - m_basic_func_t.calc_sum(m_tmpdata_t.m_ex_cmd_t.sender.cmd + 3, index - 3) + 1;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = sum;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_SPECTRUMANALYZER;

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<SWITCHSCAN,%s,%03d,no response>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);

			return 0; //sprintf(rbuf, "<SWITCHSCAN,%s,%03d,T>\r\n",m_defpam_t.baseinfo.devtype ,m_defpam_t.baseinfo.id);
		}
		else if (ret == 2) //读取  没有扫频的开关都命令，所以这里直接返回
		{

			//不管参数对不对，都认为是读取吧
			return sprintf(rbuf, "<SWITCHSCAN,%s,%03d,%d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.m_freq_scaner_info.scan);
		}
	}

err:
	return sprintf(rbuf, "<SWITCHSCAN,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_numchannel(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,\r\n],%[^,\r\n]", devtype, id_s);
		if (ret == 2) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			return sprintf(rbuf, "<NUMCHANNEL,%s,%03d,%d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.m_receiver_info.numchannel);
		}
		else
		{
			//不管参数对不对，都认为是读取吧
			goto err;
			// 	return sprintf(rbuf, "<NUMCHANNEL,%s,%03d,%d>\r\n",m_defpam_t.baseinfo.devtype , m_defpam_t.baseinfo.id,m_defpam_t.m_receiver_info.numchannel);
		}
	}

err:
	return sprintf(rbuf, "<NUMCHANNEL,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_bandwidth(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int scan_mode;
		int bandwidth;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d,%d", devtype, id_s, &scan_mode, &bandwidth);
		if (ret == 4) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			if (scan_mode != 1 && scan_mode != 3 && scan_mode != 6)
				goto err;

			m_defpam_t.m_freq_scaner_info.scan_mode.mode = scan_mode;
			m_defpam_t.m_freq_scaner_info.scan_mode.bandwidth = bandwidth;

			//ISysConfig configtemp;
			//configtemp.Sys_BANDWIDTHSet(scan_mode, bandwidth);
			//savepam();

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x00;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x08;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x10; //设备地址
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x52; //命令字
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = scan_mode;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = bandwidth >> 24;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = bandwidth >> 16;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = bandwidth >> 8;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = bandwidth;

			U8 sum = 255 - m_basic_func_t.calc_sum(m_tmpdata_t.m_ex_cmd_t.sender.cmd + 3, index - 3) + 1;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = sum;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_SPECTRUMANALYZER;

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<BANDWITCH,%s,%03d,no response>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);

			return 0; //sprintf(rbuf, "<BANDWIDTH,%s,%03d,T>\r\n",m_defpam_t.baseinfo.devtype ,  m_defpam_t.baseinfo.id);
		}
		else
		{

			return sprintf(rbuf, "<BANDWIDTH,%s,%03d,%d,%u>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, m_defpam_t.m_freq_scaner_info.scan_mode.mode, m_defpam_t.m_freq_scaner_info.scan_mode.bandwidth);
		}
	}

err:
	return sprintf(rbuf, "<BANDWIDTH,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_datetime(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char datetime_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%s", devtype, id_s, datetime_s);
		printf("ret:%d", ret);

		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			if (set_datetime_num(datetime_s, rbuf) == 0)
			{
				return sprintf(rbuf, "<DATETIME,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
			}
			else
				return sprintf(rbuf, "<DATETIME,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
		}
		else
		{ //读取认为都需要返回
			basiclibfunc m_basiclibfunc_t;
			struct tm time = m_basiclibfunc_t.getCurrentTime();
			return sprintf(rbuf, "<DATETIME,%s,%d,%04d-%02d-%02d %02d:%02d:%02d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id, time.tm_year, time.tm_mon, time.tm_mday, time.tm_hour, time.tm_min, time.tm_sec);
		}
	}

err:
	return sprintf(rbuf, "<DATETIME,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_power(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int mode;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &mode);
		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			if (mode != 1 && mode != 0)
				goto err;

			return sprintf(rbuf, "<POWER,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.qz, m_defpam_t.baseinfo.id);
		}
		else
		{

			return sprintf(rbuf, "<POWER,%s,%03d,%d,%d,%u>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.qz, m_defpam_t.baseinfo.id, m_defpam_t.m_freq_scaner_info.scan_mode.mode, m_defpam_t.m_freq_scaner_info.scan_mode.bandwidth);
		}
	}

err:
	return sprintf(rbuf, "<POWER,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}

int cmd_ipmode(char *buf, char *rbuf)
{

	char *p;
	p = strchr(buf, ',');
	if (NULL == p)
	{
		return sprintf(rbuf, "<%d>\r\n", m_defpam_t.eth0_info.mode);
	}
	else
	{
		int id = atoi(p + 1);
		if (id == 0 || id == 1)
		{
			m_defpam_t.eth0_info.mode = id;
			savepam();
			return sprintf(rbuf, "<T>\r\n");
		}
		else
			goto err;
	}
err:
	return sprintf(rbuf, "<F>\r\n");
}
int cmd_ip(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		return sprintf(rbuf, "<%s>\r\n", m_defpam_t.eth0_info.ip);
	}
	else
	{
		char tmp[32];
		memset(tmp, 0, 32);
		sscanf(p + 1, "%s", tmp);

		memcpy(m_defpam_t.eth0_info.ip, tmp, strlen(tmp));
		savepam();
		return sprintf(rbuf, "<T>\r\n");
	}
err:
	return sprintf(rbuf, "<F>\r\n");
}
int cmd_route(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		return sprintf(rbuf, "<%s>\r\n", m_defpam_t.eth0_info.route);
	}
	else
	{
		char tmp[32];
		memset(tmp, 0, 32);
		sscanf(p + 1, "%s", tmp);

		memcpy(m_defpam_t.eth0_info.route, tmp, strlen(tmp));
		savepam();
		return sprintf(rbuf, "<T>\r\n");
	}
err:
	return sprintf(rbuf, "<F>\r\n");
}

int setSystemTime(struct tm *tp, char *rbuf)
{
	struct tm _tm;
	time_t timepq;

	_tm.tm_sec = tp->tm_sec;
	_tm.tm_min = tp->tm_min;
	_tm.tm_hour = tp->tm_hour;
	_tm.tm_mday = tp->tm_mday;
	_tm.tm_mon = tp->tm_mon - 1;
	_tm.tm_year = tp->tm_year - 1900;

	timepq = mktime(&_tm);
	stime(&timepq);
	system("hwclock -w");

	return 0;
}

int set_datetime_num(char *buf, char *rbuf)
{
	char i = 0;
	char *p = NULL;
	int hour;
	int min = 0, sec;
	int year;
	int month = 0, date;
	struct tm *tp;
	time_t timep;

	if (check_digit(buf, 4) == -1)
	{
		goto err;
	}
	year = atoi(buf);
	p = buf;
	for (i = 0; i < 2; i++)
	{
		p = strchr(p, '-');
		if (NULL != p)
		{
			p = p + 1;
			if (check_digit(p, 2) == -1)
			{
				goto err;
			}
			(i == 0) ? (month = atoi(p)) : (date = atoi(p));
			continue;
		}
		goto err;
	}
	if ((year < 2020) || (month > 12) || (date > 31))
	{
		goto err;
	}
	if (-1 == check_data(year, month, date))
		goto err;
	p = strchr(p, ',');
	if (NULL == p)
	{
		goto err;
	}
	if (check_digit(p + 1, 2) == -1)
	{
		goto err;
	}
	hour = atoi(p + 1);
	for (i = 0; i < 2; i++)
	{
		p = strchr(p, ':');
		if (NULL != p)
		{
			p = p + 1;
			if (check_digit(p, 2) == -1)
			{
				goto err;
			}
			(i == 0) ? (min = atoi(p)) : (sec = atoi(p));
			continue;
		}
		goto err;
	}
	if ((min > 59) || (sec > 59) || (hour > 23))
	{
		goto err;
	}
	time(&timep);
	tp = localtime(&timep);

	tp->tm_year = year;
	tp->tm_mon = month;
	tp->tm_mday = date;
	tp->tm_hour = hour;
	tp->tm_min = min;
	tp->tm_sec = sec;
	setSystemTime(tp, rbuf);
	return 0;

err:
	return -1;
}

//设置读取探空仪编号
int cmd_sonde_num(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};

		int ret = sscanf(p + 1, "%[^,],%s", devtype, id_s);
		if (ret == 2) //读取 读取探空仪编号
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xF1;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x00;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x00;

			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_BMB;

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<SOUND_NUM,%s,%03d,no response>\r\n", "YSND", m_defpam_t.baseinfo.id);

			return 0;
			//不管参数对不对，都认为是读取吧
			// 	return sprintf(rbuf, "<FIXEDLENGTH,%s,%03d,%d,%d>\r\n",m_defpam_t.baseinfo.devtype , m_defpam_t.baseinfo.id,m_defpam_t.m_receiver_info.m_fixedlength_info.fixed,m_defpam_t.m_receiver_info.m_fixedlength_info.fixed_len);
		}
	}

err:
	return sprintf(rbuf, "<SONDE_NUM,%s,%03d,F>\r\n", "YSND", m_defpam_t.baseinfo.id);
}

//设置读取探空仪频点
int cmd_sonde_freq(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		long int freq = 0;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &freq);
		// printf("devtype %s %d\r\n",devtype,strlen(devtype));
		// printf("id_s %s %d \r\n",id_s,strlen(id_s));
		// printf("freq %d\r\n",freq);
		// printf("ret:%d\r\n",ret);
		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			freq = freq / 1000; //变成KHZ单位
			int freq1 = (freq - 400000) + 1;
			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xF6;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = freq1 >> 8;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = freq1;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x01;

			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_BMB;

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<SONDE_FREQ,%s,%03d,no response>\r\n", "YSND", m_defpam_t.baseinfo.id);

			return 0;
			//不管参数对不对，都认为是读取吧
			// 	return sprintf(rbuf, "<FIXEDLENGTH,%s,%03d,%d,%d>\r\n",m_defpam_t.baseinfo.devtype , m_defpam_t.baseinfo.id,m_defpam_t.m_receiver_info.m_fixedlength_info.fixed,m_defpam_t.m_receiver_info.m_fixedlength_info.fixed_len);
		}
		else if (ret == 2) //读取
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xA8;

			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_BMB;

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<SONDE_FREQ,%s,%03d,no response>\r\n", "YSND", m_defpam_t.baseinfo.id);

			return 0;
			//不管参数对不对，都认为是读取吧
			// 	return sprintf(rbuf, "<FIXEDLENGTH,%s,%03d,%d,%d>\r\n",m_defpam_t.baseinfo.devtype , m_defpam_t.baseinfo.id,m_defpam_t.m_receiver_info.m_fixedlength_info.fixed,m_defpam_t.m_receiver_info.m_fixedlength_info.fixed_len);
		}
	}

err:
	return sprintf(rbuf, "<SONDE_FREQ,%s,%03d,F>\r\n", "YSND", m_defpam_t.baseinfo.id);
}

//设置读取探空仪工作模式
int cmd_sonde_workmode(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int mode;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &mode);
		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;
			if (mode == 0 || mode == 1 || mode == 2)
				;
			else
				goto err;

			return sprintf(rbuf, "<SONDE_WORKMODE,waiting....>\r\n");
		}
		else if (ret == 2) //读取
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			return sprintf(rbuf, "<SONDE_WORKMODE,waiting....>\r\n");
		}
	}

err:
	return sprintf(rbuf, "<SONDE_WORKMODE,%s,%03d,F>\r\n", "YSND", m_defpam_t.baseinfo.id);
}

//设置读取探空仪频点
int cmd_sonde_timeslot(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int pam;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &pam);
		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			int index = 0;
			return sprintf(rbuf, "<SONDE_TIMESLOT,waiting....>\r\n");
		}
		else if (ret == 2) //读取
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			return sprintf(rbuf, "<SONDE_TIMESLOT,waiting....>\r\n");
		}
	}

err:
	return sprintf(rbuf, "<SONDE_TIMESLOT,%s,%03d,F>\r\n", "YSND", m_defpam_t.baseinfo.id);
}

//设置读取探空仪发射功率
int cmd_sonde_transpower(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int pam;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &pam);

		//  cout<<" devtype "<<devtype<<endl;
		//  cout<<" id_s "<<id_s<<endl;
		//  cout<<" pam "<<pam<<endl;

		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;
			if (pam < 0)
				goto err;
			if (pam > 5)
				goto err;

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xF7;

			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = pam;

			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_BMB;

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<SONDE_TRANSPOWER,%s,%03d,no response>\r\n", "YSND", m_defpam_t.baseinfo.id);

			return 0; //sprintf(rbuf, "<SONDE_TRANSPOWER,waiting....>\r\n" );
		}
		else if (ret == 2) //读取
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xE2;

			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_BMB;

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<SONDE_TRANSPOWER,%s,%03d,no response>\r\n", "YSND", m_defpam_t.baseinfo.id);

			return 0; // sprintf(rbuf, "<SONDE_TRANSPOWER,waiting....>\r\n" );
		}
	}

err:
	return sprintf(rbuf, "<SONDE_TRANSPOWER,%s,%03d,F>\r\n", "YSND", m_defpam_t.baseinfo.id);
}

//设置读取探空仪系数
int cmd_sonde_ratio(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int pam;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &pam);
		if (ret == 2) //读取
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			return sprintf(rbuf, "<SONDE_RATIO,waiting....>\r\n");
		}
	}

err:
	return sprintf(rbuf, "<SONDE_RATIO,%s,%03d,F>\r\n", "YSND", m_defpam_t.baseinfo.id);
}

//设置读取探空仪空口速率
int cmd_sonde_baud(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int pam;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &pam);
		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			if (pam == 2400 || pam == 4800 || pam == 9600)
				;
			else
			{
				goto err;
			}
			int baud_index = 0;

			if (pam == 2400)
				baud_index = 0;
			else if (pam == 4800)
				baud_index = 1;
			else if (pam == 9600)
				baud_index = 2;

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xA4;

			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = baud_index;

			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_BMB;

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<SONDE_BAUD,%s,%03d,no response>\r\n", "YSND", m_defpam_t.baseinfo.id);

			return 0; //sprintf(rbuf, "<SONDE_BAUD,waiting....>\r\n" );
		}
		else if (ret == 2) //查询
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSND", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			int index = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0x7F;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xFF;
			m_tmpdata_t.m_ex_cmd_t.sender.cmd[index++] = 0xAA;

			m_tmpdata_t.m_ex_cmd_t.sender.cmd_len = index;
			m_tmpdata_t.m_ex_cmd_t.sender.sendCounter = 0;
			m_tmpdata_t.m_ex_cmd_t.sender.target_type = DEV_BMB;

			m_tmpdata_t.m_ex_cmd_t.acker.data_len_if_no_response =
				snprintf((char *)m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response, sizeof(m_tmpdata_t.m_ex_cmd_t.acker.data_if_no_response), "<SONDE_BAUD,%s,%03d,no response>\r\n", "YSND", m_defpam_t.baseinfo.id);

			return 0; //sprintf(rbuf, "<SONDE_BAUD,waiting....>\r\n" );
		}
	}

err:
	return sprintf(rbuf, "<SONDE_BAUD,%s,%03d,F>\r\n", "YSND", m_defpam_t.baseinfo.id);
}

int cmd_setstate(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		int pam;

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%d", devtype, id_s, &pam);
		if (ret == 3) //设置
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YBMB", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			if (pam == 1 || pam == 2 || pam == 3)
				;
			else
			{
				goto err;
			}

			return sprintf(rbuf, "<SETSTATE,%s,%03d,T>\r\n", "YBMB", m_defpam_t.baseinfo.id);
		}
		else if (ret == 2) //查询
		{
			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YBMB", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;

			return sprintf(rbuf, "<SETSTATE,%s,%03d,1>\r\n", "YBMB", m_defpam_t.baseinfo.id);
		}
	}

err:
	return sprintf(rbuf, "<SETSTATE,%s,%03d,F>\r\n", "YBMB", m_defpam_t.baseinfo.id);
}
int cmd_setdateonoff(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char qz_s[64] = {0};
		char id_new_s[32] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%[^,\r\n]", devtype, id_s, id_new_s);
		if (ret == 3) //设置
		{
			cout << " devtype " << devtype << endl;
			cout << " id_s " << id_s << endl;
			cout << " id_new_s " << id_new_s << endl;

			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;

			sprintf(rbuf, "<BGED,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
			m_defpam_t.m_datasend_mode.pcdateonoff = atoi(id_new_s);
			return strlen(rbuf);
		}
		else if (ret == 2) //读取
		{
			return sprintf(rbuf, "<BGED,%s,%d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.m_datasend_mode.pcdateonoff);
		}
	}

err:
	return sprintf(rbuf, "<BGED,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_setscanafchex(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char qz_s[64] = {0};
		char id_new_s[32] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%[^,\r\n]", devtype, id_s, id_new_s);
		if (ret == 3) //设置
		{
			cout << " devtype " << devtype << endl;
			cout << " id_s " << id_s << endl;
			cout << " id_new_s " << id_new_s << endl;

			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;

			sprintf(rbuf, "<TCHEX,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
			m_defpam_t.m_datasend_mode.scanafchexmode = atoi(id_new_s);
			printf("BBBBBB-----%d\n", m_defpam_t.m_datasend_mode.scanafchexmode);
			return strlen(rbuf);
		}
		else if (ret == 2) //读取
		{

			return sprintf(rbuf, "<TCHEX,%s,%d>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.m_datasend_mode.scanafchexmode);
		}
	}

err:
	return sprintf(rbuf, "<TCHEX,%s,%03d,F>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
}
int cmd_QXdown(char *buf, char *rbuf)
{
	char *p = NULL;
	char i;
	printf("buf=%s\n", buf);
	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char datetime_s[64] = {0};
		char datetime_e[64] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%s,%s", devtype, id_s, datetime_s, datetime_e);

		if (ret == 3) //
		{
			int alen;
			memcpy(datetime_e, &datetime_s[20], 19);
			printf("ret:%d 1:%s 2:%s 3:%s 4:%s \n", ret, devtype, id_s, datetime_s, datetime_e);
			//IQXZDInterfaces qxinte;
			//char temptest[1024 * 40];
			g_Bsp_Ifile.ReadFileQXData(datetime_s, datetime_e, rbuf, &alen);
			//printf("len=%d \n%s", alen, rbuf);
			if (alen == 0)
			{
				sprintf(rbuf, "<YIIP,000,F>\r\n");
			}
			return alen;
		}
	}

err: //YIIP,000,F> sprintf(rbuf, "<%s,%s,F>\r\n");
	sprintf(rbuf, "<YIIP,000,F>\r\n");
	return 0;
}

int cmd_sn(char *buf, char *rbuf)
{

	char *p = NULL;
	char i;

	p = strchr(buf, ',');
	if (NULL == p)
	{
		goto err;
		// return sprintf(rbuf, "<%s>\r\n",m_defpam_t.baseinfo.qz);
	}
	else
	{
		char devtype[32] = {0};
		char id_s[64] = {0};
		char qz_s[64] = {0};
		char sn_s[128] = {0};

		int ret = sscanf(p + 1, "%[^,],%[^,\r\n],%[^,\r\n]", devtype, id_s, sn_s);
		if (ret == 2) //设置
		{
			cout << " devtype " << devtype << " " << id_s << " " << sn_s << endl;

			if (strlen(devtype) != 4)
				goto err;
			if (memcmp(devtype, "YSRP", 4))
				goto err;

			if (strlen(id_s) != 3)
				goto err;
			if (atoi(id_s) != m_defpam_t.baseinfo.id)
				goto err;
			memcpy(m_defpam_t.baseinfo.sn, sn_s, strlen(sn_s));
			ISysConfig configtemp;
			configtemp.Sys_SNSet(m_defpam_t.baseinfo.sn);
			//savepam();
			return sprintf(rbuf, "<SN,%s,%03d,T>\r\n", m_defpam_t.baseinfo.devtype, m_defpam_t.baseinfo.id);
		}
		else //读取
		{
			return sprintf(rbuf, "<SN,%s>\r\n", m_defpam_t.baseinfo.sn);
		}
	}

err:
	return sprintf(rbuf, "<SN,F>\r\n");
}
void systemcommand(char *cmd, char *retd)
{
	FILE *fp;
	char path[512];
	uint16_t pos = 0, length = 0;
	// 打开命令 "ls -l" 的输出
	//printf("%s\n", cmd);
	fp = popen(cmd, "r");
	if (fp == NULL)
	{
		printf("Failed to run command\n");
		return;
		//exit(1);
	}
	// 读取命令的输出
	while (fgets(path, sizeof(path) - 1, fp) != NULL)
	{
		memcpy(&retd[pos], path, sizeof(path));
		pos += strlen(path);
		//printf("retd=%s pos =%d\n", retd, pos);
	}

	// 关闭文件指针
	pclose(fp);
}
// 自定义的strstr函数实现
int strstr_custom(char *haystack, char *needle)
{
	if (needle == NULL || haystack == NULL)
	{
		return -1; // 非法输入处理
	}

	if (*needle == '\0')
	{
		return 0; // 空子串被视为在所有位置匹配
	}

	int haystack_len = strlen(haystack);
	int needle_len = strlen(needle);

	// 遍历母串
	for (int i = 0; i <= haystack_len - needle_len; i++)
	{
		int j;
		// 尝试匹配子串
		for (j = 0; j < needle_len; j++)
		{
			if (haystack[i + j] != needle[j])
			{
				break; // 找到一个不匹配的字符就跳出内层循环
			}
		}
		// 如果j等于needle_len，说明完全匹配
		if (j == needle_len)
		{
			return i; // 返回子串在母串中的起始位置
		}
	}

	return -1; // 未找到子串
}
int cmd_Get4Ginfo(char *buf, char *rbuf)
{

	char imei[64] = {0};
	char ccid[64] = {0};
	char csq[20] = {0};
	char inet_addr[64] = {0};
	char mask[64] = {0};
	struct ifaddrs *ifaddr, *ifa;

	memset(atrcebuf, 0x00, sizeof(atrcebuf));
	systemcommand("serial_atcmd AT+CIMI", atrcebuf);
	if (atrcebuf != NULL)
	{
		sscanf(atrcebuf, "%s", imei);
		//printf("imei=%s\n", imei);
	}
	memset(atrcebuf, 0x00, sizeof(atrcebuf));
	systemcommand("serial_atcmd AT+CICCID", atrcebuf);
	if (atrcebuf != NULL)
	{
		sscanf(atrcebuf, "\n+ICCID: %s\n", ccid);
		//printf("ICCID=%s\n", ccid);
	}
	memset(atrcebuf, 0x00, sizeof(atrcebuf));
	systemcommand("serial_atcmd AT+CSQ", atrcebuf);
	if (atrcebuf != NULL)
	{
		sscanf(atrcebuf, "\n+CSQ: %s,99\n", csq);
		//printf("csq=%s\n", csq);
	}
	memset(atrcebuf, 0x00, sizeof(atrcebuf));
	systemcommand("ifconfig ccinet0", atrcebuf);
	if (atrcebuf != NULL)
	{
		//printf("atrcebuf=%s\n", atrcebuf);
		int pos = strstr_custom(atrcebuf, "inet addr:");
		if (pos != 1)
		{
			memcpy(inet_addr, &atrcebuf[pos + 10], 15);
		}
		pos = strstr_custom(atrcebuf, "Mask:");
		if (pos != 1)
		{
			memcpy(mask, &atrcebuf[pos + 5], 13);
		}
	}

	return sprintf(rbuf, "<G4INFO,imei,%s,ccid,%s,csq,%s,inetaddr,%s,mask,%s>\r\n",
				   imei, ccid, csq, inet_addr, mask);
}
int cmd_svip(char *buf, char *rbuf)
{
	return sprintf(rbuf, "<SVIP,1,%s,%d>\r\n",
				   m_defpam_t.m_tcp_link[0].svip, m_defpam_t.m_tcp_link[0].port);
}