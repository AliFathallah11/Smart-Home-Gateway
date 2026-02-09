#ifndef LOGGER_H
#define LOGGER_H

#include <stdio.h>


typedef enum {
    INFO,
    WARN,
    ERROR
} log_level_t;


extern FILE *log_file;


int logger_init(const char *filename);


void log_message(log_level_t level, const char *message,int log_to_console);


void logger_close(void);

#endif

