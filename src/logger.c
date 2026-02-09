#include <stdio.h>
#include <string.h>
#include <time.h>
#include "logger.h"

time_t current_time;
struct tm * m_time; 

FILE *log_file = NULL;

int logger_init(const char *filename)
{
    log_file = fopen(filename, "a");
    if (!log_file) return -1;
    return 0;
}



void get_time() {
    time(&current_time);
    m_time = localtime(&current_time);
}

void log_message(log_level_t level, const char *message,int log_to_console)
{   
    get_time();
    char date[128]; 
    snprintf(date,sizeof(date),"[%d/%d/%d | %d:%d:%d] \t ", m_time -> tm_mday,
                                        m_time -> tm_mon + 1,
                                        m_time -> tm_year + 1900,
                                        m_time -> tm_hour,
                                        m_time -> tm_min,
                                        m_time -> tm_sec
                                        );
    const char  *level_str;

      switch(level) {
        case INFO:
            level_str = "[INFO]";
            break;
        case WARN:
            level_str = "[WARN]";
            break;
        case ERROR:
            level_str = "[ERROR]";
            break;
        default:
            level_str = "[UNKNOWN]";
    }

    strcat(date,level_str);  
    fprintf(log_file, "%s %s\n",date,message);
    fflush(log_file);  

    
    if (log_to_console==1) {
        printf("%s %s\n",date,message);
    }
}
void logger_close(void)
{
    if (log_file) {
        fclose(log_file);
        log_file = NULL;
    }
}
