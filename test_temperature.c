#include <stdio.h>

int main()
{
    int data[6] = {0x9B, 0x6F, 0xD4, 0x68, 0x32, 0x00};

    int dig_T1, dig_T2, dig_T3;
    int msb = 0x7E;
    int lsb = 0xED;
    int xlsb = 0x00;
    int adc_T;

    double var1, var2, temperature;

    // Combine calibration bytes
    dig_T1 = data[0] | (data[1] << 8);
    dig_T2 = (short)(data[2] | (data[3] << 8));
    dig_T3 = (short)(data[4] | (data[5] << 8));

    // Combine temperature bytes
    adc_T = (msb << 12) | (lsb << 4) | (xlsb >> 4);

    // Calculate temperature
    var1 = (adc_T / 16384.0 - dig_T1 / 1024.0) * dig_T2;

    var2 = (adc_T / 131072.0 - dig_T1 / 8192.0)
         * (adc_T / 131072.0 - dig_T1 / 8192.0)
         * dig_T3;

    temperature = (var1 + var2) / 5120.0;

    printf("dig_T1: %d\n", dig_T1);
    printf("dig_T2: %d\n", dig_T2);
    printf("dig_T3: %d\n", dig_T3);
    printf("Raw temperature: %d\n", adc_T);
    printf("Test temperature: %.2f C\n", temperature);

    return 0;
}
