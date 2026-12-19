#include <string.h>

#include <pspsdk.h>

#include <psppayloadex.h>
#include <cfwmacros.h>
#include <sysreg.h>
#include <kirk.h>
#include <syscon.h>
#include <comms.h>
#include <fat.h>
#include <gpio.h>

#ifdef DEBUG
#include "printf.h"
#include "uart.h"
#endif

#if (PSP_FW == 401)
#ifndef MSIPL
#error 4.01 is supported only for Memory Stick IPL
#endif
#include "fw401.h"
#if IPL_02G
extern void *seed_key_401[];
#endif
#elif (PSP_FW == 420 || PSP_FW == 421)
#ifndef MSIPL
#error 4.20/4.21 is supported only for Memory Stick IPL
#endif
#include "fw420.h"
#if IPL_02G || IPL_03G
extern void *seed_key_420[];
#endif
#elif (PSP_FW == 620)
#ifndef MSIPL
#error 6.20 is supported only for Memory Stick IPL
#endif
#include "fw620.h"
#elif (PSP_FW == 639)
#ifndef MSIPL
#error 6.39 is supported only for Memory Stick IPL
#endif
#include "fw639.h"
#elif (PSP_FW == 500 || PSP_FW == 550 || PSP_FW == 570)
#ifndef MSIPL
#error 5.xx is supported only for Memory Stick IPL
#endif
#include "fw5xx.h"
#elif (PSP_FW == 660)
#include "fw660.h"
#else
#error Unsupported Firmware
#endif

#ifndef IPL_ENTRY_ADDRESS
#define IPL_ENTRY_ADDRESS 0x40ec000
#endif

#include "ipl_stage2_payload.h"

#ifndef FW_570
#define FW_570 0x05070010
#endif
#ifndef FW_420
#define FW_420 0x04020010
#endif
#ifndef FW_421
#define FW_421 0x04020110
#endif

void Dcache();
void Icache();

void *memset(void *dest, int value, size_t size)
{
    u8 *d = (u8 *) dest;
    
    while (size--)
        *(d++) = value;
    
    return dest;
}

void *memcpy(void *dest, const void *src, size_t size)
{
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;
    
    while (size--)
        *(d++) = *(s++);

    return dest;
}

u8 rand_xor[] =
{
#if IPL_02G
    0x61, 0x7A, 0x56, 0x42, 0xF8, 0xED, 0xC5, 0xE4, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B
#elif IPL_03G
    0x61, 0x7A, 0x56, 0x42, 0xF8, 0xED, 0xC5, 0xE4, 0x25, 0x25, 0x25, 0x25, 0x25, 0x25, 0x25, 0x25
#elif IPL_05G
    0x61, 0x7A, 0x56, 0x42, 0xF8, 0xED, 0xC5, 0xE4, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23
#elif IPL_04G || IPL_07G || IPL_09G || IPL_11G
    0x8D, 0x5D, 0xA6, 0x08, 0xF2, 0xBB, 0xC6, 0xCC, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23
#endif
};

u8 key_86[] =
{ // scidx
#if IPL_02G
    0x51, 0x00, 0x7C, 0x1F, 0xA4, 0x89, 0x27, 0xBA, 0x9D, 0x71, 0xD9, 0x6B, 0xDB, 0xE7, 0x5B, 0xAB
#elif IPL_03G
    0xFB, 0xC6, 0x64, 0xCB, 0xEC, 0xD6, 0xB1, 0x1C, 0xC2, 0xFE, 0x0D, 0x6C, 0x43, 0xC5, 0x6D, 0x39
#elif IPL_04G || IPL_07G || IPL_09G || IPL_11G
    0xD5, 0x96, 0x55, 0x56, 0xB9, 0x39, 0xD8, 0x9D, 0x6E, 0x79, 0xD3, 0x8C, 0x88, 0x7B, 0xF3, 0x0A
#elif IPL_05G
    0xF3, 0x58, 0x22, 0xBA, 0x99, 0x4F, 0x86, 0x93, 0x6A, 0xFF, 0xB7, 0x05, 0x5D, 0xDD, 0x14, 0xFC
#endif
};

void xor(u8 *dest, u8 *src_a, u8 *src_b)
{
    for (int i = 0; i < 16; i++)
        dest[i] = src_a[i] ^ src_b[i];
}

