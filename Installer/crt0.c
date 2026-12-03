#include <pspsdk.h>
#include <pspkernel.h>
#include <pspdebug.h>
#include <kubridge.h>
#include <vlf.h>

extern int app_main(int argc, char *argv[]);

static void StartupError(const char *message, int error)
{
    static const char digits[] = "0123456789ABCDEF";
    const volatile char *text = message;
    int length = 0;
    while (text[length])
        length++;
    pspDebugScreenInit();
    pspDebugScreenPrintData(message, length);
    pspDebugScreenPrintData(" 0x", 3);
    for (int i = 0; i < 8; i++) {
        char digit = digits[((unsigned int)error >> (28 - i * 4)) & 0xF];
        pspDebugScreenPrintData(&digit, 1);
    }
    pspDebugScreenPrintData("\n", 1);
    sceKernelDelayThread(5000000);
    sceKernelExitGame();
}

static int LoadUiModule(const char *local, const char *ms, const char *ef,
                        SceSize args, void *argp)
{
    SceUID mod = kuKernelLoadModule(local, 0, NULL);
    if (mod < 0)
        mod = kuKernelLoadModule(ms, 0, NULL);
    if (mod < 0)
        mod = kuKernelLoadModule(ef, 0, NULL);
    if (mod < 0)
        return mod;
    return sceKernelStartModule(mod, args, argp, NULL, NULL);
}

static int start_thread(SceSize args, void *argp)
{
    if (argp && args > 0) {
        char path[256];
        size_t length = 0;
        const volatile char *input = argp;
        int last_slash = -1;
        while (length < args && length < sizeof(path) - 1 && input[length]) {
            path[length] = input[length];
            if (path[length] == '/')
                last_slash = length;
            length++;
        }
        if (length == sizeof(path) - 1 && length < args && input[length]) {
            StartupError("Installer path is too long", -1);
            return sceKernelExitDeleteThread(0);
        }
        path[length] = '\0';
        if (last_slash >= 0) {
            path[last_slash] = '\0';
            int result = sceIoChdir(path);
            if (result < 0) {
                StartupError("Failed to open installer directory", result);
                return sceKernelExitDeleteThread(0);
            }
        }
    }

    int result = LoadUiModule("intraFont-vlf.prx", "ms0:/PSP/LIBS/intraFont-vlf.prx",
                              "ef0:/PSP/LIBS/intraFont-vlf.prx", args, argp);
    if (result < 0) {
        StartupError("Failed to load or start intraFont-vlf.prx", result);
        return sceKernelExitDeleteThread(0);
    }
    result = LoadUiModule("vlf.prx", "ms0:/PSP/LIBS/vlf.prx",
                          "ef0:/PSP/LIBS/vlf.prx", args, argp);
    if (result < 0) {
        StartupError("Failed to load or start vlf.prx", result);
        return sceKernelExitDeleteThread(0);
    }

    vlfGuiInit(-1, app_main);
    return sceKernelExitDeleteThread(0);
}

int module_start(SceSize args, void *argp)
{
    SceUID thread = sceKernelCreateThread("start_thread", start_thread, 0x10,
                                          0x10000, 0, NULL);
    if (thread < 0)
        return thread;
    int result = sceKernelStartThread(thread, args, argp);
    if (result < 0)
        sceKernelDeleteThread(thread);
    return result;
}
