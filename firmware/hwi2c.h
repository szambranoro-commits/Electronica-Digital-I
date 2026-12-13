#ifndef KUBIX_HWI2C_H
#define KUBIX_HWI2C_H

#include <stdint.h>

enum hw_i2c_result {
    HW_I2C_OK = 0,
    HW_I2C_TIMEOUT = -1,
    HW_I2C_NACK = -2,
    HW_I2C_ARG = -3,
    HW_I2C_STATE = -4
};

/* clk_hz es el reloj real del periférico en Hz. Configura SCL nominal a <=25 kHz. */
int hw_i2c_init(uint32_t clk_hz);
void hw_i2c_reset(void);
int hw_i2c_start(uint8_t address, uint8_t read_mode);
int hw_i2c_write_byte(uint8_t value);
int hw_i2c_read_byte(uint8_t *value, uint8_t last);
int hw_i2c_stop(void);

#endif
