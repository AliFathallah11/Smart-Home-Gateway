#include <stdlib.h>
#include "temperature.h"

// Returns a random temperature between -10 and 40 °C
float temperature_read(void) {
    return -10 + (float)(rand() % 51); // -10 to 40
}
