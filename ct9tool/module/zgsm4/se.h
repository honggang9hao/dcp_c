#ifndef HEADER_SE_H
#define HEADER_SE_H

#if defined(__cplusplus)
extern "C"
{
#endif

    typedef enum _tms_pad_type_
    {
        PAD_PKCS1 = 0,
        PAD_MAX
    } tms_pad_type;

    typedef enum _tms_curve_param_
    {
        NIST_P256 = 0,
        BRAINPOOL_256
    } tms_curve_param;

/*SE function*/
#define _T9_DECLARE_FUNCTION(name, args) \
    typedef int(*t9_##name) args;        \
    int name args

    _T9_DECLARE_FUNCTION(tms_initialize, (char *dev_name, unsigned char deleteFlag));
    _T9_DECLARE_FUNCTION(tms_finalize, (void));

    _T9_DECLARE_FUNCTION(tms_get_version, (unsigned char *ver, unsigned int *ver_len));
    _T9_DECLARE_FUNCTION(tms_get_rand, (unsigned char *rand, unsigned int rand_len));
    _T9_DECLARE_FUNCTION(tms_write_data, (unsigned char *data, unsigned int data_off, unsigned int data_len));
    //_T9_DECLARE_FUNCTION (tms_write_data_ext, (unsigned short fid,unsigned char *data, unsigned int data_off, unsigned int data_len));

    _T9_DECLARE_FUNCTION(tms_read_data, (unsigned char *data, unsigned int data_off, unsigned int data_len));
    //_T9_DECLARE_FUNCTION (tms_read_data_ext, (unsigned short fid,unsigned char *data, unsigned int data_off, unsigned int data_len));

    _T9_DECLARE_FUNCTION(tms_sm2_genkeypair, (unsigned short sm2ID));
    _T9_DECLARE_FUNCTION(tms_sm2_import_pubkey, (unsigned short sm2ID, unsigned char *pub_key, unsigned int pub_key_len));
    _T9_DECLARE_FUNCTION(tms_sm2_import_prikey, (unsigned short sm2ID, unsigned char *pri_key, unsigned int pri_key_len));
    _T9_DECLARE_FUNCTION(tms_sm2_export_pubkey, (unsigned short sm2ID, unsigned char *pub_key, unsigned int *pub_key_len));
    _T9_DECLARE_FUNCTION(tms_sm2_encrypt, (unsigned char *data, unsigned int data_len, unsigned char *encrypted_data, unsigned int *encrypted_data_len, unsigned short sm2ID));
    _T9_DECLARE_FUNCTION(tms_sm2_decrypt, (unsigned char *data, unsigned int data_len, unsigned char *decrypted_data, unsigned int *decrypted_data_len, unsigned short sm2ID));
    _T9_DECLARE_FUNCTION(tms_sm2_with_sm3_signature, (unsigned char *data, unsigned int data_len, unsigned char *sign_data, unsigned int *sign_data_len, unsigned short sm2ID, unsigned char userid[16]));
    _T9_DECLARE_FUNCTION(tms_sm2_with_sm3_verify, (unsigned char *data, unsigned int data_len, unsigned char *sign_data, unsigned int sign_data_len, unsigned short sm2ID, unsigned char userid[16]));
    _T9_DECLARE_FUNCTION(tms_sm2_signature, (unsigned char *digest, unsigned int digest_len, unsigned char *sign_data, unsigned int *sign_data_len, unsigned short sm2ID));
    _T9_DECLARE_FUNCTION(tms_sm2_verify, (unsigned char *digest, unsigned int digest_len, unsigned char *sign_data, unsigned int sign_data_len, unsigned short sm2ID));
    _T9_DECLARE_FUNCTION(tms_sm2_ext_encrypt, (unsigned char *data, unsigned int data_len, unsigned char *encrypted_data, unsigned int *encrypted_data_len, unsigned char *pub_key, unsigned int pub_key_len));
    _T9_DECLARE_FUNCTION(tms_sm2_ext_decrypt, (unsigned char *data, unsigned int data_len, unsigned char *decrypted_data, unsigned int *decrypted_data_len, unsigned char *pri_key, unsigned int pri_key_len));
    _T9_DECLARE_FUNCTION(tms_sm2_ext_signature, (unsigned char *digest, unsigned int digest_len, unsigned char *sign_data, unsigned int *sign_data_len, unsigned char *pri_key, unsigned int pri_key_len));
    _T9_DECLARE_FUNCTION(tms_sm2_ext_verify, (unsigned char *digest, unsigned int digest_len, unsigned char *sign_data, unsigned int sign_data_len, unsigned char *pub_key, unsigned int pub_key_len));

    _T9_DECLARE_FUNCTION(tms_rsa_genkeypair, (unsigned short rsaID));
    _T9_DECLARE_FUNCTION(tms_rsa_import_pubkey, (unsigned short rsaID, unsigned char *modulus, unsigned int modulus_len));
    _T9_DECLARE_FUNCTION(tms_rsa_import_prikey, (unsigned short rsaID, unsigned char *pri_crt_key, unsigned int pri_crt_key_len));
    _T9_DECLARE_FUNCTION(tms_rsa_export_pubkey, (unsigned short rsaID, unsigned char *modulus, unsigned int *modulus_len));
    _T9_DECLARE_FUNCTION(tms_rsa_encrypt, (unsigned char *data, unsigned int data_len, unsigned char *encrypted_data, unsigned int *encrypted_data_len, unsigned short rsaID, tms_pad_type padding));
    _T9_DECLARE_FUNCTION(tms_rsa_decrypt, (unsigned char *data, unsigned int data_len, unsigned char *decrypted_data, unsigned int *decrypted_data_len, unsigned short rsaID, tms_pad_type padding));
    _T9_DECLARE_FUNCTION(tms_rsa_signature, (unsigned char *data, unsigned int data_len, unsigned char *sign_data, unsigned int *sign_data_len, unsigned short rsaID, tms_pad_type padding));
    _T9_DECLARE_FUNCTION(tms_rsa_verify, (unsigned char *data, unsigned int data_len, unsigned char *sign_data, unsigned int sign_data_len, unsigned short rsaID, tms_pad_type padding));

    _T9_DECLARE_FUNCTION(tms_ecc_genkeypair, (unsigned short eccID, tms_curve_param curve));
    _T9_DECLARE_FUNCTION(tms_ecc_import_pubkey, (unsigned short eccID, unsigned char *pub_key, unsigned int pub_key_len, tms_curve_param curve));
    _T9_DECLARE_FUNCTION(tms_ecc_import_prikey, (unsigned short eccID, unsigned char *pri_key, unsigned int pri_key_len, tms_curve_param curve));
    _T9_DECLARE_FUNCTION(tms_ecc_export_pubkey, (unsigned short eccID, unsigned char *pub_key, unsigned int *pub_key_len));
    _T9_DECLARE_FUNCTION(tms_ecc_signature, (unsigned char *data, unsigned int data_len, unsigned char *sign_data, unsigned int *sign_data_len, unsigned short eccID));
    _T9_DECLARE_FUNCTION(tms_ecc_verify, (unsigned char *data, unsigned int data_len, unsigned char *sign_data, unsigned int sign_data_len, unsigned short eccID));

    _T9_DECLARE_FUNCTION(tms_sm4_genkey, (unsigned short keyid));
    _T9_DECLARE_FUNCTION(tms_sm4_import_key, (unsigned char *keyval, unsigned int key_len, unsigned short keyid));
    _T9_DECLARE_FUNCTION(tms_sm4_init_ext, (unsigned char *key_val, unsigned int key_len, unsigned char *iv_val, unsigned int iv_len, unsigned int enc));
    _T9_DECLARE_FUNCTION(tms_sm4_init, (unsigned short keyid, unsigned char *iv_val, unsigned int iv_len, unsigned int enc));
    _T9_DECLARE_FUNCTION(tms_sm4_update, (unsigned char *indata, unsigned int indata_len, unsigned char *outdata, unsigned int *outdata_len));
    _T9_DECLARE_FUNCTION(tms_sm4_final, (unsigned char *indata, unsigned int indata_len, unsigned char *outdata, unsigned int *outdata_len));

    _T9_DECLARE_FUNCTION(tms_aes_genkey, (unsigned short keyid, unsigned int aes_bit_len));
    _T9_DECLARE_FUNCTION(tms_aes_import_key, (unsigned char *keyval, unsigned int key_len, unsigned short keyid));
    _T9_DECLARE_FUNCTION(tms_aes_init_ext, (unsigned char *key_val, unsigned int key_len, unsigned char *iv_val, unsigned int iv_len, unsigned int enc));
    _T9_DECLARE_FUNCTION(tms_aes_init, (unsigned short keyid, unsigned char *iv_val, unsigned int iv_len, unsigned int enc));
    _T9_DECLARE_FUNCTION(tms_aes_update, (unsigned char *indata, unsigned int indata_len, unsigned char *outdata, unsigned int *outdata_len));
    _T9_DECLARE_FUNCTION(tms_aes_final, (unsigned char *indata, unsigned int indata_len, unsigned char *outdata, unsigned int *outdata_len));

    _T9_DECLARE_FUNCTION(tms_sm3_init, (void));
    _T9_DECLARE_FUNCTION(tms_sm3_update, (unsigned char *data, unsigned int data_len));
    _T9_DECLARE_FUNCTION(tms_sm3_final, (unsigned char *data, unsigned int data_len, unsigned char *hash, unsigned int *hash_len));
    _T9_DECLARE_FUNCTION(tms_sm3, (unsigned char *data, unsigned int data_len, unsigned char *hash, unsigned int *hash_len));

    _T9_DECLARE_FUNCTION(tms_sha256_init, (void));
    _T9_DECLARE_FUNCTION(tms_sha256_update, (unsigned char *data, unsigned int data_len));
    _T9_DECLARE_FUNCTION(tms_sha256_final, (unsigned char *data, unsigned int data_len, unsigned char *hash, unsigned int *hash_len));
    _T9_DECLARE_FUNCTION(tms_sha256, (unsigned char *data, unsigned int data_len, unsigned char *hash, unsigned int *hash_len));
    _T9_DECLARE_FUNCTION(tms_kdf_hmac_sha256, (unsigned int rootkeyid, unsigned char *salt, unsigned int saltlen, unsigned char *info, unsigned int info_len, unsigned int sessionkeyid));

    _T9_DECLARE_FUNCTION(tms_get_keyfile_status, (unsigned short fileID, unsigned char algtype));
    struct tms_function_list
    {
        t9_tms_initialize tms_initialize;
        t9_tms_finalize tms_finalize;
        t9_tms_get_version tms_get_version;
        t9_tms_get_rand tms_get_rand;
        t9_tms_write_data tms_write_data;
        //   t9_tms_write_data_ext tms_write_data_ext;
        t9_tms_read_data tms_read_data;
        // t9_tms_read_data_ext tms_read_data_ext;
        t9_tms_sm2_genkeypair tms_sm2_genkeypair;
        t9_tms_sm2_import_pubkey tms_sm2_import_pubkey;
        t9_tms_sm2_import_prikey tms_sm2_import_prikey;
        t9_tms_sm2_export_pubkey tms_sm2_export_pubkey;
        t9_tms_sm2_encrypt tms_sm2_encrypt;
        t9_tms_sm2_decrypt tms_sm2_decrypt;
        t9_tms_sm2_with_sm3_signature tms_sm2_with_sm3_signature;
        t9_tms_sm2_with_sm3_verify tms_sm2_with_sm3_verify;
        t9_tms_sm2_signature tms_sm2_signature;
        t9_tms_sm2_verify tms_sm2_verify;
        t9_tms_sm2_ext_encrypt tms_sm2_ext_encrypt;
        t9_tms_sm2_ext_decrypt tms_sm2_ext_decrypt;
        t9_tms_sm2_ext_signature tms_sm2_ext_signature;
        t9_tms_sm2_ext_verify tms_sm2_ext_verify;
        t9_tms_rsa_genkeypair tms_rsa_genkeypair;
        t9_tms_rsa_import_pubkey tms_rsa_import_pubkey;
        t9_tms_rsa_import_prikey tms_rsa_import_prikey;
        t9_tms_rsa_export_pubkey tms_rsa_export_pubkey;
        t9_tms_rsa_encrypt tms_rsa_encrypt;
        t9_tms_rsa_decrypt tms_rsa_decrypt;
        t9_tms_rsa_signature tms_rsa_signature;
        t9_tms_rsa_verify tms_rsa_verify;
        t9_tms_ecc_genkeypair tms_ecc_genkeypair;
        t9_tms_ecc_import_pubkey tms_ecc_import_pubkey;
        t9_tms_ecc_import_prikey tms_ecc_import_prikey;
        t9_tms_ecc_export_pubkey tms_ecc_export_pubkey;
        t9_tms_ecc_signature tms_ecc_signature;
        t9_tms_ecc_verify tms_ecc_verify;
        t9_tms_sm4_genkey tms_sm4_genkey;
        t9_tms_sm4_import_key tms_sm4_import_key;
        t9_tms_sm4_init_ext tms_sm4_init_ext;
        t9_tms_sm4_init tms_sm4_init;
        t9_tms_sm4_update tms_sm4_update;
        t9_tms_sm4_final tms_sm4_final;
        t9_tms_aes_genkey tms_aes_genkey;
        t9_tms_aes_import_key tms_aes_import_key;
        t9_tms_aes_init_ext tms_aes_init_ext;
        t9_tms_aes_init tms_aes_init;
        t9_tms_aes_update tms_aes_update;
        t9_tms_aes_final tms_aes_final;
        t9_tms_sm3_init tms_sm3_init;
        t9_tms_sm3_update tms_sm3_update;
        t9_tms_sm3_final tms_sm3_final;
        t9_tms_sm3 tms_sm3;
        t9_tms_sha256_init tms_sha256_init;
        t9_tms_sha256_update tms_sha256_update;
        t9_tms_sha256_final tms_sha256_final;
        t9_tms_sha256 tms_sha256;
        t9_tms_kdf_hmac_sha256 tms_kdf_hmac_sha256;
        t9_tms_get_keyfile_status tms_get_keyfile_status;
    };

    typedef struct tms_function_list TMS_FUNCTION_LIST;
    typedef struct tms_function_list *TMS_FUNCTION_LIST_PTR;
    typedef struct tms_function_list **TMS_FUNCTION_LIST_PTR_PTR;

    extern TMS_FUNCTION_LIST t9_function_list;

    int tms_get_functionlist(TMS_FUNCTION_LIST_PTR_PTR ppFunctionList);

    //��Ҫ�ͻ�ʵ��CS����������
    //extern void set_spi_cs_pull(void(*pull_up)(void),  void(*pull_down)(void));

#if defined(__cplusplus)
}
#endif

#endif /*!HEADER_SE_H*/
