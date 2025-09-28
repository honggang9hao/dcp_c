/* ====================================================================
 * Copyright (c) 30javee.com, 2017 - 2019 The SKF Project.  
 * All rights reserved.
 *
 * ====================================================================
 */
/* This header file is from the official specification with minor
 * modification.
 */

#ifndef _SKF_TYPES_H_
#define _SKF_TYPES_H_

#ifdef __cplusplus
extern "C" {
#endif

//FIXME: all the WIN32 types
#ifndef WIN32
typedef signed char		INT8;
typedef signed short		INT16;
typedef signed int		INT32;
typedef unsigned char		UINT8;
typedef unsigned short		UINT16;
typedef unsigned int		UINT32;
typedef signed int			BOOL;
typedef UINT8			BYTE;
typedef UINT8			CHAR;
typedef INT16			SHORT;
typedef UINT16			USHORT;
typedef INT32			LONG;
typedef UINT32			ULONG;
typedef UINT32			UINT;
typedef UINT16			WORD;
typedef UINT32			DWORD;
typedef UINT32			FLAGS;
typedef void			VOID;
typedef CHAR *			LPSTR;
//typedef void *			HANDLE;
typedef UINT			HANDLE;
#else
#ifndef _WINDEF_H
typedef signed char		INT8;
typedef signed short		INT16;
typedef signed int		INT32;
typedef unsigned char		UINT8;
typedef unsigned short		UINT16;
typedef unsigned int		UINT32;
typedef signed int			BOOL;
typedef UINT8			BYTE;
typedef UINT8			CHAR;
typedef INT16			SHORT;
typedef UINT16			USHORT;
typedef INT32			LONG;
typedef UINT32			ULONG;
typedef UINT32			UINT;
typedef UINT16			WORD;
typedef UINT32			DWORD;
typedef UINT32			FLAGS;
typedef void			VOID;
typedef CHAR *			LPSTR;
//typedef void *			HANDLE;
typedef UINT			HANDLE;
#endif
#endif

#define SKF_PTR *
typedef ULONG         SKF_RV;

typedef BYTE     SKF_PTR   BYTE_PTR;
typedef CHAR     SKF_PTR   CHAR_PTR;
typedef USHORT 	 SKF_PTR   USHORT_PTR;
typedef ULONG    SKF_PTR   ULONG_PTR;
typedef UINT     SKF_PTR   UINT_PTR;
typedef void     SKF_PTR   VOID_PTR;

/* Pointer to a CK_VOID_PTR-- i.e., pointer to pointer to void */
typedef VOID_PTR SKF_PTR SKF_VOID_PTR_PTR;

typedef UINT DEVHANDLE;
typedef UINT FILEHANDLE;
typedef UINT HAPPLICATION;
typedef UINT HSESSIONKEY;
typedef UINT HCONTAINER;


#ifndef FALSE
#define FALSE			0x00000000
#endif

#ifndef TRUE
#define TRUE			0x00000001
#endif

#define LINUX 1

#ifdef WIN32
#include <Windows.h>
#define DEVAPI __stdcall
#define WINAPI __stdcall
#else
#define __stdcall
#define DEVAPI __attribute__ ((visibility ("default")))
#define WINAPI __attribute__ ((visibility ("default")))
#endif

//the unit is millisecond in windows and microsecond in linux
#ifndef WIN32
#define Sleep(t) usleep(t*1000)
#endif

#define __declspec(x)  
#define __cdecl 
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#define min(a,b)            (((a) < (b)) ? (a) : (b))


//#define SKF_EXTEND_INTERFACE_30KT	1
//#define SKF_EXTEND_INTERFACE_WST	1

#ifndef ADMIN_TYPE
#define ADMIN_TYPE			0
#endif

#ifndef USER_TYPE
#define USER_TYPE			1
#endif

/*-------- 错误值 -----------*/
#define SAR_OK 				0X00000000										//成功
#define SAR_FAIL 			0X0A000001										//失败
#define SAR_UNKNOWNERR 			0X0A000002									//异常错误
#define SAR_NOTSUPPORTYETERR 		0X0A000003								//不支持的服务
#define SAR_FILEERR 			0X0A000004									//文件操作错误
#define SAR_INVALIDHANDLEERR 		0X0A000005								//无效的句柄
#define SAR_INVALIDPARAMERR 		0X0A000006								//无效的参数
#define SAR_READFILEERR			0X0A000007									//读文件错误
#define SAR_WRITEFILEERR 		0X0A000008									//写文件错误
#define SAR_NAMELENERR			0X0A000009									//名称长度错误
#define SAR_KEYUSAGEERR			0X0A00000A									//密钥用途错误
#define SAR_MODULUSLENERR		0X0A00000B									//模的长度错误
#define SAR_NOTINITIALIZEERR		0X0A00000C								//未初始化
#define SAR_OBJERR			0X0A00000D										//对象错误
#define SAR_MEMORYERR			0X0A00000E									//内存错误
#define SAR_TIMEOUTERR			0X0A00000F									//超时
#define SAR_INDATALENERR		0X0A000010									//输入数据长度错误
#define SAR_INDATAERR			0X0A000011									//输入数据错误
#define SAR_GENRANDERR			0X0A000012									//生成随机数错误
#define SAR_HASHOBJERR			0X0A000013									//HASH对象错
#define SAR_HASHERR			0X0A000014										//HASH运算错误
#define SAR_GENRSAKEYERR		0X0A000015									//产生RSA密钥错
#define SAR_RSAMODULUSLENERR		0X0A000016								//RSA密钥模长错误
#define SAR_CSPIMPRTPUBKEYERR		0X0A000017								//CSP服务导入公钥错误
#define SAR_RSAENCERR			0X0A000018									//RSA加密错误
#define SAR_RSADECERR			0X0A000019									//RSA解密错误
#define SAR_HASHNOTEQUALERR		0X0A00001A									//HASH值不相等
#define SAR_KEYNOTFOUNTERR		0X0A00001B									//密钥未发现
#define SAR_CERTNOTFOUNTERR		0X0A00001C									//证书未发现
#define SAR_NOTEXPORTERR		0X0A00001D									//对象未导出
#define SAR_DECRYPTPADERR		0X0A00001E									//解密时做补丁错误
#define SAR_MACLENERR			0X0A00001F									//MAC长度错误
#define SAR_BUFFER_TOO_SMALL		0X0A000020								//缓冲区不足
#define SAR_KEYINFOTYPEERR		0X0A000021									//密钥类型错误
#define SAR_NOT_EVENTERR		0X0A000022									//无事件错误
#define SAR_DEVICE_REMOVED		0X0A000023									//设备已移除
#define SAR_PIN_INCORRECT		0X0A000024									//PIN不正确
#define SAR_PIN_LOCKED			0X0A000025									//PIN被锁死
#define SAR_PIN_INVALID			0X0A000026									//PIN无效
#define SAR_PIN_LEN_RANGE		0X0A000027									//PIN长度错误
#define SAR_USER_ALREADY_LOGGED_IN	0X0A000028								//用户已经登录
#define SAR_USER_PIN_NOT_INITIALIZED	0X0A000029							//没有初始化用户口令
#define SAR_USER_TYPE_INVALID		0X0A00002A								//PIN类型错误
#define SAR_APPLICATION_NAME_INVALID	0X0A00002B							//应用名称无效
#define SAR_APPLICATION_EXISTS		0X0A00002C								//应用已经存在
#define SAR_USER_NOT_LOGGED_IN		0X0A00002D								//用户没有登录
#define SAR_APPLICATION_NOT_EXISTS	0X0A00002E								//应用不存在
#define SAR_FILE_ALREADY_EXIST		0X0A00002F								//文件已经存在
#define SAR_NO_ROOM			0X0A000030										//空间不足
#define SAR_FILE_NOT_EXIST 0x0A000031										//文件不存在
#define SAR_REACH_MAX_CONTAINER_COUNT 0x0A000032							//已达到最大可管理容器数
#define SAR_AUTH_BLOCKED	0x0A000033										//密钥已被锁住
#define SAR_CERTNOUSAGEERR	0x0A000034										//证书未被使用
#define SAR_INVALIDCONTAINERERR	0x0A000035									//无效容器
#define SAR_CONTAINER_NOT_EXISTS	0X0A000036								//容器不存在
#define SAR_CONTAINER_EXISTS	0X0A000037									//容器已存在
#define	SAR_CERTUSAGEERR	0x0A000038										//证书已经被使用
#define SAR_KEYNOUSAGEERR	0x0A000039										//密钥未被使用
#define SAR_FILEATTRIBUTEERR	0x0A00003A									//文件操作权限错误
#define SAR_DEVNOAUTH			0x0A00003B									//设备未认证

//扩展错误码
#define SAR_OCCUPY_ERR		0x0A000081
#define SAR_EXCLUSIVE_ERR		0x0A000082


#define MAX_RSA_MODULUS_LEN		256
#define MAX_RSA_EXPONENT_LEN		4
#define ECC_MAX_XCOORDINATE_BITS_LEN	512
#define ECC_MAX_YCOORDINATE_BITS_LEN	512
#define ECC_MAX_MODULUS_BITS_LEN	512
#define MAX_IV_LEN			32
#define MAX_KEY_LEN		64

#define MAX_FILE_NAME_SIZE			32			//文件名最大长度

#pragma pack ()

#define SECURE_NEVER_ACCOUNT	0x00000000  //不允许
#define	 SECURE_ADM_ACCOUNT	0x00000001   //管理员权限
#define SECURE_USER_ACCOUNT 0x00000010   //用户权限
#define SECURE_ANYONE_ACCOUNT 0x000000FF  //任何人

#define DEV_ABSENT_STATE     0x00000000    //设备不存在
#define DEV_PRESENT_STATE	0x00000001    //设备存在
#define DEV_UNKNOW_STATE	0x00000002   //设备状态未知


//算法标志
#define SGD_SM1_ECB		0x00000101
#define SGD_SM1_CBC		0x00000102
#define SGD_SM1_CFB		0x00000104
#define SGD_SM1_OFB		0x00000108
#define SGD_SM1_MAC		0x00000110

#define SGD_SSF33_ECB	0x00000201			//不支持
#define SGD_SSF33_CBC	0x00000202			//不支持
#define SGD_SSF33_CFB	0x00000204			//不支持
#define SGD_SSF33_OFB	0x00000208			//不支持
#define SGD_SSF33_MAC	0x00000210			//不支持

#define SGD_SMS4_ECB	0x00000401
#define SGD_SMS4_CBC	0x00000402			
#define SGD_SMS4_CFB	0x00000404			
#define SGD_SMS4_OFB	0x00000408			
#define SGD_SMS4_MAC	0x00000410			//不支持

#define SGD_AES_ECB		0x00000801
#define SGD_AES_CBC		0x00000802
//#define SGD_AES_CFB1		0x00000530		//不支持
//#define SGD_AES_CFB8		0x00000531		//不支持
#define SGD_AES_CFB128		0x00000804
//#define SGD_AES_CFBr		0x00000533		//不支持
#define SGD_AES_OFB128		0x00000808
//#define SGD_AES_CTR128	0x00000550		//不支持

#define SGD_3DES_ECB		0x00001001
#define SGD_3DES_CBC		0x00001002
#define SGD_3DES_CFB		0x00001004
#define SGD_3DES_OFB		0x00001008


//非对称
#define SGD_RSA		0x00010000
#define SGD_SM2_1	0x00020100												//椭圆曲线签名算法
#define SGD_SM2_2	0x00020200												//椭圆曲线密钥交换协议
#define SGD_SM2_3	0x00020400												//椭圆曲线加密算法

//杂凑算法标志
#define SGD_SM3		0x00000001
#define SGD_SHA1		0x00000002
#define SGD_SHA256	0x00000004

/* hmac */
#define SGD_SM3_HMAC	(0x00040012)

//算法相关数据结构
typedef struct Struct_RSAPUBLICKEYBLOB {
	ULONG	AlgID;
	ULONG	BitLen;
	UINT8	Modulus[MAX_RSA_MODULUS_LEN];
	UINT8	PublicExponent[MAX_RSA_EXPONENT_LEN];
} RSAPUBLICKEYBLOB, *PRSAPUBLICKEYBLOB;

typedef struct Struct_RSAPRIVATEKEYBLOB {
	ULONG	AlgID;
	ULONG	BitLen;
	UINT8	Modulus[MAX_RSA_MODULUS_LEN];
	UINT8	PublicExponent[MAX_RSA_EXPONENT_LEN];
	UINT8	PrivateExponent[MAX_RSA_MODULUS_LEN];
	UINT8	Prime1[MAX_RSA_MODULUS_LEN/2];
	UINT8	Prime2[MAX_RSA_MODULUS_LEN/2];
	UINT8	Prime1Exponent[MAX_RSA_MODULUS_LEN/2];
	UINT8	Prime2Exponent[MAX_RSA_MODULUS_LEN/2];
	UINT8	Coefficient[MAX_RSA_MODULUS_LEN/2];
} RSAPRIVATEKEYBLOB, *PRSAPRIVATEKEYBLOB;

typedef struct Struct_ECCPUBLICKEYBLOB {
	ULONG	BitLen;
	UINT8	XCoordinate[ECC_MAX_XCOORDINATE_BITS_LEN/8];
	UINT8	YCoordinate[ECC_MAX_YCOORDINATE_BITS_LEN/8];
} ECCPUBLICKEYBLOB, *PECCPUBLICKEYBLOB;

typedef struct Struct_ECCPRIVATEKEYBLOB {
	ULONG	BitLen;
	UINT8	PrivateKey[ECC_MAX_MODULUS_BITS_LEN/8];
} ECCPRIVATEKEYBLOB, *PECCPRIVATEKEYBLOB;

typedef struct Struct_ECCCIPHERBLOB {
	UINT8	XCoordinate[ECC_MAX_XCOORDINATE_BITS_LEN/8]; //SM2加密算法输出密文中C1的X坐标值，其位长度与设备中签名公钥的位长度相等
	UINT8	YCoordinate[ECC_MAX_XCOORDINATE_BITS_LEN/8]; //SM2加密算法输出密文中C1的Y坐标值，其位长度与设备中签名公钥的位长度相等
	UINT8	HASH[32];	//SM2加密算法输出密文中的参数C3
	ULONG	CipherLen;	//SM2加密算法输出密文中参数C2的长度
	UINT8	Cipher[1];	//SM2加密算法输出密文中参数C2的值
} ECCCIPHERBLOB, *PECCCIPHERBLOB;

typedef struct Struct_ECCSIGNATUREBLOB {
	UINT8	r[ECC_MAX_XCOORDINATE_BITS_LEN/8];
	UINT8	s[ECC_MAX_XCOORDINATE_BITS_LEN/8];
} ECCSIGNATUREBLOB, *PECCSIGNATUREBLOB;

typedef struct Struct_BLOCKCIPHERPARAM {
	UINT8	IV[MAX_IV_LEN];		//IV
	ULONG	IVLen;				//IV长度	ECB模式为0  需要IV时设置对应IV长度
	ULONG	PaddingType;		//是否需要软件对待加密(待解密)数据做数据填充
	ULONG	FeedBitLen;			//反馈值的位长度, 预留,目前可以忽略
} BLOCKCIPHERPARAM, *PBLOCKCIPHERPARAM;

typedef struct SKF_ENVELOPEDKEYBLOB {
	ULONG	Version;
	ULONG	ulSymmAlgID;				//用于加密待导入ECC密钥对的对称算法标识，限定为ECB模式对密钥对数据进行加密
	ULONG	ulBits;						//待导入加密密钥对的密钥位长度
	UINT8	cbEncryptedPriKey[64];		//待导入加密密钥对私钥的密文，使用会话密钥进行对密钥对之私钥进行加密
	ECCPUBLICKEYBLOB	PubKey;			//待导入加密密钥对的公钥
	ECCCIPHERBLOB		ECCCipherBlob;	//用保护公钥加密的对称密钥密文，使用密钥对之公钥对会话密钥进行加密
} ENVELOPEDKEYBLOB, *PENVELOPEDKEYBLOB;


typedef struct  _FILEATTRIBUTE {
	INT8	FileName[MAX_FILE_NAME_SIZE];	//文件名
	ULONG	FileSize;							//文件大小
	ULONG	ReadRights;						//读取权限, 为各种权限的或值
	ULONG	WriteRights;						//写入权限, 为各种权限的或值
} FILEATTRIBUTE, *PFILEATTRIBUTE;

typedef struct _Version{
	UINT8 major;					//主版本号,主版本号和次版本号以“.”分隔
	UINT8 minor;					//次版本号
} VERSION;

typedef struct _DEVINFO {
	VERSION	Version;				//版本号
	INT8	Manufacturer[64];		//设备厂商信息
	INT8	Issuer[64];				//发行厂商信息
	INT8	Label[32];				//设备标签
	INT8	SerialNumber[32];			//序列号
	VERSION	HWVersion;			//设备硬件版本
	VERSION	FirmwareVersion;		//设备本身固件版本
	ULONG	AlgSymCap;				//分组密码算法标识
	ULONG	AlgAsymCap;				//非对称密码算法标识
	ULONG	AlgHashCap;				//密码杂凑算法标识
	ULONG	DevAuthAlgId;			//设备认证使用的分组密码算法标识
	ULONG	TotalSpace;				//设备总空间大小
	ULONG	FreeSpace;				//用户可用空间大小
	ULONG	MaxECCBufferSize;		//能够处理的ECC加密数据大小
	ULONG	MaxBufferSize;			//能够处理的分组运算和杂凑运算的数据大小
	UINT8  	Reserved[64];			//保留扩展
} DEVINFO, *PDEVINFO;

//define device type
#define DEV_TYPE_PCI                	0   		/*<  device type is PCI    */
#define DEV_TYPE_PCMCIA         1  	 	/*<device type is PCMCIA */
#define DEV_TYPE_USB                	2   		/*<device type is USB    */
#define DEV_TYPE_RS232		3   		/*< device is RS232  */
#define DEV_TYPE_USBKEY		4   		/*< device is USBKEY */
#define DEV_TYPE_SD             		5  	 	/*< device type is SD */
#define DEV_TYPE_SDIO             	6   		/*< device type is SDIO */
#define DEV_TYPE_NULL             	9  		 /*< device type is NULL */

typedef struct _uart_para_t
{
	unsigned char com_port; 
	unsigned int baudrate;
	unsigned char data_bits;
	unsigned char stop_bits;
	unsigned char parity;
} uart_para_t;


DEVHANDLE DEVAPI SKF_DevOpen(
	ULONG DevType,
	LPSTR szDevName,
	void *pdevCfgPara);

ULONG DEVAPI SKF_WaitForDevEvent(
	LPSTR szDevName,
	ULONG *pulDevNameLen,
	ULONG *pulEvent);

ULONG DEVAPI SKF_CancelWaitForDevEvent(
	void);

ULONG DEVAPI SKF_EnumDev(BOOL bPresent,
	LPSTR szNameList,
	ULONG *pulSize);

ULONG DEVAPI SKF_ConnectDev(
	LPSTR szName,
	DEVHANDLE *phDev);

ULONG DEVAPI SKF_DisConnectDev(
	DEVHANDLE hDev);

ULONG DEVAPI SKF_GetDevState(
	LPSTR szDevName,
	ULONG *pulDevState);

ULONG DEVAPI SKF_SetLabel(
	DEVHANDLE hDev,
	LPSTR szLabel);

ULONG DEVAPI SKF_GetDevInfo(
	DEVHANDLE hDev,
	DEVINFO *pDevInfo);

ULONG DEVAPI SKF_LockDev(
	DEVHANDLE hDev,
	ULONG ulTimeOut);

ULONG DEVAPI SKF_UnlockDev(
	DEVHANDLE hDev);

ULONG DEVAPI SKF_DevCmdTransmit(
	DEVHANDLE hDev,
	BYTE *pbCommand,
	ULONG ulCommandLen,
	BYTE *pbData,
	ULONG *pulDataLen);

ULONG DEVAPI SKF_ChangeDevAuthKey(
	DEVHANDLE hDev,
	BYTE *pbKeyValue,
	ULONG ulKeyLen);

ULONG DEVAPI SKF_DevAuth(
	DEVHANDLE hDev,
	BYTE *pbAuthData,
	ULONG ulLen);

ULONG DEVAPI SKF_ChangePIN(
	HAPPLICATION hApplication,
	ULONG ulPINType,
	LPSTR szOldPin,
	LPSTR szNewPin,
	ULONG *pulRetryCount);

ULONG DEVAPI SKF_GetPINInfo(
	HAPPLICATION hApplication,
	ULONG ulPINType,
	ULONG *pulMaxRetryCount,
	ULONG *pulRemainRetryCount,
	BOOL *pbDefaultPin);

ULONG DEVAPI SKF_VerifyPIN(
	HAPPLICATION hApplication,
	ULONG ulPINType,
	LPSTR szPIN,
	ULONG *pulRetryCount);

ULONG DEVAPI SKF_UnblockPIN(
	HAPPLICATION hApplication,
	LPSTR szAdminPIN,
	LPSTR szNewUserPIN,
	ULONG *pulRetryCount);

ULONG DEVAPI SKF_ClearSecureState(
	HAPPLICATION hApplication);

ULONG DEVAPI SKF_CreateApplication(
	DEVHANDLE hDev,
	LPSTR szAppName,
	LPSTR szAdminPin,
	DWORD dwAdminPinRetryCount,
	LPSTR szUserPin,
	DWORD dwUserPinRetryCount,
	DWORD dwCreateFileRights,
	HAPPLICATION *phApplication);

ULONG DEVAPI SKF_EnumApplication(DEVHANDLE hDev,
	LPSTR szAppName,
	ULONG *pulSize);

ULONG DEVAPI SKF_DeleteApplication(
	DEVHANDLE hDev,
	LPSTR szAppName);

ULONG DEVAPI SKF_OpenApplication(
	DEVHANDLE hDev,
	LPSTR szAppName,
	HAPPLICATION *phApplication);

ULONG DEVAPI SKF_CloseApplication(
	HAPPLICATION hApplication);

ULONG DEVAPI SKF_CreateFile(
	HAPPLICATION hApplication,
	LPSTR szFileName,
	ULONG ulFileSize,
	ULONG ulReadRights,
	ULONG ulWriteRights);

ULONG DEVAPI SKF_DeleteFile(
	HAPPLICATION hApplication,
	LPSTR szFileName);

ULONG DEVAPI SKF_EnumFiles(
	HAPPLICATION hApplication,
	LPSTR szFileList,
	ULONG *pulSize);

ULONG DEVAPI SKF_GetFileInfo(
	HAPPLICATION hApplication,
	LPSTR szFileName,
	FILEATTRIBUTE *pFileInfo);

ULONG DEVAPI SKF_ReadFile(
	HAPPLICATION hApplication,
	LPSTR szFileName,
	ULONG ulOffset,
	ULONG ulSize,
	BYTE *pbOutData,
	ULONG *pulOutLen);

ULONG DEVAPI SKF_WriteFile(
	HAPPLICATION hApplication,
	LPSTR szFileName,
	ULONG ulOffset,
	BYTE *pbData,
	ULONG ulSize);

ULONG DEVAPI SKF_CreateContainer(
	HAPPLICATION hApplication,
	LPSTR szContainerName,
	HCONTAINER *phContainer);

ULONG DEVAPI SKF_DeleteContainer(
	HAPPLICATION hApplication,
	LPSTR szContainerName);

ULONG DEVAPI SKF_EnumContainer(
	HAPPLICATION hApplication,
	LPSTR szContainerName,
	ULONG *pulSize);

ULONG DEVAPI SKF_OpenContainer(
	HAPPLICATION hApplication,
	LPSTR szContainerName,
	HCONTAINER *phContainer);

ULONG DEVAPI SKF_CloseContainer(
	HCONTAINER hContainer);

ULONG DEVAPI SKF_GetContainerType(
	HCONTAINER hContainer,
	ULONG *pulContainerType);

ULONG DEVAPI SKF_ImportCertificate(
	HCONTAINER hContainer,
	BOOL bExportSignKey,
	BYTE *pbCert,
	ULONG ulCertLen);

ULONG DEVAPI SKF_ExportCertificate(
	HCONTAINER hContainer,
	BOOL bSignFlag,
	BYTE *pbCert,
	ULONG *pulCertLen);

ULONG DEVAPI SKF_ExportPublicKey(
	HCONTAINER hContainer,
	BOOL bSignFlag,
	BYTE *pbBlob,
	ULONG *pulBlobLen);

ULONG DEVAPI SKF_DataTransfer(
	DEVHANDLE hDev,
	BYTE *pSrcBuf,
	BYTE *pDstBuf,
	ULONG ulDataLen);

ULONG DEVAPI SKF_GenRandom(
	DEVHANDLE hDev,
	BYTE *pbRandom,
	ULONG ulRandomLen);

ULONG DEVAPI SKF_GenExtRSAKey(
	DEVHANDLE hDev,
	ULONG ulBitsLen,
	RSAPRIVATEKEYBLOB *pBlob);

ULONG DEVAPI SKF_GenRSAKeyPair(
	HCONTAINER hContainer,
	ULONG ulBitsLen,
	RSAPUBLICKEYBLOB *pBlob);

ULONG DEVAPI SKF_ImportRSAKeyPair(
	HCONTAINER hContainer,
	ULONG ulSymAlgId,
	BYTE *pbWrappedKey,
	ULONG ulWrappedKeyLen,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedDataLen);

ULONG DEVAPI SKF_RSASignData(
	HCONTAINER hContainer,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbSignature,
	ULONG *pulSignLen);

ULONG DEVAPI SKF_RSAVerify(
	DEVHANDLE hDev,
	RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbSignature,
	ULONG ulSignLen);

ULONG DEVAPI SKF_RSAExportSessionKey(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	RSAPUBLICKEYBLOB *pPubKey,
	BYTE *pbData,
	ULONG *pulDataLen,
	HANDLE *phSessionKey);

ULONG DEVAPI SKF_ExtRSAPubKeyOperation(
	DEVHANDLE hDev,
	RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
	BYTE *pbInput,
	ULONG ulInputLen,
	BYTE *pbOutput,
	ULONG *pulOutputLen);

ULONG DEVAPI SKF_ExtRSAPriKeyOperation(
	DEVHANDLE hDev,
	RSAPRIVATEKEYBLOB *pRSAPriKeyBlob,
	BYTE *pbInput,
	ULONG ulInputLen,
	BYTE *pbOutput,
	ULONG *pulOutputLen);

ULONG DEVAPI SKF_GenECCKeyPair(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	ECCPUBLICKEYBLOB *pBlob);

ULONG DEVAPI SKF_ImportECCKeyPair(
	HCONTAINER hContainer,
	ENVELOPEDKEYBLOB *pEnvelopedKeyBlob);

ULONG DEVAPI SKF_ECCSignData(
	HCONTAINER hContainer,
	BYTE *pbDigest,
	ULONG ulDigestLen,
	ECCSIGNATUREBLOB *pSignature);

ULONG DEVAPI SKF_ECCVerify(
	DEVHANDLE hDev,
	ECCPUBLICKEYBLOB *pECCPubKeyBlob,
	BYTE *pbData,
	ULONG ulDataLen,
	ECCSIGNATUREBLOB *pSignature);

ULONG DEVAPI SKF_ECCExportSessionKey(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	ECCPUBLICKEYBLOB *pPubKey,
	ECCCIPHERBLOB *pData,
	HANDLE *phSessionKey);

ULONG DEVAPI SKF_ExtECCEncrypt(
	DEVHANDLE hDev,
	ECCPUBLICKEYBLOB *pECCPubKeyBlob,
	BYTE *pbPlainText,
	ULONG ulPlainTextLen,
	ECCCIPHERBLOB *pCipherText);

ULONG DEVAPI SKF_ExtECCDecrypt(
	DEVHANDLE hDev,
	ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
	ECCCIPHERBLOB *pCipherText,
	BYTE *pbPlainText,
	ULONG *pulPlainTextLen);

ULONG DEVAPI SKF_ExtECCSign(
	DEVHANDLE hDev,
	ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
	BYTE *pbData,
	ULONG ulDataLen,
	ECCSIGNATUREBLOB *pSignature);

ULONG DEVAPI SKF_ExtECCVerify(
	DEVHANDLE hDev,
	ECCPUBLICKEYBLOB *pECCPubKeyBlob,
	BYTE *pbData,
	ULONG ulDataLen,
	ECCSIGNATUREBLOB *pSignature);

ULONG DEVAPI SKF_GenerateAgreementDataWithECC(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	ECCPUBLICKEYBLOB *pTempECCPubKeyBlob,
	BYTE *pbID,
	ULONG ulIDLen,
	HANDLE *phAgreementHandle);

ULONG DEVAPI SKF_GenerateAgreementDataAndKeyWithECC(
	HANDLE hContainer,
	ULONG ulAlgId,
	ECCPUBLICKEYBLOB *pSponsorECCPubKeyBlob,
	ECCPUBLICKEYBLOB *pSponsorTempECCPubKeyBlob,
	ECCPUBLICKEYBLOB *pTempECCPubKeyBlob,
	BYTE *pbID,
	ULONG ulIDLen,
	BYTE *pbSponsorID,
	ULONG ulSponsorIDLen,
	HANDLE *phKeyHandle);

ULONG DEVAPI SKF_GenerateKeyWithECC(
	HANDLE hAgreementHandle,
	ECCPUBLICKEYBLOB *pECCPubKeyBlob,
	ECCPUBLICKEYBLOB *pTempECCPubKeyBlob,
	BYTE *pbID,
	ULONG ulIDLen,
	HANDLE *phKeyHandle);

ULONG DEVAPI SKF_ImportSessionKey(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	BYTE *pbWrapedData,
	ULONG ulWrapedLen,
	HANDLE *phKey);

ULONG DEVAPI SKF_SetSymmKey(
	DEVHANDLE hDev,
	BYTE *pbKey,
	ULONG ulAlgID,
	HANDLE *phKey);

ULONG DEVAPI SKF_EncryptInit(
	HANDLE hKey,
	BLOCKCIPHERPARAM EncryptParam);

ULONG DEVAPI SKF_Encrypt(
	HANDLE hKey,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbEncryptedData,
	ULONG *pulEncryptedLen);

ULONG DEVAPI SKF_EncryptUpdate(
	HANDLE hKey,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbEncryptedData,
	ULONG *pulEncryptedLen);

ULONG DEVAPI SKF_EncryptFinal(
	HANDLE hKey,
	BYTE *pbEncryptedData,
	ULONG *pulEncryptedDataLen);

ULONG DEVAPI SKF_DecryptInit(
	HANDLE hKey,
	BLOCKCIPHERPARAM DecryptParam);

ULONG DEVAPI SKF_Decrypt(
	HANDLE hKey,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedLen,
	BYTE *pbData,
	ULONG *pulDataLen);

ULONG DEVAPI SKF_DecryptUpdate(
	HANDLE hKey,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedLen,
	BYTE *pbData,
	ULONG *pulDataLen);

ULONG DEVAPI SKF_DecryptFinal(
	HANDLE hKey,
	BYTE *pbDecryptedData,
	ULONG *pulDecryptedDataLen);

ULONG DEVAPI SKF_DigestInit(
	DEVHANDLE hDev,
	ULONG ulAlgID,
	ECCPUBLICKEYBLOB *pPubKey,
	BYTE *pbID,
	ULONG ulIDLen,
	HANDLE *phHash);

ULONG DEVAPI SKF_Digest(
	HANDLE hHash,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbHashData,
	ULONG *pulHashLen);

ULONG DEVAPI SKF_DigestUpdate(
	HANDLE hHash,
	BYTE *pbData,
	ULONG ulDataLen);

ULONG DEVAPI SKF_DigestFinal(
	HANDLE hHash,
	BYTE *pHashData,
	ULONG *pulHashLen);

ULONG DEVAPI SKF_MacInit(
	HANDLE hKey,
	BLOCKCIPHERPARAM *pMacParam,
	HANDLE *phMac);

ULONG DEVAPI SKF_Mac(
	HANDLE hMac,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbMacData,
	ULONG *pulMacLen);

ULONG DEVAPI SKF_MacUpdate(
	HANDLE hMac,
	BYTE *pbData,
	ULONG ulDataLen);

ULONG DEVAPI SKF_MacFinal(
	HANDLE hMac,
	BYTE *pbMacData,
	ULONG *pulMacDataLen);

ULONG DEVAPI SKF_CloseHandle(
	HANDLE hHandle);

#ifdef SKF_EXTEND_INTERFACE_WST
ULONG DEVAPI VDF_ImportSessionKeyWithSessionKey(
	DEVHANDLE hDev,
	ULONG ulAlgId,
	HANDLE hSessionKey,
	BLOCKCIPHERPARAM *pDecryptParam,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedLen,
	HANDLE *phKey);

ULONG DEVAPI VDF_SetPlaintKey(
	DEVHANDLE hDev,
	BYTE *pbKey,
	ULONG ulKeyLen,
	ULONG ulAlgID,
	HANDLE *phKey);


ULONG DEVAPI VDF_SetKeyWithEccOrSymm(
	DEVHANDLE hDev,
	HCONTAINER hContainer,
	ULONG ulAlgId,
	BOOL bWrapFlag,
	HANDLE hSessionKey,
	BLOCKCIPHERPARAM *pDecryptParam,
	BYTE *pbWrapedData,
	ULONG ulWrapedLen,
	HANDLE *phKey);


ULONG DEVAPI VDF_HmacInit(
	HANDLE hKey,
	ULONG ulKeyLen);

ULONG DEVAPI VDF_HmacDigest(
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbHmacData,
	ULONG *pulHmacLen);

ULONG DEVAPI VDF_HmacUpdate(
	BYTE *pbData,
	ULONG ulDataLen);

ULONG DEVAPI VDF_HmacFinal(
	BYTE *pHmacData,
	ULONG *pulHmacLen);

ULONG DEVAPI VDF_ImportSessionKeyWithEx (
	DEVHANDLE hDev,
	ULONG ulAlgId,
	HANDLE hsessionkey, 
	BLOCKCIPHERPARAM *pDecryptParam,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedLen,
	ULONG ulKeyLen,
	BYTE *pbData,
	ULONG *pulDataLen,
	HANDLE* phkey);

ULONG DEVAPI VDF_ExportSessionKeyWithSessionKey(
	DEVHANDLE hDev,
	HANDLE hprotectkey, 
	HANDLE hkey,
	BLOCKCIPHERPARAM *pEncryptParam,
	BYTE *pbOutData,
	ULONG *pulOutDataLen);

#endif

#ifdef SKF_EXTEND_INTERFACE_30KT
/*
1、明文导入签名/加密公私钥对到容器
函数名	SKF_ExtImportECCKeyPair
参数	hContainer	容器句柄
		bSignFlag	密钥类型：TRUE签名公私钥对；FALSE加密公私钥对
		pECCPubKeyBlob	公钥
		pECCPriKeyBlob	明文私钥
返回值	0	成功
		非0	失败
备注	无

*/

ULONG DEVAPI SKF_ExtImportECCKeyPair(
HCONTAINER hContainer, 
BOOL bSignFlag, 
ECCPUBLICKEYBLOB *pECCPubKeyBlob, 
ECCPRIVATEKEYBLOB *pECCPriKeyBlob);

/*
2、使用容器内加密私钥对密文解密并输出明文
函数名	SKF_ECCDecrypt
参数	hContainer	容器句柄
		pCipherText	待解密密文数据
		pbPlainText	明文数据输出buffer地址
		pulPlainTextLen	明文数据长度
返回值	0	成功
		非0	失败
备注	无


*/

ULONG DEVAPI SKF_ECCDecrypt(
HCONTAINER hContainer, 
ECCCIPHERBLOB *pCipherText, 
BYTE *pbPlainText, 
ULONG *pulPlainTextLen);



ULONG DEVAPI SKF_ExtSetSerialNum(
BYTE *pbSerialNum, 
ULONG ulSerialNumLen);


ULONG DEVAPI SKF_ExtGetSerialNum(
BYTE *pbSerialNum, 
ULONG ulSerialNumLen);

ULONG DEVAPI SKF_ExtSetUpdateFlag(
UINT offset,
BYTE *pbUpdateFlag, 
UINT ulUpdateFlagLen);

UINT DEVAPI SKF_ExtGetUpdateFlag(
UINT offset,
BYTE *pbUpdateFlag, 
ULONG ulUpdateFlagLen);

#endif


#if 1
/* SKF_FUNCTION_LIST is a structure holding a Cryptoki spec
 * version and pointers of appropriate types to all the
 * SKF functions */
typedef struct SKF_FUNCTION_LIST SKF_FUNCTION_LIST;

typedef SKF_FUNCTION_LIST SKF_PTR SKF_FUNCTION_LIST_PTR;

typedef SKF_FUNCTION_LIST_PTR SKF_PTR SKF_FUNCTION_LIST_PTR_PTR;

typedef ULONG DEVAPI (SKF_PTR C_SKF_GetFunctionList)
						(SKF_FUNCTION_LIST_PTR_PTR ppFunctionList);


typedef ULONG DEVAPI (SKF_PTR C_SKF_DevOpen)(
	ULONG DevType,
	LPSTR szDevName,
	void *pdevCfgPara);

typedef ULONG DEVAPI (SKF_PTR C_SKF_WaitForDevEvent)(
	LPSTR szDevName,
	ULONG *pulDevNameLen,
	ULONG *pulEvent);


typedef ULONG DEVAPI (SKF_PTR C_SKF_CancelWaitForDevEvent)(
	void);

typedef ULONG DEVAPI (SKF_PTR C_SKF_EnumDev)(
	BOOL bPresent,
	LPSTR szNameList,
	ULONG *pulSize);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ConnectDev)(
	LPSTR szName,
	DEVHANDLE *phDev);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DisConnectDev)(
	DEVHANDLE hDev);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GetDevState)(
	LPSTR szDevName,
	ULONG *pulDevState);

