#include <pspsdk.h>
#include <pspkernel.h>
#include <psppower.h>
#include <pspgum.h>

#include <vlf.h>

#include "main.h"

PSP_MODULE_INFO("ARK cIPL Flasher", 0x0800, 2, 0);
PSP_HEAP_SIZE_KB(17*1024);

#define STATUS_LINES 4
#define STATUS_LINE_LENGTH 50

static int status_text[STATUS_LINES];
static int type_text;
static int menu_selection;

void setInfoMsg(int type, const char *txt)
{
    char message[256];
    const char *prefix = type == ERROR_MSG ? "Error: " :
                         type == WARNING_MSG ? "Warning: " : "";
    snprintf(message, sizeof(message), "%s%s", prefix, txt);

    const char *next = message;
    for (int i = 0; i < STATUS_LINES; i++) {
        char line[STATUS_LINE_LENGTH + 1];
        size_t length = strlen(next);
        if (length > STATUS_LINE_LENGTH) {
            length = STATUS_LINE_LENGTH;
            while (length > 0 && next[length] != ' ')
                length--;
            if (length == 0)
                length = STATUS_LINE_LENGTH;
        }
        memcpy(line, next, length);
        line[length] = '\0';
        vlfGuiSetText(status_text[i], line);
        next += length;
        while (*next == ' ')
            next++;
    }
    vlfGuiDrawFrame();
}

void ExitWithMessage(int type, int reboot, int millisecs, const char *fmt, ...)
{
    char message[256];
    va_list list;
    va_start(list, fmt);
    vsnprintf(message, sizeof(message), fmt, list);
    va_end(list);
    setInfoMsg(type, message);

    u64 end = sceKernelGetSystemTimeWide() + (u64)millisecs * 1000;
    while (sceKernelGetSystemTimeWide() < end)
        vlfGuiDrawFrame();

    if (reboot)
        scePowerRequestColdReset(0);
    else
        sceKernelExitGame();
    for (;;)
        vlfGuiDrawFrame();
}

static int OnMenuSelection(int selection)
{
    menu_selection = selection;
    return VLF_EV_RET_REMOVE_OBJECTS | VLF_EV_RET_REMOVE_HANDLERS;
}

int SelectAction(const char *type, char *install, char *restore, int can_restore)
{
    char *items[3];
    int count = 0;
    items[count++] = install;
    if (can_restore)
        items[count++] = restore;
    items[count++] = "Cancel and exit";

    vlfGuiSetText(type_text, (char *)type);
    menu_selection = -1;
    if (vlfGuiCentralMenu(count, items, 0, OnMenuSelection, 10, 10) < 0)
        ErrorExit(5000, "Failed to create menu.");

    while (menu_selection < 0)
        vlfGuiDrawFrame();

    if (menu_selection == count - 1)
        NormalExit(2000, "Cancelled by user.");
    return menu_selection;
}

int app_main(int argc, char *argv[])
{
    int title = vlfGuiAddText(0, 0, "cIPL Flasher");
    vlfGuiSetTitleBar(title, 0, 1, 0);
    vlfGuiSetBackgroundPlane(0);
    vlfGuiSystemSetup(1, 1, 1);
    vlfGuiSetModelSystem();

    type_text = vlfGuiAddText(20, 50, "");
    for (int i = 0; i < STATUS_LINES; i++)
        status_text[i] = vlfGuiAddText(20, 188 + i * 18, "");

    cipl_flasher();
    sceKernelExitGame();
    return 0;
}
