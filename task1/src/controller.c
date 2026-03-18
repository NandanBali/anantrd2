#include <fcntl.h>
#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include "probe.h"

#define I2C_DEV "/dev/i2c/1"
#define PWM_MAX 5000000
#define PWM_MIN 1000000

long map(int16_t data) {
    long m1 = (data + 32767) / 65536;
    long m2 = m1 * (PWM_MAX - PWM_MIN);
    return PWM_MIN + m2;
}

void write_to_pwm(const char *path, long duty_cycle) {
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("Failed to write to PWM");
        return;
    }
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%ld", duty_cycle);
    write(fd, buffer, 32);
    close(fd);
}

int main() {
    
    const char* pwm_paths[6] = {
        "/sys/class/pwm/pwmchip0/pwm0/duty_cycle",
        "/sys/class/pwm/pwmchip0/pwm1/duty_cycle",
        "/sys/class/pwm/pwmchip0/pwm2/duty_cycle",
        "/sys/class/pwm/pwmchip0/pwm3/duty_cycle", 
        "/sys/class/pwm/pwmchip0/pwm4/duty_cycle",
        "/sys/class/pwm/pwmchip0/pwm5/duty_cycle"
    };

    int pfds[2];
    
    if (pipe(pfds) == -1) {
        perror("Failed to initialize pipe");
        return -1;
    }
    
    pid_t pid = fork();

    if (pid == 0) {
        close(pfds[0]);
        
        int fd = open(I2C_DEV, O_RDWR);
        if (fd < 0) {
            perror("failed to write");
            close(pfds[0]);
            exit(0);
        }
        power_on(fd);
        
        read_loop(fd, pfds);
        
        close(pfds[1]);
        exit(0);
    } else {
        close(pfds[1]);
        MPU6050_Data data;
        while (read(pfds[0], &data, sizeof(MPU6050_Data)) > 0) {
            int16_t raw_values[6] = {
                    data.accel_x,
                    data.accel_y,
                    data.accel_z,
                    data.gyro_x,
                    data.gyro_y,
                    data.gyro_z
                };
        
            for (int i = 0; i < 6; i++) {
                write_to_pwm(pwm_paths[i], map(raw_values[i]));
            }
        }
        wait(NULL);
    }
    return 0;
}
