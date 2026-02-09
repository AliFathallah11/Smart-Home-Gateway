#include <stdio.h>
#include <pthread.h>
#include <string.h> 
#include <unistd.h>
#include "humidity.h"
#include "pressure.h"
#include "temperature.h"
#include "thread.h"
#include "logger.h"


int main(int argc, char *argv[])
{   
    logger_init("gateway.log");
    int log_to_console = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-logs") == 0) {
            log_to_console = 1;
        }
    }
    pthread_t th1, th2, th3; 
    pthread_create(&th1, NULL, humidity_thread, &log_to_console);
    pthread_create(&th2, NULL, pressure_thread, &log_to_console);
    pthread_create(&th3, NULL, temperature_thread, &log_to_console);

    while (1) {
        printf("==== Sensor Values ====\n");
        printf("Humidity    : %.1f %%\n", humidity_value);
        printf("Pressure    : %.1f hPa\n", pressure_value);
        printf("Temperature : %.1f °C\n", temperature_value);
        printf("======================\n\n");

        sleep(5);
    }  
    
    logger_close();

    return 0;
}