typedef ULONG DEVAPI (SKF_PTR C_SKF_SetLabel)(
	DEVHANDLE hDev,
	LPSTR szLabel);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GetDevInfo)(
	DEVHANDLE hDev,
	DEVINFO *pDevInfo);

typedef ULONG DEVAPI (SKF_PTR C_SKF_LockDev)(
	DEVHANDLE hDev,
	ULONG ulTimeOut);

typedef ULONG DEVAPI (SKF_PTR C_SKF_UnlockDev)(
	DEVHANDLE hDev);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DevCmdTransmit)(
	DEVHANDLE hDev,
	BYTE *pbCommand,
	ULONG ulCommandLen,
	BYTE *pbData,
	ULONG *pulDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ChangeDevAuthKey	)(
	DEVHANDLE hDev,
	BYTE *pbKeyValue,
	ULONG ulKeyLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DevAuth)(
	DEVHANDLE hDev,
	BYTE *pbAuthData,
	ULONG ulLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ChangePIN)(
	HAPPLICATION hApplication,
	ULONG ulPINType,
	LPSTR szOldPin,
	LPSTR szNewPin,
	ULONG *pulRetryCount);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GetPINInfo)(
	HAPPLICATION hApplication,
	ULONG ulPINType,
	ULONG *pulMaxRetryCount,
	ULONG *pulRemainRetryCount,
	BOOL *pbDefaultPin);

