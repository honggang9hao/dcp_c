#include "Bsp_Ifile.h"

#include "../frame/ISysConfig.h"
#include "../frame/sys_init.h"

Bsp_Ifile::Bsp_Ifile()
{
    m_uiUpdatePos = 0;
    m_Size = 0;
    m_fh = nullptr;
    m_timeout = 0;
    m_sys_boot_config = 0;
    m_devnet_config = 0;
    memset(m_upload_file, 0, sizeof(m_upload_file));
    m_upload_file_fd = nullptr;
    m_uploadfile_size = 0;

    pthread_mutex_init(&m_lock, NULL);
    pthread_mutex_init(&m_QXfilelock, NULL);
}
Bsp_Ifile::~Bsp_Ifile()
{
}
/**************************************************************************
 函 数 名：	feed_sys_boot
 功能描述：	
 入口参数：	无
 出口参数：	无
**************************************************************************/
void Bsp_Ifile::feed_sys_boot(void)
{
    char tmp_rec[50] = {0};
    int fd, res_len = 0;
    fd = open(SYS_BOOT_FIFO_IN, O_WRONLY);
    char *p_str = (char *)"feed_watchdog";
    res_len = write(fd, p_str, strlen(p_str)); //阻塞交互
    close(fd);
    fd = open(SYS_BOOT_FIFO_OUT, O_RDONLY);
    res_len = read(fd, tmp_rec, 50);
    close(fd);
}
/**************************************************************************
 函 数 名：	Init
 功能描述：	
 入口参数：	无
 出口参数：	无
**************************************************************************/
bool Bsp_Ifile::refresh_fifo(void)
{
    if (m_sys_boot_config)
    {
        char tmp_rec[50] = {0};
        int fd = open(SYS_BOOT_FIFO_OUT, O_RDONLY | O_NONBLOCK); //刷新管道
        int res_len = read(fd, tmp_rec, 50);
        close(fd);

        res_len = 0;
        fd = open(SYS_BOOT_FIFO_IN, O_WRONLY);
        char *p_str = (char *)"boot_config";
        res_len = write(fd, p_str, strlen(p_str)); //阻塞交互
        close(fd);
        fd = open(SYS_BOOT_FIFO_OUT, O_RDONLY);
        res_len = read(fd, tmp_rec, 50);
        close(fd);
        log_info("get boot_config = %s", tmp_rec);
        if (res_len < 50 && res_len > 0)
        {
            if (memcmp(tmp_rec, "successful\r\n", sizeof("successful\r\n")) == 0)
                return true;
        }
    }
    return false;
}
/**************************************************************************
 函 数 名：	Init
 功能描述：	
 入口参数：	无
 出口参数：	无
**************************************************************************/
void Bsp_Ifile::Init(void)
{
    if (refresh_fifo() == true)
    {
        // SetTimer(10,300,this);//3秒一次 应用喂狗，否则应用重启
    }
}
/**************************************************************************
 函 数 名：	no_exist_to_create
 功能描述：	
 入口参数：	无
 出口参数：	0=>成功, 其它=>出错
**************************************************************************/
uint32_t Bsp_Ifile::timeout_remove(uint8_t *name)
{
    FILE *fp;
    char buffer[100] = {0};
    snprintf(buffer, 100, "rm ./tmp_download/%s", name);
    fp = popen((const char *)buffer, "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
        log_err("delete %s fal", name);
    else
        log_info("delete %s suc", name);
    pclose(fp);
}
/**************************************************************************
 函 数 名：	no_exist_to_create
 功能描述：	
 入口参数：	无
 出口参数：	0=>成功, 其它=>出错
**************************************************************************/
uint32_t Bsp_Ifile::no_exist_to_create(uint8_t *name)
{
    FILE *fp;
    char buffer[100] = {0};
    fp = popen("ls | grep tmp_download", "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        pclose(fp);
        log_info("dir tmp_download exist");
    }
    else
    {
        pclose(fp);
        log_info("dir tmp_download no exist; create tmp_download");
        fp = popen("mkdir tmp_download", "r");
        pclose(fp);
    }
    snprintf(buffer, 100, "./tmp_download/%s", name);
    m_fh = fopen(buffer, "w+");
    SetTimer(0, 100, this); //5s timeout close fh;
    return 0;
}
/**************************************************************************
 函 数 名：	DownloadName
 功能描述：	
 入口参数：	无
 出口参数：	0=>成功, 其它=>出错
**************************************************************************/
int32 Bsp_Ifile::DownloadName(uint8_t *pData)
{
    if (*(u32 *)(pData) > UPDATE_FILE_MAX_SIZE)
        return -1;            //长度超出范围
    m_uiUpdatePos = 0;        //升级文件传送偏移初始化(前4个字节为合法字)
    m_Size = *(u32 *)(pData); //升级文件长度
    uint16_t name_len = strlen((const char *)(pData + 4)) + 1;
    if (name_len > FILE_NAME_MAX_LEN)
    {
        log_err("file name max len over; max = %d", FILE_NAME_MAX_LEN);
        return 1;
    }

    memcpy(m_filename, pData + 4, name_len);
    log_info("file name = %s", m_filename);
    uint32_t ret = no_exist_to_create(m_filename);
    return ret;
}
/**************************************************************************
 函 数 名：	DownloadUpdateFileEnd
 功能描述：	
 入口参数：	无
 出口参数：	0=>成功, 其它=>出错
**************************************************************************/
void Bsp_Ifile::DownloadUpdateFileEnd(void)
{
    log_info("DownloadUpdateFileEnd suc");
    fclose(m_fh);
    m_fh = nullptr;
    KillTimer(this, 0);
    m_timeout = 0;
    FILE *fp;
    fp = popen("sync", "r");
    pclose(fp);
}
/**************************************************************************
 函 数 名：	DownloadFileData
 功能描述：	
 入口参数：	无
 出口参数：	0=>成功, 其它=>出错
**************************************************************************/
int32 Bsp_Ifile::DownloadFileData(uint32_t pos, uint8_t *pData, uint32_t len)
{
    m_timeout = 0;
    if (pos < m_uiUpdatePos) //重复包返回成功
        return 0;
    else if (pos == m_uiUpdatePos)
    {
        if ((m_uiUpdatePos + len) > UPDATE_FILE_MAX_SIZE)
            return -1; //升级文件过大
        if (m_fh == nullptr)
            return -1;

        if (fwrite(pData, 1, len, m_fh) == len)
        {
            m_uiUpdatePos += len;
            if (m_uiUpdatePos == m_Size)
            {
                DownloadUpdateFileEnd();
                return 1;
            }
            return 0;
        }
    }
    return -2; //长度校验失败
}
/**************************************************************************
 函 数 名：	get_netmac
 功能描述：	
 入口参数：	无
 出口参数：	
**************************************************************************/

bool Bsp_Ifile::get_netmac(uint8_t *mac, uint16_t len)
{
    // if (!m_sys_boot_config)
    // {
    //     memset(mac,0xff,len);
    //     return false;
    // }
    FILE *fp;
    char *cmd_str = (char *)"cat /sys/class/net/eth0/address";
    char buffer[100] = {0};
    fp = popen(cmd_str, "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        if (len == 6)
        {
            sscanf(buffer, "%x:%x:%x:%x:%x:%x", &mac[0], &mac[1], &mac[2],
                   &mac[3], &mac[4], &mac[5]);
        }
        //printf("AAAAAAA-----mac is ok \n");
        return true;
    }
    else
    {
        //printf("AAAAAAA-----mac is fail\n");
        memset(mac, 0xff, len);
        return false;
    }
}
/**************************************************************************
 函 数 名：	get_linux_ver
 功能描述：	获取linux固件版本号
 入口参数：	无
 出口参数：	
**************************************************************************/
void Bsp_Ifile::get_linux_ver(uint8_t *ver, uint16_t len)
{
    if (!m_sys_boot_config)
    {
        memset(ver, 0, len);
        return;
    }
    int res_len = 0;
    int fd = open(SYS_BOOT_FIFO_IN, O_WRONLY);
    char *p_str = (char *)"linux_version";
    char tmp_rec[50] = {0};
    res_len = write(fd, p_str, strlen(p_str)); //阻塞交互
    close(fd);
    fd = open(SYS_BOOT_FIFO_OUT, O_RDONLY);
    res_len = read(fd, tmp_rec, 50);
    close(fd);
    log_info("get_linux_ver = %s", tmp_rec);
    if (res_len > len)
        memset(ver, 0, len);
    else
        memcpy(ver, tmp_rec, res_len);
}

/**************************************************************************
 函 数 名：	get_sys_boot_ver
 功能描述：	
 入口参数：	无
 出口参数：	
**************************************************************************/

void Bsp_Ifile::get_sys_boot_ver(uint8_t *ver, uint16_t len)
{
    FILE *fp;
    uint32_t tmp_app = 0;
    char buffer[100] = {0};
    fp = popen("ps aux | grep sys_boot | grep -v grep | wc -l", "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        pclose(fp);
        sscanf(buffer, "%d", &tmp_app);
        if (tmp_app > 0)
        {
            int res_len = 0;
            int fd = open(SYS_BOOT_FIFO_IN, O_WRONLY);
            char *p_str = (char *)"boot_version";
            char tmp_rec[50] = {0};
            res_len = write(fd, p_str, strlen(p_str)); //阻塞交互
            close(fd);
            fd = open(SYS_BOOT_FIFO_OUT, O_RDONLY);
            res_len = read(fd, tmp_rec, 50);
            close(fd);
            log_info("get_sys_boot_ver = %s", tmp_rec);
            if (res_len > len)
                memset(ver, 0, len);
            else
            {
                m_sys_boot_config = 1;
                memcpy(ver, tmp_rec, res_len);
            }
        }
        else
        {
            memset(ver, 0, len);
            log_err("get_sys_boot_ver fal");
        }
    }
    else
    {
        pclose(fp);
        memset(ver, 0, len);
        log_err("get_sys_boot_ver fal");
    }
}
/**************************************************************************
 函 数 名：	update_reset_app
 功能描述：	
 入口参数：	无
 出口参数：	
**************************************************************************/
void Bsp_Ifile::update_reset_app(void)
{
    if (!m_sys_boot_config)
        return;
    int res_len = 0;
    int fd = open(SYS_BOOT_FIFO_IN, O_WRONLY);
    char *p_str = (char *)"file_update";
    char tmp_rec[50] = {0};
    res_len = write(fd, p_str, strlen(p_str)); //阻塞交互
    close(fd);
    fd = open(SYS_BOOT_FIFO_OUT, O_RDONLY);
    res_len = read(fd, tmp_rec, 50);
    close(fd);
    log_info("update_reset_app = %s", tmp_rec);
}
/**************************************************************************
 函 数 名：	reset_sys
 功能描述：	
 入口参数：	无
 出口参数：	
**************************************************************************/
void Bsp_Ifile::reset_sys(void)
{
    if (!m_sys_boot_config)
        return;
    int res_len = 0;
    int fd = open(SYS_BOOT_FIFO_IN, O_WRONLY);
    char *p_str = (char *)"sys_restart";
    char tmp_rec[50] = {0};
    res_len = write(fd, p_str, strlen(p_str)); //阻塞交互
    close(fd);
    fd = open(SYS_BOOT_FIFO_OUT, O_RDONLY);
    res_len = read(fd, tmp_rec, 50);
    close(fd);
    log_info("reset_sys = %s", tmp_rec);
}
/**************************************************************************
 函 数 名：	reset_app
 功能描述：	
 入口参数：	无
 出口参数：	
**************************************************************************/
void Bsp_Ifile::reset_app(void)
{
    if (!m_sys_boot_config)
        return;
    int res_len = 0;
    int fd = open(SYS_BOOT_FIFO_IN, O_WRONLY);
    char *p_str = (char *)"app_restart";
    char tmp_rec[50] = {0};
    res_len = write(fd, p_str, strlen(p_str)); //阻塞交互
    close(fd);
    fd = open(SYS_BOOT_FIFO_OUT, O_RDONLY);
    res_len = read(fd, tmp_rec, 50);
    close(fd);
    log_info("reset_app = %s", tmp_rec);
}
/**************************************************************************
 函 数 名：	ifconfig_set
 功能描述：	
 入口参数：	无
 出口参数：	
**************************************************************************/
void Bsp_Ifile::ifconfig_set(void)
{
    char buffer[100] = {0};
    /*
#if ((defined DBG_APP) && (DBG_APP == __ON__))
    m_devnet_config = 1;
#endif
    if (!m_sys_boot_config)
        return;

    system("ifconfig eth0 up");
    system("ifconfig eth1 up");

    FILE *fp;
    char buffer[100] = {0};
    char *tmp_eth_up = nullptr;
    char *tmp_eth_down = nullptr;
    //网卡一打开，则使用网卡一，反之使用网卡0
    fp = popen("cat /sys/class/net/eth0/operstate", "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        log_dbg("cat eth0 :  %s", buffer);
        if (strstr(buffer, "up") != nullptr)
        {
            tmp_eth_up = (char *)"eth0";
            tmp_eth_down = (char *)"eth1";
        }
    }
    pclose(fp);
    fp = popen("cat /sys/class/net/eth1/operstate", "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        log_dbg("cat eth1 :  %s", buffer);
        if (strstr(buffer, "up") != nullptr)
        {
            tmp_eth_up = (char *)"eth1";
            tmp_eth_down = (char *)"eth0";
        }
    }
    pclose(fp);
    if (tmp_eth_up == nullptr && tmp_eth_down == nullptr)
    {
        SetTimer(1, 200, this); //1s 后重新检测配置
        return;
    }

    ISysConfig tmp_ISysConfig;
    char local_ip[50] = {0};
    char local_gw[50] = {0};
    char local_sub[50] = {0};
    if (tmp_ISysConfig.Sys_LocalIPGet(local_ip))
    {
        log_err("Sys_LocalIPGet fal");
        memcpy(local_ip, "192.168.6.111", sizeof("192.168.6.111"));
    }

    if (tmp_ISysConfig.Sys_LocalGatewayGet(local_gw))
    {
        log_err("Sys_LocalGatewayGet fal");
        memcpy(local_gw, "192.168.6.1", sizeof("192.168.6.1"));
    }

    if (tmp_ISysConfig.Sys_LocalSubGet(local_sub))
    {
        log_err("Sys_LocalGatewayGet fal");
        memcpy(local_sub, "255.255.255.0", sizeof("255.255.255.0"));
    }
    snprintf(buffer, 100, "ifconfig %s down", tmp_eth_down);
    if (system(buffer) < 0)
        log_err("ifconfig %s down fal", tmp_eth_down);
    else
        log_info("ifconfig %s down suc", tmp_eth_down);
    //设置IP地址
    snprintf(buffer, 100, "ifconfig %s %s netmask %s up", tmp_eth_up, local_ip, local_sub);
    if (system(buffer) < 0)
        log_err("set %s local_ip = %s netmask %s fal", tmp_eth_up, local_ip, local_sub);
    else
        log_info("set %s local_ip = %s netmask %s suc", tmp_eth_up, local_ip, local_sub);

    //设置网关
    snprintf(buffer, 100, "route add default gw %s", local_gw);
    if (system(buffer) < 0)
        log_err("route add default gw = %s fal", local_gw);
    else
        log_info("route add default gw = %s suc", local_gw);
        */
    //添加广播路由主机
    snprintf(buffer, 100, "route add -host 255.255.255.255 dev eth0");
    if (system(buffer) < 0)
        log_err("route add -host 255.255.255.255 dev eth0 fal");
    else
        log_info("route add -host 255.255.255.255 dev eth0 suc");

    snprintf(buffer, 100, "route add -host 255.255.255.255 dev eth1");
    if (system(buffer) < 0)
        log_err("route add -host 255.255.255.255 dev eth1 fal");
    else
        log_info("route add -host 255.255.255.255 dev eth1 suc");
    // m_devnet_config = 1;
}

/**************************************************************************
 函 数 名：	update_file_check
 功能描述：	搜索文件路径
 入口参数：	
 出口参数：	
**************************************************************************/
bool Bsp_Ifile::update_file_check(uint8_t *file, uint32_t *f_size, char *dir)
{
    /*
    FILE *fp;
    char buffer[100] = {0};
    snprintf(buffer, 100, "ls -l %s%s | awk '{print $5}'", dir, file);
    fp = popen(buffer, "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        if (strlen((const char *)buffer) > 0)
        {
            sscanf(buffer, "%u", f_size);
            snprintf(m_upload_file, sizeof(m_upload_file), "%s%s", dir, file);
        }
    }
    pclose(fp);
    if (*f_size != 0)
    {

        snprintf(buffer, 100, "%stmp_upload/", g_CSystem.m_run_dir);
        if(LOG::OBJ()->isFolderExist(buffer) == false)
            LOG::OBJ()->createDirectory(buffer);
        char tmp_buffer[100] = {0};
        snprintf(tmp_buffer, 100, "cp %s %s%s", m_upload_file, buffer,file);
        system(tmp_buffer);

        snprintf(m_upload_file, 100, "%s%s",buffer,file);
        m_upload_file_fd = fopen(m_upload_file, "rb");
        if (m_upload_file_fd == nullptr)
        {
            log_err("fopen file %s fal", m_upload_file);
            return false;
        }
        m_uploadfile_size = *f_size;
        SetTimer(2, 1000, this); //十秒超时关闭上传文件fd
        log_info("upload file %s%s exist and size = %u Bytes", dir, file, *f_size);
        return true;
    }
    else
        return false;
        */
    return false;
}
/**************************************************************************
 函 数 名：	get_file_info
 功能描述：	获取上传文件信息
 入口参数：	
 出口参数：	
**************************************************************************/
bool Bsp_Ifile::get_file_info(uint8_t *file, uint32_t *f_size)
{
    /*
    if (!m_sys_boot_config)
        return false;
    update_file_num();//更新文件数量文件
    if(update_file_check(file,f_size,g_CSystem.m_app_dir) == true)//寻找路径g_CSystem.m_app_dir
        return true;
    if(update_file_check(file,f_size,g_CSystem.m_sys_dir) == true)//寻找路径g_CSystem.m_sys_dir
        return true;
    char buffer[100] = {0};
    snprintf(buffer,100,"%slog/",g_CSystem.m_app_dir);//寻找路径g_CSystem.m_app_dir/log
    if(update_file_check(file,f_size,buffer) == true)
        return true;
    snprintf(buffer,100,"%slog/",g_CSystem.m_run_dir);//寻找路径g_CSystem.m_run_dir/log
    if(update_file_check(file,f_size,buffer) == true)
        return true;

    log_info("upload file %s no exist", file);
    */
    return false;
}
/**************************************************************************
 函 数 名：	get_file_dat
 功能描述：	获取上传文件数据
 入口参数：	
 出口参数：	
**************************************************************************/
bool Bsp_Ifile::get_file_dat(uint8_t *dat)
{
    /*   if (!m_sys_boot_config)
        return false;
    uint32_t tmp_offset = *(uint32_t*)dat;
    if(m_upload_file_fd == nullptr || m_uploadfile_size == 0)
        return false;
    if(fseek(m_upload_file_fd,tmp_offset,SEEK_SET) != 0)//定位文件指针偏移位置
    {
        log_err("fseek file fal");
        return false;
    }

    SetTimer(2,1000,this);//更新超时定时器
    int len = fread(dat + 8,1,900,m_upload_file_fd);
    if(len > 0)
    {
        *(uint32_t*)(dat+4) = len;
        log_dbg("read file offset = %u,len = %u suc", tmp_offset,len);
        if((tmp_offset + len) == m_uploadfile_size)
        {
            KillTimer(this,2);
            fclose(m_upload_file_fd);
            //删除上传文件
            char tmp_buffer[100] = {0};
            snprintf(tmp_buffer, 100, "rm %s", m_upload_file);
            system(tmp_buffer);

            m_upload_file_fd = nullptr;
            m_uploadfile_size = 0;
            memset(m_upload_file,0,sizeof(m_upload_file));
            log_info("upload file %s suc", m_upload_file);
        }
        return true;
    }*/
    return false;
}
/**************************************************************************
 函 数 名：	update_file_num
 功能描述：	设备emmc 文件数量及名称
 入口参数：	
 出口参数：	
**************************************************************************/
void Bsp_Ifile::update_file_num(void)
{
    /*
    char buffer[150] = {0};
    snprintf(buffer,150,"echo %s exist files > %sfiles.txt",g_CSystem.m_app_dir,g_CSystem.m_app_dir);
    system(buffer);
    snprintf(buffer,150,"ls -l %s | grep rw | awk '{printf \"%%-20s size = %%-10s\\n\", $9,$5}' >> %sfiles.txt",g_CSystem.m_app_dir,g_CSystem.m_app_dir);
    system(buffer);

    snprintf(buffer,150,"echo %slog/ exist files >> %sfiles.txt",g_CSystem.m_app_dir,g_CSystem.m_app_dir);
    system(buffer);
    snprintf(buffer,150,"ls -l %slog/ | grep rw | awk '{printf \"%%-20s size = %%-10s\\n\", $9,$5}' >> %sfiles.txt",g_CSystem.m_app_dir,g_CSystem.m_app_dir);
    system(buffer);

    snprintf(buffer,150,"echo %s exist files >> %sfiles.txt",g_CSystem.m_sys_dir,g_CSystem.m_app_dir);
    system(buffer);
    snprintf(buffer,150,"ls -l %s | grep rw | awk '{printf \"%%-20s size = %%-10s\\n\", $9,$5}' >> %sfiles.txt",g_CSystem.m_sys_dir,g_CSystem.m_app_dir);
    system(buffer);

    snprintf(buffer,150,"echo %slog/ exist files >> %sfiles.txt",g_CSystem.m_run_dir,g_CSystem.m_app_dir);
    system(buffer); 
    snprintf(buffer,150,"ls -l %slog | grep rw | awk '{printf \"%%-20s size = %%-10s\\n\", $9,$5}' >> %sfiles.txt",g_CSystem.m_run_dir,g_CSystem.m_app_dir);
    system(buffer);
    system("sync");
    */
}
/**************************************************************************
 函 数 名：	update_log_file
 功能描述：	更新日志文件，大于30条，删除最早的
 入口参数：	
 出口参数：	
**************************************************************************/
void Bsp_Ifile::update_log_file(void)
{
    if (!m_sys_boot_config)
        return;
    FILE *fp;
    uint32_t f_size = 0;
    char buffer[100] = {0};
    snprintf(buffer, 100, "%slog/", m_app_dir);     //m_app_dir
    if (LOG::OBJ()->isFolderExist(buffer) == false) //没有目录，则创建
    {
        LOG::OBJ()->createDirectory(buffer);
        snprintf(buffer, 100, "cp %slog/*.txt %slog/", m_app_dir, m_app_dir); //m_app_dir
        system(buffer);
        snprintf(buffer, 100, "rm %slog/*.txt", m_app_dir);
        system(buffer);
        return;
    }
    //搜索有几条记录
    snprintf(buffer, 100, "ls %slog/ -lat | grep txt | wc -l", m_app_dir);
    fp = popen(buffer, "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        if (strlen((const char *)buffer) > 0)
        {
            sscanf(buffer, "%u", &f_size);
            if (f_size > 30) //大于30条，则删除最早的
            {
                pclose(fp);
                snprintf(buffer, 100, "ls %slog -lat | grep txt |tail -n 1 | awk '{print $9}'", m_app_dir);
                fp = popen(buffer, "r");
                char tmp_buffer[50] = {0};
                if (fgets(tmp_buffer, sizeof(tmp_buffer), fp) != NULL)
                {
                    snprintf(buffer, 100, "rm %slog/%s", m_app_dir, tmp_buffer);
                    system(buffer);
                }
            }
        }
    }
    pclose(fp);
    // snprintf(buffer, 100, "cp %slog/*.txt %slog/", m_app_dir, m_app_dir);
    //system(buffer);
    //snprintf(buffer, 100, "rm %slog/*.txt", m_app_dir);
    //system(buffer);
    return;
}
/**************************************************************************
 函 数 名：	TimerEvent
 功能描述：	
 入口参数：	ulTimeNum 任务号
 出口参数：	
**************************************************************************/
void Bsp_Ifile::TimerEvent(uint32_t ulTimeNum)
{
    switch (ulTimeNum)
    {
    case 0:
        if (m_timeout++ >= FILE_DOWNLOAD_TIMEOUT && m_fh != nullptr)
        {
            fclose(m_fh);
            m_fh = nullptr;
            KillTimer(this, 0);
            m_timeout = 0;
            timeout_remove(m_filename);
        }
        break;
    case 1: //配置网络
        KillTimer(this, 1);
        ifconfig_set();
        break;
    case 2: //文件上传超时，释放uploadfile_fd
        KillTimer(this, 2);
        if (m_upload_file_fd != nullptr)
        {
            fclose(m_upload_file_fd);
            //删除上传文件
            char tmp_buffer[100] = {0};
            snprintf(tmp_buffer, 100, "rm %s", m_upload_file);
            system(tmp_buffer);
            m_upload_file_fd = nullptr;
            m_uploadfile_size = 0;
            memset(m_upload_file, 0, sizeof(m_upload_file));
        }
        break;
    case 3:

        break;
    case 10:
        feed_sys_boot(); //3s 喂一次狗 时 run_led闪一下
        //g_Bsp_ILed.set_light_flash_mode(SYS_LIGHT_RUN, FEED_RUN_MODE);
        break;

    default:
        break;
    }
}

/**************************************************************************
 函 数 名：	update_scan_file
 功能描述：	创建扫频记录，大于30条，删除最早的
 入口参数：	
 出口参数：	
**************************************************************************/
void Bsp_Ifile::update_scan_file(void)
{

    FILE *fp;
    uint32_t f_size = 0;
    char buffer[100] = {0};
    snprintf(buffer, 100, "%sScan/", m_app_dir);    //m_app_dir
    if (LOG::OBJ()->isFolderExist(buffer) == false) //没有目录，则创建
    {
        LOG::OBJ()->createDirectory(buffer);
        snprintf(buffer, 100, "cp %sScan/*.txt %sScan/", m_app_dir, m_app_dir); //m_app_dir
        system(buffer);
        snprintf(buffer, 100, "rm %sScan/*.txt", m_app_dir);
        system(buffer);
        return;
    }
    //搜索有几条记录
    snprintf(buffer, 100, "ls %sScan/ -lat | grep txt | wc -l", m_app_dir);
    fp = popen(buffer, "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        if (strlen((const char *)buffer) > 0)
        {
            sscanf(buffer, "%u", &f_size);
            if (f_size > 30) //大于30条，则删除最早的
            {
                pclose(fp);
                snprintf(buffer, 100, "ls %slog -lat | grep txt |tail -n 1 | awk '{print $9}'", m_app_dir);
                fp = popen(buffer, "r");
                char tmp_buffer[50] = {0};
                if (fgets(tmp_buffer, sizeof(tmp_buffer), fp) != NULL)
                {
                    snprintf(buffer, 100, "rm %sScan/%s", m_app_dir, tmp_buffer);
                    system(buffer);
                }
            }
        }
    }
    pclose(fp);

    return;
}
bool Bsp_Ifile::isFolderExist(char *folder)
{
    int ret = 0;
    ret = access(folder, 0);
    if (ret == 0)
        ret = true;
    else
        ret = false;
    return ret;
}

int32_t Bsp_Ifile::createDirectory(char *directoryPath)
{
    uint32_t dirPathLen = 0;
    if (directoryPath != NULL)
        dirPathLen = strlen(directoryPath);

    if (dirPathLen > FILENAME_MAX)
        return -1;

    char tmpDirPath[FILENAME_MAX] = {0};
    for (uint32_t i = 0; i < dirPathLen; ++i)
    {
        tmpDirPath[i] = directoryPath[i];
        if (tmpDirPath[i] == '\\' || tmpDirPath[i] == '/')
        {
            if (!isFolderExist(tmpDirPath))
            {
                int ret = mkdir(tmpDirPath, 0777);
                if (ret != 0)
                    return -1;
            }
        }
    }
    return 0;
}

int Bsp_Ifile::createFile(char *dir_name)
{
    if (isFolderExist(dir_name) == false)
    {
        if (createDirectory(dir_name) == 0)
        {
            mFileHandle = fopen(dir_name, "w+");
            if (mFileHandle == nullptr)
                return -1;
            fclose(mFileHandle);
            mFileHandle = nullptr;
        }
        else
            return -1;
    }
    return 0;
}

void Bsp_Ifile::RecodeInit(char *dir1, char *dir2)
{
    char buffer[100];
    struct tm *plocal;
    time_t timer;
    timer = time(NULL);
    plocal = localtime(&timer);
    m_file1_year = plocal->tm_year + 1900;
    m_file1_month = plocal->tm_mon + 1;
    m_file1_day = plocal->tm_mday;

    m_file2_year = plocal->tm_year + 1900;
    m_file2_month = plocal->tm_mon + 1;
    m_file2_day = plocal->tm_mday;
    memset(buffer, 0x00, 100);
    snprintf(buffer, 50, "%slogqx-%04d-%02d-%02d.txt", dir1, m_file1_year, m_file1_month, m_file1_day); //扫频

    //printf("%slogScan-%04d-%02d-%02d.txt",dir1,plocal->tm_year + 1900,plocal->tm_mon + 1,plocal->tm_mday);
    memcpy(log_dir, dir1, strlen(dir1));
    memcpy(log_file1, buffer, strlen(buffer));
    int ret = createFile(log_file1);
    printf("%s\n", log_file1);
    memset(buffer, 0x00, 100);
    snprintf(buffer, 50, "%slogdcp-%04d-%02d-%02d.txt", dir2, m_file2_year, m_file2_month, m_file2_day); //探空
    memcpy(log_dir, dir2, strlen(dir2));
    memcpy(log_file2, buffer, strlen(buffer));
    ret = createFile(log_file2);
    printf("%s\n", log_file2);
    /*
    system("ifconfig eth0 up");
    system("ifconfig eth1 up");
    FILE *fp;

    char *tmp_eth_up = nullptr;
    char *tmp_eth_down = nullptr;
    memset(buffer, 0x00, 100);
    //网卡一打开，则使用网卡一，反之使用网卡0
    fp = popen("cat /sys/class/net/eth0/operstate", "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        log_dbg("cat eth0 :  %s", buffer);
        if (strstr(buffer, "up") != nullptr)
        {
            tmp_eth_up = (char *)"eth0";
            tmp_eth_down = (char *)"eth1";
        }
    }
    pclose(fp);
    memset(buffer, 0x00, 100);
    fp = popen("cat /sys/class/net/eth1/operstate", "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        log_dbg("cat eth1 :  %s", buffer);
        if (strstr(buffer, "up") != nullptr)
        {
            tmp_eth_up = (char *)"eth1";
            tmp_eth_down = (char *)"eth0";
        }
    }
    pclose(fp);
    //if (tmp_eth_up == nullptr && tmp_eth_down == nullptr)
    //{
    //    SetTimer(1, 200, this); //1s 后重新检测配置
    //    return;
    //}
    ISysConfig tmp_ISysConfig;
    char local_ip[50] = {0};
    char local_gw[50] = {0};
    char local_sub[50] = {0};
    if (tmp_ISysConfig.Sys_LocalIPGet(local_ip))
    {
        log_add(LOG_DIR, INFO, "Sys_LocalIPGet fal");
        memcpy(local_ip, "192.168.8.111", sizeof("192.168.8.111"));
    }

    if (tmp_ISysConfig.Sys_LocalGatewayGet(local_gw))
    {
        log_add(LOG_DIR, INFO, "Sys_LocalGatewayGet fal");
        memcpy(local_gw, "192.168.8.1", sizeof("192.168.8.1"));
    }

    if (tmp_ISysConfig.Sys_LocalSubGet(local_sub))
    {
        log_add(LOG_DIR, INFO, "Sys_LocalGatewayGet fal");
        memcpy(local_sub, "255.255.255.0", sizeof("255.255.255.0"));
    }
    memset(buffer, 0x00, 100);
    snprintf(buffer, 100, "ifconfig %s down", tmp_eth_down);
    if (system(buffer) < 0)
        log_add(LOG_DIR, INFO, "ifconfig %s down fal");
    else
        log_add(LOG_DIR, INFO, "ifconfig %s down suc");

    //设置IP地址
    memset(buffer, 0x00, 100);
    snprintf(buffer, 100, "ifconfig %s %s netmask %s up", tmp_eth_up, local_ip, local_sub);
    printf("\n%s\n", buffer);
    if (system(buffer) < 0)
        log_err("set %s local_ip = %s netmask %s fal", tmp_eth_up, local_ip, local_sub);
    else
        log_info("set %s local_ip = %s netmask %s suc", tmp_eth_up, local_ip, local_sub);
    memset(buffer, 0x00, 100);
    //设置网关
    snprintf(buffer, 100, "route add default gw %s", local_gw);
    if (system(buffer) < 0)
        log_err("route add default gw = %s fal", local_gw);
    else
        log_info("route add default gw = %s suc", local_gw);
    memset(buffer, 0x00, 100);
    //添加广播路由主机
    snprintf(buffer, 100, "route add -host 255.255.255.255 dev eth0");
    if (system(buffer) < 0)
        printf("route add -host 255.255.255.255 dev eth0 fal\n");
    else
        printf("route add -host 255.255.255.255 dev eth0 suc\n");
    memset(buffer, 0x00, 100);
    snprintf(buffer, 100, "route add -host 255.255.255.255 dev eth1");
    if (system(buffer) < 0)
        printf("route add -host 255.255.255.255 dev eth1 fal\n");
    else
        printf("route add -host 255.255.255.255 dev eth1 suc\n");
*/
    // ISysConfig tempISysConfig;
    // char IP[15] = {"192.168.8.86"};
    // tempISysConfig.Sys_LocalIPSet(IP);
}

void Bsp_Ifile::QxWrite(char *buf)
{
    //printf("%s\n",buf);
    struct tm *plocal;
    time_t timer;
    timer = time(NULL);
    plocal = localtime(&timer);
    char buffer[50] = {0};
    FILE *fp;
    uint32_t f_size = 0;
    pthread_mutex_lock(&m_QXfilelock);

    if (m_file1_year != (plocal->tm_year + 1900) || m_file1_month != (plocal->tm_mon + 1) || m_file1_day != plocal->tm_mday)
    { ////日期变化，重新生产日志文档
        m_file1_year = plocal->tm_year + 1900;
        m_file1_year = plocal->tm_mon + 1;
        m_file1_year = plocal->tm_mday;

        char buffer[50] = {0};
        snprintf(buffer, 50, "%slogqx-%04d-%02d-%02d.txt", DATA_DIR1, m_file1_year, m_file1_month, m_file1_day);
        memset(log_file1, 0, sizeof(log_file1));
        if (createFile(buffer) == 0)
            memcpy(log_file1, buffer, strlen(buffer));
    }
    snprintf(buffer, 50, "\n%04d-%02d-%02d:%02d-%02d-%02d\n", plocal->tm_year + 1900, plocal->tm_mon + 1, plocal->tm_mday,
             plocal->tm_hour, plocal->tm_min, plocal->tm_sec);
    mFileHandle = fopen(log_file1, "a+");
    fwrite(buffer, strlen(buffer), 1, mFileHandle);
    fwrite(buf, strlen(buf), 1, mFileHandle);
    fflush(mFileHandle);
    fclose(mFileHandle);

    //搜索有几条记录
    snprintf(buffer, 100, "ls %s -lat | grep txt | wc -l", DATA_DIR1);
    fp = popen(buffer, "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        if (strlen((const char *)buffer) > 0)
        {
            sscanf(buffer, "%u", &f_size);
            //printf("f_size=%d",f_size);
            if (f_size > 7) //大于7条，则删除最早的
            {
                pclose(fp);
                snprintf(buffer, 100, "ls %s -lat | grep txt |tail -n 1 | awk '{print $9}'", DATA_DIR1);
                fp = popen(buffer, "r");
                char tmp_buffer[50] = {0};
                if (fgets(tmp_buffer, sizeof(tmp_buffer), fp) != NULL)
                {
                    snprintf(buffer, 100, "rm %s%s", DATA_DIR1, tmp_buffer);
                    system(buffer);
                }
            }
        }
    }
    pclose(fp);
    pthread_mutex_unlock(&m_QXfilelock);
}
void Bsp_Ifile::DcpWrite(char *buf)
{
    struct tm *plocal;
    time_t timer;
    timer = time(NULL);
    plocal = localtime(&timer);
    char buffer[50] = {0};
    FILE *fp;
    uint32_t f_size = 0;
    // printf("log_file2=%s\n",log_file2);
    // printf("%s\n",buf);
    pthread_mutex_lock(&m_lock);
    if (m_file2_year != (plocal->tm_year + 1900) || m_file2_month != (plocal->tm_mon + 1) || m_file2_day != plocal->tm_mday)
    { ////日期变化，重新生产日志文档
        m_file1_year = plocal->tm_year + 1900;
        m_file1_year = plocal->tm_mon + 1;
        m_file1_year = plocal->tm_mday;

        //char buffer[50] = {0};
        snprintf(buffer, 50, "%slogdcp-%04d-%02d-%02d.txt", DATA_DIR2, m_file2_year, m_file2_month, m_file2_day);
        memset(log_file2, 0, sizeof(log_file2));
        if (createFile(buffer) == 0)
            memcpy(log_file2, buffer, strlen(buffer));
    }
    snprintf(buffer, 50, "\n%04d-%02d-%02d:%02d-%02d-%02d\n", plocal->tm_year + 1900, plocal->tm_mon + 1, plocal->tm_mday,
             plocal->tm_hour, plocal->tm_min, plocal->tm_sec);
    mFileHandle = fopen(log_file2, "a+");
    fwrite(buffer, strlen(buffer), 1, mFileHandle);
    fwrite(buf, strlen(buf), 1, mFileHandle);
    fflush(mFileHandle);
    fclose(mFileHandle);
    //搜索有几条记录
    snprintf(buffer, 100, "ls %s -lat | grep txt | wc -l", DATA_DIR2);
    fp = popen(buffer, "r");
    if (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        if (strlen((const char *)buffer) > 0)
        {
            sscanf(buffer, "%u", &f_size);
            //printf("f_size=%d",f_size);
            if (f_size > 30) //大于30条，则删除最早的
            {
                pclose(fp);
                snprintf(buffer, 100, "ls %s -lat | grep txt |tail -n 1 | awk '{print $9}'", DATA_DIR2);
                fp = popen(buffer, "r");
                char tmp_buffer[50] = {0};
                if (fgets(tmp_buffer, sizeof(tmp_buffer), fp) != NULL)
                {
                    snprintf(buffer, 100, "rm %s%s", DATA_DIR2, tmp_buffer);
                    system(buffer);
                }
            }
        }
    }
    pclose(fp);
    pthread_mutex_unlock(&m_lock);
}
/**************************************************************** 
 * 函数名：      ReadFileDCPData 
 * 入口参数：    data：气象数据 k：字典位置 ZD：字典数据 buf：字典数据
 * 返回值：      无 
 *             
 *****************************************************************/
int Bsp_Ifile::ReadFileDCPData(char *data)
{
    char filename[50] = {0};
    FILE *file;
    char line[1024], last_line[512];
    size_t lastLineSize = 0;
    struct tm dt = getCurrentTime();
    pthread_mutex_lock(&m_lock);
    if ((dt.tm_min >= 0) && (dt.tm_min < 5) && (dt.tm_hour == 0x00) && (dt.tm_mday > 1)) //跨天
    {
        snprintf(filename, 50, "%slogdcp-%04d-%02d-%02d.txt", DATA_DIR2, dt.tm_year, dt.tm_mon, dt.tm_mday - 1);
    }
    else if ((dt.tm_min >= 0) && (dt.tm_min < 5) && (dt.tm_hour == 0x00) && (dt.tm_mday == 1) && (dt.tm_mon > 1)) //跨月
    {
        snprintf(filename, 50, "%slogdcp-%04d-%02d-%02d.txt", DATA_DIR2, dt.tm_year, dt.tm_mon - 1, dt.tm_mday);
    }
    else if ((dt.tm_min >= 0) && (dt.tm_min < 5) && (dt.tm_hour == 0x00) && (dt.tm_mday == 1) && (dt.tm_mon == 1)) //跨年
    {
        snprintf(filename, 50, "%slogdcp-%04d-%02d-%02d.txt", DATA_DIR2, dt.tm_year - 1, dt.tm_mon, dt.tm_mday);
    }
    else
        snprintf(filename, 50, "%slogdcp-%04d-%02d-%02d.txt", DATA_DIR2, dt.tm_year, dt.tm_mon, dt.tm_mday);

    printf("dcp file =%s\n", filename);
    file = fopen(filename, "r");
    if (file == NULL)
    {
        perror("Failed to open file");
        pthread_mutex_unlock(&m_lock);
        return 2;
    }
    // 读取文件，直到文件末尾
    while (fgets(line, 1024, file) != NULL)
    {
        strcpy(last_line, line);
        //printf("The line is: %s\n", last_line);
    }
    // 检查是否成功读取了最后一行
    if (last_line != NULL)
    {
        printf("The last line is: %s\n", last_line);
        memcpy(data, last_line, strlen(last_line));
    }
    else
    {
        pthread_mutex_unlock(&m_lock);
        return 1;
    }
    fclose(file);
    pthread_mutex_unlock(&m_lock);
    return 0;
}
struct tm Bsp_Ifile::getCurrentTime(void)
{

    struct tm *timenow;
    struct tm timenow_II;

    time_t now;
    time(&now);

    timenow = localtime(&now);

    timenow->tm_year += 1900;
    timenow->tm_mon += 1;

    timenow_II.tm_year = timenow->tm_year;
    timenow_II.tm_mon = timenow->tm_mon;
    timenow_II.tm_mday = timenow->tm_mday;
    timenow_II.tm_hour = timenow->tm_hour;
    timenow_II.tm_min = timenow->tm_min;
    timenow_II.tm_sec = timenow->tm_sec;
    return timenow_II;
}

void Bsp_Ifile::log_add(string dir, int level, string info)
{

    char tmp[20];
    struct tm dt = getCurrentTime();
    snprintf(tmp, sizeof(tmp), "%04d%02d%02d.log", dt.tm_year, dt.tm_mon, dt.tm_mday);

    string filename = dir + "/" + tmp;

    char tmp2[32];
    memset(tmp2, 0, 32);
    snprintf(tmp2, sizeof(tmp2), "%04d-%02d-%02d %02d:%02d:%02d ", dt.tm_year, dt.tm_mon, dt.tm_mday, dt.tm_hour, dt.tm_min, dt.tm_sec);
    //创建
    FILE *fp = NULL;
    fp = fopen(filename.c_str(), "a");
    if (fp != NULL)
    {
        fprintf(fp, "%s", tmp2); //tmp2

        if (level == DEBUG)
            fprintf(fp, "DEBUG:");
        else if (level == INFO)
            fprintf(fp, "INFO:");
        else if (level == WARN)
            fprintf(fp, "WARN:");
        else if (level == ERROR)
            fprintf(fp, "ERROR:");

        fprintf(fp, "%s\n", info.c_str());
        fclose(fp);
    }
}
/**************************************************************** 
 * 函数名：      Getqxdata 字典解析
 * 入口参数：    data：气象数据 k：字典位置 ZD：字典数据 buf：字典数据
 * 返回值：      无 g_Bsp_Ifile
 *             
 *****************************************************************/
int Bsp_Ifile::ReadFileQXData(char *startdate, char *enddate, char *data, int *len)
{
    //2012-07-24,20:00:00,2012-07-24,21:00:00

    char filename[50] = {0};
    char year[15] = {0x00};
    char line[4096];
    *len = 0;
    pthread_mutex_lock(&m_QXfilelock);
    memcpy(year, startdate, 10);
    uint32_t startmin, endmin;
    printf("%d %d %d %d ", (enddate[11] - 0x30) * 10 * 60,
           (enddate[12] - 0x30) * 60,
           (enddate[14] - 0x30) * 10,
           enddate[15] - 0x30);
    startmin = (startdate[11] - 0x30) * 10 * 60 + (startdate[12] - 0x30) * 60 + (startdate[14] - 0x30) * 10 + (startdate[15] - 0x30);
    endmin = (enddate[11] - 0x30) * 10 * 60 + (enddate[12] - 0x30) * 60 + (enddate[14] - 0x30) * 10 + (enddate[15] - 0x30);
    snprintf(filename, 50, "%slogqx-%s.txt", DATA_DIR1, year);
    printf("filename %s startmin=%d endmin=%d\n", filename, startmin, endmin);
    if (startmin == endmin)
    {
        endmin += 60;
    }
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("open file fail\n");
        pthread_mutex_unlock(&m_QXfilelock);
        return 1;
    }

    uint32_t ontime;
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (line[0] == '2' && line[1] == '0')
        {

            ontime = (line[11] - 0x30) * 10 * 60 + (line[12] - 0x30) * 60 + (line[14] - 0x30) * 10 + (line[15] - 0x30);
            if (ontime >= startmin && ontime < endmin)
            {
                //printf("%s\n", line);
                if (fgets(line, sizeof(line), file) != NULL)
                {
                    //printf("%s\n", line);
                    *len += sprintf(data + *len, "%s", line);
                    //*len += sprintf(data, "%s\n", line);
                    //printf("%d\n", len);
                }
                else
                {
                    printf("fclose\n");
                    fclose(file);
                    pthread_mutex_unlock(&m_QXfilelock);
                    return 0;
                }
            }
        }
    }

    fclose(file);
    pthread_mutex_unlock(&m_QXfilelock);
    return 0;
}
