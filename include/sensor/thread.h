#ifndef THREAD_H
#define THREAD_H

/*void start_sensor_engine(void);*/

void* humidity_thread(void* arg);
void* pressure_thread(void* arg);
void* temperature_thread(void* arg);

extern float humidity_value;
extern float pressure_value;
extern float temperature_value;

#endif
