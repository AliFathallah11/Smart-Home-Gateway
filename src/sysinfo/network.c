#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include "network.h"
#include "logger.h"
char* network_info(int console)
{
    static char msg[512];
    struct ifaddrs *ifaddr, *ifa;

    msg[0] = '\0';

    if (getifaddrs(&ifaddr) == -1) {
        strcpy(msg, "Network: unable to get interfaces");
        log_message(WARN, msg, console);
        return msg;
    }

    strcat(msg, "Network interfaces:\n");

    for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
        if (ifa->ifa_addr == NULL)
            continue;

        if (ifa->ifa_addr->sa_family == AF_INET) {
            char ip[INET_ADDRSTRLEN];
            struct sockaddr_in *sa = (struct sockaddr_in *)ifa->ifa_addr;

            inet_ntop(AF_INET, &(sa->sin_addr), ip, INET_ADDRSTRLEN);

            strcat(msg, ifa->ifa_name);
            strcat(msg, " : ");
            strcat(msg, ip);
            strcat(msg, "\n");
        }
    }

    freeifaddrs(ifaddr);
    log_message(INFO, msg, console);
    return msg;
}

