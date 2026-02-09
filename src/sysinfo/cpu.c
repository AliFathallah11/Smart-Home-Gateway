#include <stdio.h>
#include <sys/utsname.h>
#include <string.h>
#include "cpu.h"
#include "logger.h"
char* cpu_info(int console)
{ 
    static char msg[128];
    struct utsname info;

    if (uname(&info) == 0) {
        strcpy(msg, "CPU: ");
        strcat(msg, info.machine);
        log_message(INFO,msg,console);
    } else {
        strcpy(msg, "CPU: unable to get system information");
        log_message(WARN,msg,console);
    }

    return msg;
}

