# BME280 I2C Exercise

read_id.c - Reads the device ID from register 0xD0.

temperature.c - Reads the calibration and temperature registers and calculates the temperature using the formula from the datasheet.

test_temperature.c - Tests the temperature calculation using sample values.

Both programs were cross compiled successfully for Raspberry Pi 5.

The calculation was tested on the Linux VM.

Test result: 20.08 C.