int seed_gen1(u8 *random_key, u8 *random_key_dec_resp_dec)
{
    memset(random_key, 0xAA, 16);
    
    u8 random_key_dec[16];
    int ret = kirk_decrypt_aes(random_key_dec, random_key, 16, 0x69);
    if (ret)
        return ret;
    
    ret = syscon_send_auth(0x80, random_key_dec);
    if (ret)
        return ret;
    
    u8 random_key_dec_resp[16];
    ret = syscon_recv_auth(0, random_key_dec_resp);
    if (ret)
        return ret;
    
    ret = kirk_decrypt_aes(random_key_dec_resp_dec, random_key_dec_resp, 16, 0x14);
    if (ret)
        return ret;
        
    u8 random_key_dec_resp_dec_swapped[16];
    memcpy(random_key_dec_resp_dec_swapped, &random_key_dec_resp_dec[8], 8);
    memcpy(&random_key_dec_resp_dec_swapped[8], random_key_dec_resp_dec, 8);
    
    u8 seed_dec_resp_dec_hi_low_swapped_dec[16];
    ret = kirk_decrypt_aes(seed_dec_resp_dec_hi_low_swapped_dec, random_key_dec_resp_dec_swapped, 16, 0x69);
    if (ret)
        return ret;

    ret = syscon_send_auth(0x82, seed_dec_resp_dec_hi_low_swapped_dec);
    if (ret)
        return ret;

    return 0;
}

int seed_gen2(u8 *rand_xor, u8 *key_86, u8 *random_key, u8 *random_key_dec_resp_dec)
{
    u8 random_key_xored[16];
    xor(random_key_xored, random_key, rand_xor);
    
    int ret = kirk_decrypt_aes(random_key_xored, random_key_xored, 16, 0x15);
    if (ret)
        return ret;
        
    u8 random_key_dec_resp_dec_xored[16];
    xor(random_key_dec_resp_dec_xored, random_key_dec_resp_dec, random_key_xored);
    
    ret = syscon_send_auth(0x84, random_key_dec_resp_dec_xored);
    if (ret)
        return ret;
        
    ret = syscon_send_auth(0x86, key_86);
    if (ret)
        return ret;

    u8 resp_2[16];
    ret = syscon_recv_auth(2, resp_2);
    if (ret)
        return ret;

    u8 resp_4[16];
    ret = syscon_recv_auth(4, resp_4);
    if (ret)
        return ret;
    
    return 0;
}

int unlockSyscon()
{
    kirk_hwreset();

    kirkF((void*)0xBFC00C00);
    
    u8 random_key[16];
    u8 random_key_dec_resp_dec[16];
    
    int ret = seed_gen1(random_key, random_key_dec_resp_dec);
    if (ret)
        return ret;
    
    ret = seed_gen2(rand_xor, key_86, random_key, random_key_dec_resp_dec);
    if (ret)
        return ret;
    
    kirk_hwreset();

    return 0;
}

#ifdef SET_SEED_ADDRESS
int set_seed(u8 *xor_key, u8 *random_key, u8 *random_key_dec_resp_dec)
{
#if PSP_FW == 401
    const u8 *seed = seed_key_401[1];
#elif (PSP_FW == 420 || PSP_FW == 421) && IPL_03G
    const u8 *seed = seed_key_420[2];
#elif PSP_FW == 420
    const u8 *seed = seed_key_420[1];
#endif
#if PSP_FW == 401 || PSP_FW == 420 || PSP_FW == 421
    if (!seed)
        return -1;
    memcpy((void *)0xBFC00210, seed + 16, 16);
#else
    for (int i = 0; i < sizeof(seed_xor); i++)
        *(u8 *) (0xBFC00210 + i) ^= seed_xor[i];
#endif

    return 0;
}
#endif


void sha256hmacPatched(u8 *key, u32 keylen, u8 *data, u32 datalen, u8 *out)
{
    memcpy(out, rom_hmac, sizeof(rom_hmac));
}

