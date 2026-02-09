#include <stdio.h>
#include <string.h>
#include <sys/sysinfo.h>
#include "memory.h"
#include "logger.h"

char* memory_info(int console)
{
    static char msg[128];
    struct sysinfo info;

    if (sysinfo(&info) != 0) {
        strcpy(msg, "Memory: unable to get system information");
        log_message(WARN, msg, console);
        return msg;
    }

    unsigned long total = info.totalram / 1024;
    unsigned long free  = info.freeram  / 1024;
    unsigned long used  = total - free;

    snprintf(msg, sizeof(msg),
             "Memory: %lu KB used / %lu KB total",
             used, total);

    log_message(INFO, msg, console);
    return msg;
}


