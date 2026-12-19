#include <bootloadex.h>
#include <bootloadex_m33.h>
#include <fat.h>
#include <syscon.h>
#include <comms.h>

BootLoadExConfig bleconf = {
    .boot_type = TYPE_PAYLOADEX,
    .boot_storage = MS_BOOT,
    .extra_io.psp_io = {
        .use_dc = -1,
        .tm_path = TM_PATH,
        .FatMount = &MsFatMount,
        .FatOpen = &MsFatOpen,
        .FatRead = &MsFatRead,
        .FatClose = &MsFatClose,
        .BtcnfPathHandler = &BtcnfPathHandlerM33
    },
#if defined(PSP_FW) && (PSP_FW == 401 || (PSP_FW == 420 || PSP_FW == 421))
    .extraPRXDecrypt = M33PRXDecrypt,
#else
    .extraPRXDecrypt = NULL,
#endif
    .UnpackBootConfig = &UnpackBootConfigM33,
#if defined(PSP_FW) && (PSP_FW == 420 || PSP_FW == 421)
    .seed_key = seed_key_420,
#endif
};

int cfwBoot(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7)
{
    unsigned keys = -1;
    syscon_get_digital_key(&keys);
    if ((keys & SYSCON_CTRL_RTRIGGER) == 0)
        g_recovery_mode = 1;

    configureBoot(&bleconf);
    findBootFunctions();
    patchBootPSP();
    return sceBoot(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
