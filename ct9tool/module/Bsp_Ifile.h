#ifndef __BSP_IFILE_H__
#define __BSP_IFILE_H__
#include "Bsp_head.h"

#define FILE_NAME_MAX_LEN 32
#define FILE_DOWNLOAD_TIMEOUT 5

#define SYS_BOOT_FIFO_IN "bootfifo_in"
#define SYS_BOOT_FIFO_OUT "bootfifo_out"
#define UPDATE_FILE_MAX_SIZE (1024 * 1024 * 128)
class Bsp_Ifile : public CSuperTimer
{
private:
    uint8_t m_sys_boot_config;
    uint16_t m_timeout;
    uint32_t m_uiUpdatePos;
    uint32_t m_Size;
    uint8_t m_filename[FILE_NAME_MAX_LEN];
    FILE *m_fh;
    bool refresh_fifo(void);
    void feed_sys_boot(void);
    char m_upload_file[40];
    FILE *m_upload_file_fd;
    uint32_t m_uploadfile_size;
    char m_app_dir[40]; //
    char log_dir[50];
    FILE *mFileHandle;
    pthread_mutex_t m_lock;
    pthread_mutex_t m_QXfilelock;

public:
    Bsp_Ifile();
    ~Bsp_Ifile();

    char log_file1[100];
    char log_file2[100];
    uint16_t m_file1_year;
    uint16_t m_file1_month;
    uint16_t m_file1_day;
    uint16_t m_file2_year;
    uint16_t m_file2_month;
    uint16_t m_file2_day;
    uint8_t m_devnet_config;
    int32 DownloadName(uint8_t *pData);
    int32 DownloadFileData(uint32_t pos, uint8_t *pData, uint32_t len);
    uint32_t no_exist_to_create(uint8_t *name);
    uint32_t timeout_remove(uint8_t *name);
    void DownloadUpdateFileEnd(void);
    void update_reset_app(void);
    void reset_sys(void);
    void reset_app(void);
    void ifconfig_set(void); //配置本地网络
    void get_sys_boot_ver(uint8_t *ver, uint16_t len);
    void get_linux_ver(uint8_t *ver, uint16_t len);
    bool get_netmac(uint8_t *mac, uint16_t len);
    void Init(void);

    bool get_file_info(uint8_t *file, uint32_t *f_size);
    bool get_file_dat(uint8_t *dat);

    void update_log_file(void);
    void update_file_num(void);
    bool update_file_check(uint8_t *file, uint32_t *f_size, char *dir);
    virtual void TimerEvent(uint32_t ulTimeNum);

    bool isFolderExist(char *folder);
    int32_t createDirectory(char *directoryPath);
    int createFile(char *dir_name);
    void update_scan_file(void);
    void RecodeInit(char *dir1, char *dir2);
    void QxWrite(char *buf);
    int ReadFileQXData(char *startdate, char *enddate, char *data, int *len);
    void DcpWrite(char *buf);
    int ReadFileDCPData(char *data);
    void log_add(string dir, int level, string info);
    static struct tm getCurrentTime(void); //获取当前时间
};

#endif