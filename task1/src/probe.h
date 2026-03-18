#ifndef PROBE_H
#define PROBE_H

#include <stdint.h>
typedef struct {
    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
} MPU6050_Data;

int power_on(int fd);
void read_loop(int fd, int pipe[2]);
int16_t rd_i2c(int fd, uint8_t reg);
#endif