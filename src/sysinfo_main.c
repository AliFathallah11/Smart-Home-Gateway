#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "cpu.h"
#include "logger.h"
#include "memory.h"
#include "kernel.h"
#include "network.h"
#include "uptime.h"

int main(int argc, char *argv[])
{
    int log_to_console = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-logs") == 0) {
            log_to_console = 1;
        }
    }
    logger_init("gateway.log");
     while (1) {
        printf("=================================\n");
        printf("%s\n", cpu_info(log_to_console));
        printf("%s\n", kernel_info(log_to_console));
        printf("%s\n", memory_info(log_to_console));
        printf("%s\n", uptime_info(log_to_console));
        printf("%s\n", network_info(log_to_console));
        printf("=================================\n\n");

        sleep(5);
    }



    logger_close();
    return 0;
}





