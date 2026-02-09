#include <stdlib.h>
#include "pressure.h"

// Returns a random pressure between 950 and 1050 hPa
float pressure_read(void) {
    return 950 + (float)(rand() % 101); // 950 to 1050
}
