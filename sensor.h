#ifndef SENSOR_H
#define SENSOR_H
typedef struct { int reset; float temp; int ok; } sample_t;
/* Returns 1 if a sample was read, 0 at end of input.
   Input line format: "rst,temp,ok" (temp with up to 4 decimals). */
int sensor_next(sample_t *s);
#endif
