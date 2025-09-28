
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <sys/ipc.h>
#include <sys/vfs.h>

#include <sys/signal.h>
#include <sys/msg.h>

#include <errno.h>
#include <string.h>
#include <time.h>
#include <getopt.h>
#include <ctype.h>
#include <sys/shm.h>
#include <signal.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <dirent.h>
#include <pthread.h>   //
#include <semaphore.h> //
#include <sys/sem.h>   //
#include <math.h>	   //
#include <sys/io.h>

#include <time.h>
#include <unistd.h>

#include "sys_init.h"

#include <iostream>
#include "../CWin/driver.h"
#include <sys/times.h>
#include <linux/i2c-dev.h>

s_defpam_t m_defpam_t;
s_tmpdata_t m_tmpdata_t;

char szPath[128];

void print_def()
{
	printf(" baseinfo:sn %s id %03d qz %s type %s\n", m_defpam_t.baseinfo.sn, m_defpam_t.baseinfo.id, m_defpam_t.baseinfo.qz, m_defpam_t.baseinfo.devtype);

	int linkno = 0;
	cout << " svip 0 " << m_defpam_t.m_tcp_link[linkno].svip << " " << m_defpam_t.m_tcp_link[linkno].port << endl;
	linkno = 1;
	cout << " svip  1" << m_defpam_t.m_tcp_link[linkno].svip << " " << m_defpam_t.m_tcp_link[linkno].port << endl;

	cout << "querry api " << m_defpam_t.m_update_sv.querryapi << endl;
	cout << "update api " << m_defpam_t.m_update_sv.updateapi << endl;
}
void creatpam(void)
{

	memset(&m_defpam_t, 0, sizeof(s_defpam_t));
	strcpy(m_defpam_t.baseinfo.sn, "dg00000000");
	strcpy(m_defpam_t.baseinfo.qz, "10000");
	strcpy(m_defpam_t.baseinfo.devtype, "YSRP");

	m_defpam_t.baseinfo.id = 1;

	strcpy(m_defpam_t.eth0_info.ip, "192.168.0.123");
	strcpy(m_defpam_t.eth0_info.route, "192.168.0.1");

	{
		int linkno = 0;
		sprintf(m_defpam_t.m_tcp_link[linkno].svip, "192.168.8.200"); //192.168.137.123
		m_defpam_t.m_tcp_link[linkno].port = 10097;					  //10097
		m_defpam_t.m_tcp_link[linkno].valid = 1;

		linkno = 1;
		sprintf(m_defpam_t.m_tcp_link[linkno].svip, "0.0.0.0");
		m_defpam_t.m_tcp_link[linkno].port = 0;
		m_defpam_t.m_tcp_link[linkno].valid = 0;
	}

	m_defpam_t.m_gps_info.lon = 0;
	m_defpam_t.m_gps_info.lat = 0;
	m_defpam_t.m_gps_info.alt = 0;

	//	int freq_index=0;
	for (int freq_index = 0; freq_index < MAX_WORK_FREQ_POINT; freq_index++)
		m_defpam_t.m_receiver_info.m_freq_point[freq_index].freq = 401131000 + freq_index * 1000;

	for (int freq_index = 0; freq_index < MAX_WORK_FREQ_POINT; freq_index++)
		m_defpam_t.m_receiver_info.m_switch_info[freq_index].afc = 0;

	m_defpam_t.m_receiver_info.numchannel = 8;

	//m_defpam_t.m_switch_info.afc=0;
	m_defpam_t.m_freq_scaner_info.scan = 0;
	m_defpam_t.m_freq_scaner_info.scan_mode.mode = 0;
	m_defpam_t.m_freq_scaner_info.scan_mode.bandwidth = 0;

	// m_defpam_t.m_reciever_info.bandwidth=0;
	// m_defpam_t.m_reciever_info.numchannel=1;

	{
		sprintf(m_defpam_t.m_update_sv.querryapi, "http://iot-api.duogeetech.com/firmware");
		sprintf(m_defpam_t.m_update_sv.updateapi, "http://iot-api.duogeetech.com");
	}
}
void savepam(void)
{
	FILE *fp;
	fp = fopen(szPath, "w+b");
	if (fp == NULL)
	{
		return;
	}

	fwrite(&m_defpam_t, sizeof(s_defpam_t), 1, fp);
	fclose(fp);
	sync();
}
void readpam()
{

	memset(&m_defpam_t, 0, sizeof(s_defpam_t));
	FILE *fp;
	printf("AAAAszpath:%s\n", szPath);
	fp = fopen(szPath, "r+b");
	if (fp == NULL)
	{
		return;
	}

	fread(&m_defpam_t, sizeof(s_defpam_t), 1, fp);
	fclose(fp);
}
void paminit()
{

	ReadSystemConfigPara();
	/*
	memset(szPath, 0x00, sizeof(szPath));
	int ret = readlink("/proc/self/exe", szPath, sizeof(szPath) - 1);
	printf("ret:%d,path %s\n", ret, szPath);

	char *ptr, c = '/';
	ptr = strrchr(szPath, c);
	if (ptr)
	{
		memset(ptr + 1, 0, 20);
		strcat(ptr + 1, pamfile);
	}
	else
	{
		//	printf("pamfile is not exist:%s?creat..\n",pamfile);
		exit(0);
	}

	if (access(szPath, F_OK) == 0)
	{
		printf("pamfile is exist:%s\n", szPath);
		//readpam();
	}
	else
	{
		printf("pamfile is not exist:%s?creat..\n", szPath);
		//creatpam();
		//savepam();
	}

	print_def();*/
}
void tempdatainit()
{
	memset(&m_tmpdata_t, 0, sizeof(s_tmpdata_t));

	m_tmpdata_t.misc_t.free_space_M = 0;
	m_tmpdata_t.misc_t.total_space_M = 0;

	m_tmpdata_t.misc_t.g4_rssi = 0;
	sprintf(m_tmpdata_t.misc_t.imei, "000000000000000");
	sprintf(m_tmpdata_t.misc_t.ccid, "00000000000000000000");
	m_tmpdata_t.misc_t.gps_pos_ok = false;
	m_tmpdata_t.misc_t.lon = 0;
	m_tmpdata_t.misc_t.lat = 0;

	m_tmpdata_t.misc_t.nettype = NETTYPE_RJ45;
	m_tmpdata_t.misc_t.get_imei_ok = false;

	m_tmpdata_t.misc_t.eth_getip_ok = false;
	snprintf(m_tmpdata_t.m_receive_state_t.hex_data, 32, "NO RECEIVER DATA IN");

	m_tmpdata_t.misc_t.inner_temp = 30;

	m_tmpdata_t.m_ex_cmd_t.sender.fill = false;
	m_tmpdata_t.m_ex_cmd_t.acker.fill = false;
}