typedef ULONG DEVAPI (SKF_PTR C_SKF_VerifyPIN)(
	HAPPLICATION hApplication,
	ULONG ulPINType,
	LPSTR szPIN,
	ULONG *pulRetryCount);

typedef ULONG DEVAPI (SKF_PTR C_SKF_UnblockPIN)(
	HAPPLICATION hApplication,
	LPSTR szAdminPIN,
	LPSTR szNewUserPIN,
	ULONG *pulRetryCount);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ClearSecureState)(
	HAPPLICATION hApplication);

typedef ULONG DEVAPI (SKF_PTR C_SKF_CreateApplication)(
	DEVHANDLE hDev,
	LPSTR szAppName,
	LPSTR szAdminPin,
	DWORD dwAdminPinRetryCount,
	LPSTR szUserPin,
	DWORD dwUserPinRetryCount,
	DWORD dwCreateFileRights,
	HAPPLICATION *phApplication);

typedef ULONG DEVAPI (SKF_PTR C_SKF_EnumApplication)(
	DEVHANDLE hDev,
	LPSTR szAppName,
	ULONG *pulSize);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DeleteApplication)(
	DEVHANDLE hDev,
	LPSTR szAppName);

typedef ULONG DEVAPI (SKF_PTR C_SKF_OpenApplication)(
	DEVHANDLE hDev,
	LPSTR szAppName,
	HAPPLICATION *phApplication);