void prestage2()
{
    // Copy stage 2 to scratchpad
    memcpy((u8 *) 0x10000, &payload, size_payload);
    
    // Replace call to Dcache with jump to patch2
    MAKE_CALL(STAGE2_PATCH_INJECTION_ADDRESS, 0x10000);

    // Nullify memset to scratch pad
    _sw(0, CLEAR_STRACHPAD_ADDRESS);
    
    // Change payload entrypoint to 0x88fc0000
    _sw(0x3C1988FC, ENTRY_POINT_ADDRESS); // lui t9, 0x88fc

#ifdef SET_SEED_ADDRESS
    MAKE_CALL(SET_SEED_ADDRESS, set_seed);
#endif

#ifdef MSIPL
    syscon_ctrl_ms_power(1);
#endif
    
    Dcache();
    Icache();
    
    // Execute main.bin
    ((void (*)()) 0x4000000)();
}

#ifndef MSIPL
void bootTimeMachine(char* tmpath)
{
    syscon_ctrl_ms_power(1);

    MsFatMount();

    int res = MsFatOpen(tmpath);

    if (res == 0){
        MsFatRead((void*)0x40c0000, 0x4000);
        MsFatClose();
        Dcache();
        Icache();
        ((int (*)()) 0x40c0000)();
    }
}
#endif

int main()
{

#ifndef MSIPL
    syscon_init();
#ifdef SET_SEED_ADDRESS
    unlockSyscon();
    syscon_handshake_unlock();
#endif
#endif

    u32 tachyon_version = syscon_get_tachyon_version();

    if (tachyon_version >= 0x600000)
        _sw(0x20070910, 0xbfc00ffc);
    else if (tachyon_version >= 0x400000)
        _sw(0x20050104, 0xbfc00ffc);
    else
        _sw(0x20040420, 0xbfc00ffc);

#ifndef MSIPL
    unsigned keys = -1;
    syscon_get_digital_key(&keys);
    if ((keys & SYSCON_CTRL_LTRIGGER) == 0)
    {
        bootTimeMachine("/TM/DCARK/msipl.raw");
    }

    int wakeup_factor;
    syscon_get_wakeup_factor((void*)&wakeup_factor);

    if ((wakeup_factor & 0x80) == 0) {

        // If we are not resuming from suspend wipe suspend FW version
        unsigned int data = 0;
        syscon_write_scratchpad(SYSCON_SCRATCHPAD_RESUME_FW_ADDR, &data);
    }
    else {
        unsigned int fw_ver = 0;
        unsigned int cfw_name = 0;
        syscon_read_scratchpad(SYSCON_SCRATCHPAD_RESUME_FW_ADDR, &fw_ver);
        syscon_read_scratchpad(SYSCON_SCRATCHPAD_RESUME_CFW_ADDR, &cfw_name);

        #if IPL_01G
        if (fw_ver == FW_150)
            bootTimeMachine("/TM/DCARK/150/msipl.raw");
        #endif

        char* ofw_name = NULL;
        int is_tt = (fw_ver & SYSCON_RESUME_FW_TESTINGTOOL_FLAG);
        
        switch (fw_ver & ~SYSCON_RESUME_FW_TESTINGTOOL_FLAG){
            case FW_570:
                ofw_name = "570";
                break;
            case FW_555:
                ofw_name = "555";
                break;
            case FW_550:
                ofw_name = "550";
                break;
            case FW_502:
                ofw_name = "502";
                break;
            case FW_500:
                ofw_name = "500";
                break;
            case FW_401:
                ofw_name = "401";
                break;
            case FW_420:
                ofw_name = "420";
                break;
            case FW_421:
                ofw_name = "421";
                break;
            case FW_639:
                ofw_name = "639";
                break;
            case FW_620:
                ofw_name = "620";
                break;
        }
        if (ofw_name != NULL){
            char path[64];
            strcpy(path, "/TM/");
            strcat(path, ofw_name);
            if (is_tt) strcat(path, "TT");
            strncat(path, (char*)&cfw_name, sizeof(cfw_name));
            strcat(path, "/msipl.raw");
            bootTimeMachine(path);
        }
    }
#endif

#ifdef ERASE_RAM_START
    _sw(0, ERASE_RAM_START);
#endif

    _sw(0x3c08bfc0, RESET_VECTOR_ADDRESS);
    
    MAKE_JUMP(PRE_STAGE2_ADDR, prestage2);
    _sw(0, PRE_STAGE2_ADDR + 4);

    MAKE_CALL(ROM_HMAC_ADDRESS, sha256hmacPatched);

    Dcache();
    Icache();
    
    ((void (*)())IPL_ENTRY_ADDRESS)();
}
