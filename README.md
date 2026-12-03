# BME280 I2C Exercise

read_id.c - Reads the device ID from register 0xD0.

temperature.c - Reads the temperature using the formula from the datasheet.

test_temperature.c - Tests the temperature calculation using sample values.

Registers:

0xD0 - Device ID

0x88 - 0x89 - dig_T1

0x8A - 0x8B - dig_T2

0x8C - 0x8D - dig_T3

0xF2 - Humidity control

0xF4 - Measurement control

0xFA - 0xFC - Raw temperature

I2C was enabled in Buildroot.

Both I2C programs were cross compiled successfully for Raspberry Pi 5.

The temperature calculation was tested on the Linux VM.

Test result: 20.08 C.

The programs were not tested on real hardware because I did not have the BME280 sensor.
