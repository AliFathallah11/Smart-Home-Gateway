#include <stdlib.h>
#include "humidity.h"

// Returns a random humidity between 0% and 100%
float humidity_read(void) {
    return (float)(rand() % 101); // 0 to 100
}
