#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include "humidity.h"
#include "pressure.h"
#include "temperature.h"
#include "thread.h"
#include "logger.h"
float humidity_value = 0;
float pressure_value = 0;
float temperature_value = 0;


void* humidity_thread(void* arg) {
    int log_to_console = *(int*)arg;
    while (1) {
        humidity_value = humidity_read();


        if (humidity_value < 20.0f || humidity_value > 80.0f) {
            log_message(WARN, "Humidity: abnormal value", log_to_console);
        } else {
            log_message(INFO, "Humidity: normal value", log_to_console);
        }

        sleep(3);
    }
    return NULL;
}

void* pressure_thread(void* arg) {
    int log_to_console = *(int*)arg;
    while (1) {
        pressure_value = pressure_read();

        if (pressure_value < 950.0f || pressure_value > 1050.0f) {
            log_message(WARN, "Pressure: abnormal value", log_to_console);
        } else {
            log_message(INFO, "Pressure: normal value", log_to_console);
        }

        sleep(2);
    }
    return NULL;
}

void* temperature_thread(void* arg) {
    int log_to_console = *(int*)arg;
    while (1) {
        temperature_value = temperature_read();

        
        if (temperature_value < 0.0f || temperature_value > 80.0f) {
            log_message(WARN, "Temperature: abnormal value", log_to_console);
        } else {
            log_message(INFO, "Temperature: normal value", log_to_console);
        }

        sleep(5);
    }
    return NULL;
}


/*void start_sensor_engine(void) {
    pthread_t th1, th2, th3;
    int arg;
    pthread_create(&th1, NULL, humidity_thread,&arg);
    pthread_create(&th2, NULL, pressure_thread,&arg);
    pthread_create(&th3, NULL, temperature_thread,&arg);
}
*/
