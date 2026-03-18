#include "probe.h"

#include <stdint.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>

#define MPU6050_ADDR 0x68  
#define MPU6050_REG_PWR_MGMT_1 0x6B  
#define SYNC_DELAY 500000

int power_on(int fd)
{
	uint8_t buf[2] = {0x6B, 0x00};
		
	if (fd < 0) {
		return -1;
	}

	if (ioctl(fd, I2C_SLAVE, 0x68) < 0) {
		close(fd);
		return -1;
	}
	
	if (write(fd, buf, sizeof(buf)) != 2) {
		close(fd);
		return -1;
	}
	
	usleep(SYNC_DELAY);
	return 0;
}

void read_loop(int fd, int pipe[2]) {
    // assume fd opened
    close(pipe[0]);
    while (1) {
        MPU6050_Data data;
        // read
        data.accel_x = rd_i2c(fd, 0x3B);
        data.accel_y = rd_i2c(fd, 0x3D);
        data.accel_z = rd_i2c(fd, 0x3F);
        data.gyro_x = rd_i2c(fd, 0x43);
        data.gyro_y = rd_i2c(fd, 0x45);
        data.gyro_z = rd_i2c(fd, 0x47);
        
        // write to pipe
        write(pipe[1],&data, sizeof(MPU6050_Data));
        usleep(SYNC_DELAY);
    }
}

int16_t rd_i2c(int fd, uint8_t reg) {
    if (write(fd, &reg, 1) != 1) {
        perror("Failed to write");
        return -1;
    }
    uint8_t data[2];
    
    read(fd, data, 2);
    int16_t res = ((uint16_t)data[0] << 8) | data[1];
    return res;
}