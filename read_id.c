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

    // Read device ID
    id = i2c_smbus_read_byte_data(fd, 0xD0);

    if (id < 0) {
        perror("read");
        close(fd);
        return 1;
    }

    printf("Device ID: 0x%02X\n", id);

    close(fd);

    return 0;
}