typedef ULONG DEVAPI (SKF_PTR C_SKF_CloseApplication)(
	HAPPLICATION hApplication);

typedef ULONG DEVAPI (SKF_PTR C_SKF_CreateFile)(
	HAPPLICATION hApplication,
	LPSTR szFileName,
	ULONG ulFileSize,
	ULONG ulReadRights,
	ULONG ulWriteRights);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DeleteFile)(
	HAPPLICATION hApplication,
	LPSTR szFileName);

typedef ULONG DEVAPI (SKF_PTR C_SKF_EnumFiles)(
	HAPPLICATION hApplication,
	LPSTR szFileList,
	ULONG *pulSize);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GetFileInfo)(
	HAPPLICATION hApplication,
	LPSTR szFileName,
	FILEATTRIBUTE *pFileInfo);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ReadFile)(
	HAPPLICATION hApplication,
	LPSTR szFileName,
	ULONG ulOffset,
	ULONG ulSize,
	BYTE *pbOutData,
	ULONG *pulOutLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_WriteFile)(
	HAPPLICATION hApplication,
	LPSTR szFileName,
	ULONG ulOffset,
	BYTE *pbData,
	ULONG ulSize);

typedef ULONG DEVAPI (SKF_PTR C_SKF_CreateContainer)(
	HAPPLICATION hApplication,
	LPSTR szContainerName,
	HCONTAINER *phContainer);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DeleteContainer)(
	HAPPLICATION hApplication,
	LPSTR szContainerName);

