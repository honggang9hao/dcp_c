
#pragma once

typedef struct
{

	const char *name;
	int (*action)(char *buf, char *rbuf);

} bcm_control_t;

int getSeparator(char *rcvdata);
int rec_pkt_deal(char *data, char *rbuf);
int check_digit(char *p, int len);
int check_data(int year, int month, int date);

int cmd_di(char *buf, char *rbuf);
int cmd_qz(char *buf, char *rbuf);
void str2STR(char *buf, int len);

int cmd_id(char *buf, char *rbuf);
int cmd_sn(char *buf, char *rbuf);
int cmd_setnet(char *buf, char *rbuf);
int cmd_freq(char *buf, char *rbuf);
int cmd_long(char *buf, char *rbuf);
int cmd_lat(char *buf, char *rbuf);
int cmd_alt(char *buf, char *rbuf);
int cmd_ss(char *buf, char *rbuf);
int cmd_stat(char *buf, char *rbuf);
int cmd_autocheck(char *buf, char *rbuf);
int cmd_help(char *buf, char *rbuf);
int cmd_reset(char *buf, char *rbuf);
int cmd_readdata(char *buf, char *rbuf);
int cmd_fixedlength(char *buf, char *rbuf);
int cmd_switchafc(char *buf, char *rbuf);
int cmd_switchscan(char *buf, char *rbuf);
int cmd_numchannel(char *buf, char *rbuf);
int cmd_bandwidth(char *buf, char *rbuf);
int cmd_datetime(char *buf, char *rbuf);
int cmd_power(char *buf, char *rbuf);
int cmd_restore(char *buf, char *rbuf);
int cmd_ipmode(char *buf, char *rbuf);
int cmd_ip(char *buf, char *rbuf);
int cmd_route(char *buf, char *rbuf);

int cmd_svip(char *buf, char *rbuf);
int cmd_svport(char *buf, char *rbuf);

int set_datetime_num(char *buf, char *rbuf);
int show_datetime(char *rbuf);

int cmd_sonde_num(char *buf, char *rbuf);
int cmd_sonde_freq(char *buf, char *rbuf);
int cmd_sonde_workmode(char *buf, char *rbuf);
int cmd_sonde_timeslot(char *buf, char *rbuf);
int cmd_sonde_transpower(char *buf, char *rbuf);
int cmd_sonde_ratio(char *buf, char *rbuf);
int cmd_sonde_baud(char *buf, char *rbuf);

int cmd_setstate(char *buf, char *rbuf);
int cmd_setdateonoff(char *buf, char *rbuf);
int cmd_setscanafchex(char *buf, char *rbuf);
int cmd_QXdown(char *buf, char *rbuf);
int cmd_Get4Ginfo(char *buf, char *rbuf);
void systemcommand(char *cmd, char *retd);
int cmd_svip(char *buf, char *rbuf);
#if 0

int set_lat_info( char *buf, char *rbuf);
int cmd_lat( char *buf, char *rbuf);

int set_long_info( char *buf, char *rbuf);
int cmd_long( char *buf, char *rbuf);


int cmd_datetime(char *buf, char *rbuf);

#endif
