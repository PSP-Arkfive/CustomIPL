#ifndef MAIN_H
#define MAIN_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <malloc.h>

enum {
    INFO_MSG,
    WARNING_MSG,
    ERROR_MSG
};

void classicipl_menu();
void devtoolipl_menu();
void newipl_menu();
void cipl_flasher();

void setInfoMsg(int type, const char *txt);
int SelectAction(const char *type, char *install, char *restore, int can_restore);
void ExitWithMessage(int type, int reboot, int millisecs, const char *fmt, ...) __attribute__((noreturn));
#define ErrorExit(_m_, _f_, ...)  ExitWithMessage(ERROR_MSG, 0, _m_, _f_, ##__VA_ARGS__)
#define NormalExit(_m_, _f_, ...) ExitWithMessage(INFO_MSG,  0, _m_, _f_, ##__VA_ARGS__)
#define RebootExit(_m_, _f_, ...) ExitWithMessage(INFO_MSG,  1, _m_, _f_, ##__VA_ARGS__)


#endif