typedef ULONG DEVAPI (SKF_PTR C_SKF_EnumContainer)(
	HAPPLICATION hApplication,
	LPSTR szContainerName,
	ULONG *pulSize);

typedef ULONG DEVAPI (SKF_PTR C_SKF_OpenContainer)(
	HAPPLICATION hApplication,
	LPSTR szContainerName,
	HCONTAINER *phContainer);

typedef ULONG DEVAPI (SKF_PTR C_SKF_CloseContainer)(
	HCONTAINER hContainer);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GetContainerType)(
	HCONTAINER hContainer,
	ULONG *pulContainerType);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ImportCertificate)(
	HCONTAINER hContainer,
	BOOL bExportSignKey,
	BYTE *pbCert,
	ULONG ulCertLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ExportCertificate)(
	HCONTAINER hContainer,
	BOOL bSignFlag,
	BYTE *pbCert,
	ULONG *pulCertLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ExportPublicKey)(
	HCONTAINER hContainer,
	BOOL bSignFlag,
	BYTE *pbBlob,
	ULONG *pulBlobLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DataTransfer)(
	DEVHANDLE hDev,
	BYTE *pSrcBuf,
	BYTE *pDstBuf,
	ULONG ulDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GenRandom)(
	DEVHANDLE hDev,
	BYTE *pbRandom,
	ULONG ulRandomLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GenExtRSAKey)(
	DEVHANDLE hDev,
	ULONG ulBitsLen,
	RSAPRIVATEKEYBLOB *pBlob);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GenRSAKeyPair)(
	HCONTAINER hContainer,
	ULONG ulBitsLen,
	RSAPUBLICKEYBLOB *pBlob);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ImportRSAKeyPair)(
	HCONTAINER hContainer,
	ULONG ulSymAlgId,
	BYTE *pbWrappedKey,
	ULONG ulWrappedKeyLen,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_RSASignData)(
	HCONTAINER hContainer,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbSignature,
	ULONG *pulSignLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_RSAVerify)(
	DEVHANDLE hDev,
	RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbSignature,
	ULONG ulSignLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_RSAExportSessionKey)(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	RSAPUBLICKEYBLOB *pPubKey,
	BYTE *pbData,
	ULONG *pulDataLen,
	HANDLE *phSessionKey);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ExtRSAPubKeyOperation)(
	DEVHANDLE hDev,
	RSAPUBLICKEYBLOB *pRSAPubKeyBlob,
	BYTE *pbInput,
	ULONG ulInputLen,
	BYTE *pbOutput,
	ULONG *pulOutputLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ExtRSAPriKeyOperation)(
	DEVHANDLE hDev,
	RSAPRIVATEKEYBLOB *pRSAPriKeyBlob,
	BYTE *pbInput,
	ULONG ulInputLen,
	BYTE *pbOutput,
	ULONG *pulOutputLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GenECCKeyPair)(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	ECCPUBLICKEYBLOB *pBlob);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ImportECCKeyPair)(
	HCONTAINER hContainer,
	ENVELOPEDKEYBLOB *pEnvelopedKeyBlob);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ECCSignData)(
	HCONTAINER hContainer,
	BYTE *pbDigest,
	ULONG ulDigestLen,
	ECCSIGNATUREBLOB *pSignature);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ECCVerify)(
	DEVHANDLE hDev,
	ECCPUBLICKEYBLOB *pECCPubKeyBlob,
	BYTE *pbData,
	ULONG ulDataLen,
	ECCSIGNATUREBLOB *pSignature);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ECCExportSessionKey)(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	ECCPUBLICKEYBLOB *pPubKey,
	ECCCIPHERBLOB *pData,
	HANDLE *phSessionKey);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ExtECCEncrypt)(
	DEVHANDLE hDev,
	ECCPUBLICKEYBLOB *pECCPubKeyBlob,
	BYTE *pbPlainText,
	ULONG ulPlainTextLen,
	ECCCIPHERBLOB *pCipherText);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ExtECCDecrypt)(
	DEVHANDLE hDev,
	ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
	ECCCIPHERBLOB *pCipherText,
	BYTE *pbPlainText,
	ULONG *pulPlainTextLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ExtECCSign)(
	DEVHANDLE hDev,
	ECCPRIVATEKEYBLOB *pECCPriKeyBlob,
	BYTE *pbData,
	ULONG ulDataLen,
	ECCSIGNATUREBLOB *pSignature);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ExtECCVerify)(
	DEVHANDLE hDev,
	ECCPUBLICKEYBLOB *pECCPubKeyBlob,
	BYTE *pbData,
	ULONG ulDataLen,
	ECCSIGNATUREBLOB *pSignature);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GenerateAgreementDataWithECC)(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	ECCPUBLICKEYBLOB *pTempECCPubKeyBlob,
	BYTE *pbID,
	ULONG ulIDLen,
	HANDLE *phAgreementHandle);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GenerateAgreementDataAndKeyWithECC)(
	HANDLE hContainer,
	ULONG ulAlgId,
	ECCPUBLICKEYBLOB *pSponsorECCPubKeyBlob,
	ECCPUBLICKEYBLOB *pSponsorTempECCPubKeyBlob,
	ECCPUBLICKEYBLOB *pTempECCPubKeyBlob,
	BYTE *pbID,
	ULONG ulIDLen,
	BYTE *pbSponsorID,
	ULONG ulSponsorIDLen,
	HANDLE *phKeyHandle);

