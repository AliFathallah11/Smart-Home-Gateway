#include <stdio.h>
#include <string.h>
#include <sys/sysinfo.h>
#include "uptime.h"
#include "logger.h"
char* uptime_info(int console )
{
    static char msg[128];
    struct sysinfo info;

    if (sysinfo(&info) != 0) {
        strcpy(msg, "Uptime: unable to get system information");
        log_message(WARN, msg, console);
        return msg;
    }

    long uptime = info.uptime;
    long hours   = uptime / 3600;
    long minutes = (uptime % 3600) / 60;
    long seconds = uptime % 60;

    snprintf(msg,sizeof(msg),"Uptime: %ldh %ldm %lds",hours,minutes,seconds);
    log_message(INFO, msg, console);
    return msg;
}

