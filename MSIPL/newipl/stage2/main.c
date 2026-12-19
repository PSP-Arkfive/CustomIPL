#include <string.h>
#include <pspsdk.h>

#include <sysreg.h>
#include <syscon.h>
#include <gpio.h>
#include <fat.h>
#include <mspro.h>

#ifndef TM_PATH
#define TM_PATH "/TM/DCARK"
#endif

#define JAL_OPCODE    0x0C000000
#define J_OPCODE    0x08000000

#define MAKE_JUMP(a, f) _sw(J_OPCODE | (((u32)(f) & 0x0ffffffc) >> 2), a)
#define MAKE_CALL(a, f) _sw(JAL_OPCODE | (((u32)(f) >> 2)  & 0x03ffffff), a)

#define REG32(addr) *((volatile uint32_t *)(addr))
#define SYSREG_CLK2_ENABLE_REG    (*(vu32 *)(0xBC100058))

void DcacheClear();
void IcacheClear();

void ClearCaches()
{
    DcacheClear();
    IcacheClear();
}

int entry()
{

    // initialise syscon
    syscon_init();
    syscon_handshake_unlock();
    mspro_init();

    uint32_t baryon_version = syscon_get_baryon_version();
    uint32_t tachyon_version = syscon_get_tachyon_version();

    if (tachyon_version >= 0x600000)
        _sw(0x20070910, 0xbfc00ffc);
    else if (tachyon_version >= 0x400000)
        _sw(0x20050104, 0xbfc00ffc);
    else
        _sw(0x20040420, 0xbfc00ffc);

    char* path = TM_PATH "/msipl_11g.bin";
    void* load_addr = (void*)0x40e0000;
#if PSP_FW == 401 || (PSP_FW == 420 || PSP_FW == 421)
    int expected_size = 0;
#endif
    if (tachyon_version <= 0x00400000) {
        path = TM_PATH "/msipl_01g.bin";
#if PSP_FW == 401
        expected_size = 0x30fd0;
#endif
    } else if (tachyon_version == 0x00500000 || (tachyon_version == 0x00600000 &&  baryon_version == 0x00243000)) {
        path = TM_PATH "/msipl_02g.bin";
#if PSP_FW == 401
        expected_size = 0x310d0;
#endif
    } else if (tachyon_version == 0x00600000) {
        path = TM_PATH "/msipl_03g.bin";
#if (PSP_FW == 420 || PSP_FW == 421)
        expected_size = 0x306f0;
#endif
    } else if (baryon_version == 0x002C4000) {
        path = TM_PATH "/msipl_04g.bin";
    } else if (baryon_version == 0x00304000) {
        path = TM_PATH "/msipl_05g.bin";
    } else if (baryon_version == 0x012E4000) {
        path = TM_PATH "/msipl_07g.bin";
    } else if (baryon_version == 0x002E4000) {
        path = TM_PATH "/msipl_09g.bin";
    }

#if PSP_FW == 401 || (PSP_FW == 420 || PSP_FW == 421)
    if (!expected_size)
        return -1;
#endif
    if (MsFatMount() < 0 || MsFatOpen(path) < 0)
        return -1;
#if (PSP_FW == 420 || PSP_FW == 421)
    int bytes_read = MsFatRead(load_addr, expected_size + 1);
#else
    int bytes_read = MsFatRead(load_addr, 0xec000);
#endif
    MsFatClose();
#if PSP_FW == 401 || (PSP_FW == 420 || PSP_FW == 421)
    if (bytes_read != expected_size)
#else
    if (bytes_read <= 0xc000)
#endif
        return -1;

    ClearCaches();
    
    return ((int (*)()) load_addr)();
}