typedef ULONG DEVAPI (SKF_PTR C_SKF_GenerateKeyWithECC)(
	HANDLE hAgreementHandle,
	ECCPUBLICKEYBLOB *pECCPubKeyBlob,
	ECCPUBLICKEYBLOB *pTempECCPubKeyBlob,
	BYTE *pbID,
	ULONG ulIDLen,
	HANDLE *phKeyHandle);

typedef ULONG DEVAPI (SKF_PTR C_SKF_ImportSessionKey)(
	HCONTAINER hContainer,
	ULONG ulAlgId,
	BYTE *pbWrapedData,
	ULONG ulWrapedLen,
	HANDLE *phKey);

typedef ULONG DEVAPI (SKF_PTR C_SKF_SetSymmKey)(
	DEVHANDLE hDev,
	BYTE *pbKey,
	ULONG ulAlgID,
	HANDLE *phKey);

typedef ULONG DEVAPI (SKF_PTR C_SKF_EncryptInit)(
	HANDLE hKey,
	BLOCKCIPHERPARAM EncryptParam);

typedef ULONG DEVAPI (SKF_PTR C_SKF_Encrypt)(
	HANDLE hKey,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbEncryptedData,
	ULONG *pulEncryptedLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_EncryptUpdate)(
	HANDLE hKey,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbEncryptedData,
	ULONG *pulEncryptedLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_EncryptFinal)(
	HANDLE hKey,
	BYTE *pbEncryptedData,
	ULONG *pulEncryptedDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DecryptInit)(
	HANDLE hKey,
	BLOCKCIPHERPARAM DecryptParam);