void mymkdir(char *path)
{
	char cmd[256];
	memset(cmd, 0, 256);
	sprintf(cmd, "mkdir -p %s", path);
	printf("%s\n", cmd);
	system(cmd);
}

void sysinit(void)
{
	// ISysConfig configtmp;
	// long int tmp[10]={404510000,404510000,404510000,404510000,404510000,404510000,404510000,404510000};
	// configtmp.Sys_R_FREQSet(tmp);

	paminit();
	//tempdatainit();
	//mymkdir(LOG_DIR);
	//mymkdir(LOG_DIR);
	//mymkdir(DATA_DIR);
	//mymkdir(DATA_RECORD_DIR);
	//mymkdir(DATA_RECEIVER_DIR);
	//printf("%s(%d).........\r\n", __func__, __LINE__);

	//pthread_t thread_id;
	//int ret;

	//g_Bsp_Ifile.RecodeInit(DATA_DIR1, DATA_DIR2);
}
void ReadSystemConfigPara(void)
{
	m_defpam_t.m_datasend_mode.pcdateonoff = 1;
	m_defpam_t.m_datasend_mode.scanafchexmode = 0;
	ISysConfig configtmp;
	configtmp.Sys_IDGet(&m_defpam_t.baseinfo.id);
	configtmp.Sys_DevTypeGet(m_defpam_t.baseinfo.devtype);
	configtmp.Sys_QZGet(m_defpam_t.baseinfo.qz);
	configtmp.Sys_SNGet(m_defpam_t.baseinfo.sn);
	configtmp.Sys_ServerIPGet(m_defpam_t.m_tcp_link[0].svip);
	configtmp.Sys_ServerPortGet(&m_defpam_t.m_tcp_link[0].port);
	configtmp.Sys_DCPADDRNOGet(&m_defpam_t.baseinfo.DCPCODE);
}
//读取主板电压ADC
int get_adc_voltage(int *voltage)
{
	int fd = -1;
	int ret = -1;
	char buf[128] = {0};

	fd = open("/sys/kernel/debug/pm800_adc", O_RDONLY);
	if (fd < 0)
	{
		printf("open file error.\n");
		return 1;
	}
	ret = read(fd, buf, sizeof(buf));
	if (ret < 0)
	{
		printf("read file error.\n");
		close(fd);
		return 1;
	}
	*voltage = atoi(buf) * 1.79;
	printf("voltage=%d\n", *voltage);
	close(fd);
	return 0;
}

int get_I2C_Temperature(int *Temperature)
{
	int file;
	char buf[2];
	if ((file = open("/dev/i2c-0", O_RDWR)) < 0)
	{
		perror("Failed to open the i2c bus");
		//exit(1);
	}

	if (ioctl(file, I2C_SLAVE, 0x48) < 0)
	{
		perror("Failed to acquire bus access and/or talk to slave.");
		//exit(1);
	}

	// 读取温度寄存器（假设配置为12位模式）
	buf[0] = 0x00; // 寄存器地址
	if (write(file, buf, 1) != 1)
	{
		perror("Failed to write to the i2c bus");
		//exit(1);
	}

	if (read(file, buf, 2) != 2)
	{
		perror("Failed to read from the i2c bus");
		//exit(1);
	}
	// 计算温度（假设是12位分辨率）
	int temp = (buf[0] << 8) | buf[1];
	temp >>= 4;					   // 去除低4位
	float celsius = temp * 0.0625; // 转换为摄氏度

	printf("Temperature: %.2f C\n", celsius);

	close(file);
	return 0;
}