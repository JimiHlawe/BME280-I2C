#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <i2c/smbus.h>

int main()
{
    int fd;
    int id;
    int data[6];
    int dig_T1, dig_T2, dig_T3;
    int msb, lsb, xlsb;
    int adc_T;
    int i;
    double var1, var2, temperature;

    // Open I2C bus
    fd = open("/dev/i2c-1", O_RDWR);

    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Select the sensor
    if (ioctl(fd, I2C_SLAVE, 0x76) < 0) {
        perror("ioctl");
        close(fd);
        return 1;
    }

    // Check device ID
    id = i2c_smbus_read_byte_data(fd, 0xD0);

    if (id != 0x60) {
        printf("BME280 not found\n");
        close(fd);
        return 1;
    }

    // Read calibration data
    for (i = 0; i < 6; i++) {
        data[i] = i2c_smbus_read_byte_data(fd, 0x88 + i);

        if (data[i] < 0) {
            perror("read");
            close(fd);
            return 1;
        }
    }

    // Combine calibration bytes
    dig_T1 = data[0] | (data[1] << 8);
    dig_T2 = (short)(data[2] | (data[3] << 8));
    dig_T3 = (short)(data[4] | (data[5] << 8));

    // Set sleep mode
    if (i2c_smbus_write_byte_data(fd, 0xF4, 0x00) < 0) {
        perror("write");
        close(fd);
        return 1;
    }

    sleep(1);

    // Disable humidity measurement
    if (i2c_smbus_write_byte_data(fd, 0xF2, 0x00) < 0) {
        perror("write");
        close(fd);
        return 1;
    }

    // Start temperature measurement
    if (i2c_smbus_write_byte_data(fd, 0xF4, 0x21) < 0) {
        perror("write");
        close(fd);
        return 1;
    }

    sleep(1);

    // Read temperature registers
    msb = i2c_smbus_read_byte_data(fd, 0xFA);
    lsb = i2c_smbus_read_byte_data(fd, 0xFB);
    xlsb = i2c_smbus_read_byte_data(fd, 0xFC);

    if (msb < 0 || lsb < 0 || xlsb < 0) {
        perror("read");
        close(fd);
        return 1;
    }

    // Combine temperature bytes
    adc_T = (msb << 12) | (lsb << 4) | (xlsb >> 4);

    // Calculate temperature
    var1 = (adc_T / 16384.0 - dig_T1 / 1024.0) * dig_T2;

    var2 = (adc_T / 131072.0 - dig_T1 / 8192.0)
         * (adc_T / 131072.0 - dig_T1 / 8192.0)
         * dig_T3;

    temperature = (var1 + var2) / 5120.0;

    printf("Temperature: %.2f C\n", temperature);

    close(fd);

    return 0;
}