typedef ULONG DEVAPI (SKF_PTR C_SKF_Decrypt)(
	HANDLE hKey,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedLen,
	BYTE *pbData,
	ULONG *pulDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DecryptUpdate)(
	HANDLE hKey,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedLen,
	BYTE *pbData,
	ULONG *pulDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DecryptFinal)(
	HANDLE hKey,
	BYTE *pbDecryptedData,
	ULONG *pulDecryptedDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DigestInit)(
	DEVHANDLE hDev,
	ULONG ulAlgID,
	ECCPUBLICKEYBLOB *pPubKey,
	BYTE *pbID,
	ULONG ulIDLen,
	HANDLE *phHash);

typedef ULONG DEVAPI (SKF_PTR C_SKF_Digest)(
	HANDLE hHash,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbHashData,
	ULONG *pulHashLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DigestUpdate)(
	HANDLE hHash,
	BYTE *pbData,
	ULONG ulDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_DigestFinal)(
	HANDLE hHash,
	BYTE *pHashData,
	ULONG *pulHashLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_MacInit)(
	HANDLE hKey,
	BLOCKCIPHERPARAM *pMacParam,
	HANDLE *phMac);

typedef ULONG DEVAPI (SKF_PTR C_SKF_Mac)(
	HANDLE hMac,
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbMacData,
	ULONG *pulMacLen);

typedef ULONG DEVAPI(SKF_PTR C_SKF_MacUpdate)(
	HANDLE hMac,
	BYTE *pbData,
	ULONG ulDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_MacFinal)(
	HANDLE hMac,
	BYTE *pbMacData,
	ULONG *pulMacDataLen);

typedef ULONG DEVAPI (SKF_PTR C_SKF_CloseHandle)(
	HANDLE hHandle);


#ifdef SKF_EXTEND_INTERFACE_WST

typedef ULONG DEVAPI (SKF_PTR C_VDF_ImportSessionKeyWithSessionKey)(
	DEVHANDLE hDev,
	ULONG ulAlgId,
	HANDLE hSessionKey,
	BLOCKCIPHERPARAM *pDecryptParam,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedLen,
	HANDLE *phKey);

typedef ULONG DEVAPI (SKF_PTR C_VDF_SetPlaintKey)(
	DEVHANDLE hDev,
	BYTE *pbKey,
	ULONG ulKeyLen,
	ULONG ulAlgID,
	HANDLE *phKey);


typedef ULONG DEVAPI (SKF_PTR C_VDF_SetKeyWithEccOrSymm)(
	DEVHANDLE hDev,
	HCONTAINER hContainer,
	ULONG ulAlgId,
	BOOL bWrapFlag,
	HANDLE hSessionKey,
	BLOCKCIPHERPARAM *pDecryptParam,
	BYTE *pbWrapedData,
	ULONG ulWrapedLen,
	HANDLE *phKey);

typedef ULONG DEVAPI (SKF_PTR C_VDF_HmacInit)(
	HANDLE hKey,
	ULONG ulKeyLen);

typedef ULONG DEVAPI (SKF_PTR C_VDF_HmacDigest)(
	BYTE *pbData,
	ULONG ulDataLen,
	BYTE *pbHmacData,
	ULONG *pulHmacLen);

