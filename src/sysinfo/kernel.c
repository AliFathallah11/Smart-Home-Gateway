#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>
#include "kernel.h"
#include "logger.h"

char* kernel_info(int console)
{
    static char msg[128];
    struct utsname info;

    if (uname(&info) != 0) {
        strcpy(msg, "Kernel: unknown");
        log_message(WARN, msg, console);
        return msg;
    }

    snprintf(msg, sizeof(msg), "Kernel: %s", info.release);
    log_message(INFO, msg, console);

    return msg;
}