typedef ULONG DEVAPI (SKF_PTR C_VDF_HmacUpdate)(
	BYTE *pbData,
	ULONG ulDataLen);

typedef ULONG DEVAPI (SKF_PTR C_VDF_HmacFinal)(
	BYTE *pHmacData,
	ULONG *pulHmacLen);

typedef ULONG DEVAPI (SKF_PTR C_VDF_ImportSessionKeyWithEx)(
	DEVHANDLE hDev,
	ULONG ulAlgId,
	HANDLE hsessionkey, 
	BLOCKCIPHERPARAM *pDecryptParam,
	BYTE *pbEncryptedData,
	ULONG ulEncryptedLen,
	ULONG ulKeyLen,
	BYTE *pbData,
	ULONG *pulDataLen,
	HANDLE* phkey);

typedef ULONG DEVAPI (SKF_PTR C_VDF_ExportSessionKeyWithSessionKey)(
	DEVHANDLE hDev,
	HANDLE hprotectkey, 
	HANDLE hkey,
	BLOCKCIPHERPARAM *pEncryptParam,
	BYTE *pbOutData,
	ULONG *pulOutDataLen);


#endif

struct SKF_FUNCTION_LIST {
	C_SKF_GetFunctionList SKF_GetFunctionList;
	C_SKF_DevOpen SKF_DevOpen;
	C_SKF_WaitForDevEvent SKF_WaitForDevEvent;
	C_SKF_CancelWaitForDevEvent SKF_CancelWaitForDevEvent;
	C_SKF_EnumDev SKF_EnumDev;
	C_SKF_ConnectDev SKF_ConnectDev;
	C_SKF_DisConnectDev SKF_DisConnectDev;
	C_SKF_GetDevState SKF_GetDevState;
	C_SKF_SetLabel SKF_SetLabel;
	C_SKF_GetDevInfo SKF_GetDevInfo;
	C_SKF_LockDev SKF_LockDev;
	C_SKF_UnlockDev SKF_UnlockDev;
	C_SKF_DevCmdTransmit SKF_DevCmdTransmit;
	C_SKF_ChangeDevAuthKey SKF_ChangeDevAuthKey;
	C_SKF_DevAuth SKF_DevAuth;
	C_SKF_ChangePIN SKF_ChangePIN;
	C_SKF_GetPINInfo SKF_GetPINInfo;
	C_SKF_VerifyPIN SKF_VerifyPIN;
	C_SKF_UnblockPIN SKF_UnblockPIN;
	C_SKF_ClearSecureState SKF_ClearSecureState;
	C_SKF_CreateApplication SKF_CreateApplication;
	C_SKF_EnumApplication SKF_EnumApplication;
	C_SKF_DeleteApplication SKF_DeleteApplication;
	C_SKF_OpenApplication SKF_OpenApplication;
	C_SKF_CloseApplication SKF_CloseApplication;
	C_SKF_CreateFile SKF_CreateFile;
	C_SKF_DeleteFile SKF_DeleteFile;
	C_SKF_EnumFiles SKF_EnumFiles;
	C_SKF_GetFileInfo SKF_GetFileInfo;
	C_SKF_ReadFile SKF_ReadFile;
	C_SKF_WriteFile SKF_WriteFile;
	C_SKF_CreateContainer SKF_CreateContainer;
	C_SKF_DeleteContainer SKF_DeleteContainer;
	C_SKF_EnumContainer SKF_EnumContainer;
	C_SKF_OpenContainer SKF_OpenContainer;
	C_SKF_CloseContainer SKF_CloseContainer;
	C_SKF_GetContainerType SKF_GetContainerType;
	C_SKF_ImportCertificate SKF_ImportCertificate;
	C_SKF_ExportCertificate SKF_ExportCertificate;
	C_SKF_ExportPublicKey SKF_ExportPublicKey;
	C_SKF_DataTransfer SKF_DataTransfer;
	C_SKF_GenRandom SKF_GenRandom;
	C_SKF_GenExtRSAKey SKF_GenExtRSAKey;
	C_SKF_GenRSAKeyPair SKF_GenRSAKeyPair;
	C_SKF_ImportRSAKeyPair SKF_ImportRSAKeyPair;
	C_SKF_RSASignData SKF_RSASignData;
	C_SKF_RSAVerify SKF_RSAVerify;
	C_SKF_RSAExportSessionKey SKF_RSAExportSessionKey;
	C_SKF_ExtRSAPubKeyOperation SKF_ExtRSAPubKeyOperation;
	C_SKF_ExtRSAPriKeyOperation SKF_ExtRSAPriKeyOperation;
	C_SKF_GenECCKeyPair SKF_GenECCKeyPair;
	C_SKF_ImportECCKeyPair SKF_ImportECCKeyPair;
	C_SKF_ECCSignData SKF_ECCSignData;
	C_SKF_ECCVerify SKF_ECCVerify;
	C_SKF_ECCExportSessionKey SKF_ECCExportSessionKey;
	C_SKF_ExtECCEncrypt SKF_ExtECCEncrypt;
	C_SKF_ExtECCDecrypt SKF_ExtECCDecrypt;
	C_SKF_ExtECCSign SKF_ExtECCSign;
	C_SKF_ExtECCVerify SKF_ExtECCVerify;
	C_SKF_GenerateAgreementDataWithECC SKF_GenerateAgreementDataWithECC;
	C_SKF_GenerateAgreementDataAndKeyWithECC SKF_GenerateAgreementDataAndKeyWithECC;
	C_SKF_GenerateKeyWithECC SKF_GenerateKeyWithECC;
	C_SKF_ImportSessionKey SKF_ImportSessionKey;
	C_SKF_SetSymmKey SKF_SetSymmKey;
	C_SKF_EncryptInit SKF_EncryptInit;
	C_SKF_Encrypt SKF_Encrypt;
	C_SKF_EncryptUpdate SKF_EncryptUpdate;
	C_SKF_EncryptFinal SKF_EncryptFinal;
	C_SKF_DecryptInit SKF_DecryptInit;
	C_SKF_Decrypt SKF_Decrypt;
	C_SKF_DecryptUpdate SKF_DecryptUpdate;
	C_SKF_DecryptFinal SKF_DecryptFinal;
	C_SKF_DigestInit SKF_DigestInit;
	C_SKF_Digest SKF_Digest;
	C_SKF_DigestUpdate SKF_DigestUpdate;
	C_SKF_DigestFinal SKF_DigestFinal;
	C_SKF_MacInit SKF_MacInit;
	C_SKF_Mac SKF_Mac;
	C_SKF_MacUpdate SKF_MacUpdate;
	C_SKF_MacFinal SKF_MacFinal;
	C_SKF_CloseHandle SKF_CloseHandle;
#ifdef SKF_EXTEND_INTERFACE_WST
	C_VDF_ImportSessionKeyWithSessionKey VDF_ImportSessionKeyWithSessionKey; 
	C_VDF_SetPlaintKey VDF_SetPlaintKey;
	C_VDF_SetKeyWithEccOrSymm VDF_SetKeyWithEccOrSymm;
	C_VDF_HmacInit VDF_HmacInit;
	C_VDF_HmacDigest VDF_HmacDigest;
	C_VDF_HmacUpdate VDF_HmacUpdate;
	C_VDF_HmacFinal VDF_HmacFinal;
	C_VDF_ImportSessionKeyWithEx VDF_ImportSessionKeyWithEx;
	C_VDF_ExportSessionKeyWithSessionKey VDF_ExportSessionKeyWithSessionKey;
	
#endif
};

#endif

#ifdef __cplusplus
}
#endif
#endif
