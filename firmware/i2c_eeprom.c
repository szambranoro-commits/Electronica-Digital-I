#include "i2c_eeprom.h"

/* Cada sondeo incluye 9 pulsos a <=25 kHz. 24 intentos cubren los 5 ms de tWR. */
#define EEPROM_ACK_ATTEMPTS 24u

int i2c_init(uint32_t clk_hz)
{
    return hw_i2c_init(clk_hz);
}

int eeprom_probe(void)
{
    int result = hw_i2c_start(EEPROM_ADDR, 0u);
    if (result == HW_I2C_OK)
        result = hw_i2c_stop();
    return result;
}

static int eeprom_wait_write(void)
{
    for (unsigned attempt = 0; attempt < EEPROM_ACK_ATTEMPTS; ++attempt) {
        int result = eeprom_probe();
        if (result != HW_I2C_NACK)
            return result;
    }
    return HW_I2C_TIMEOUT;
}

static int eeprom_set_pointer(uint16_t addr)
{
    int result = hw_i2c_start(EEPROM_ADDR, 0u);
    if (result == HW_I2C_OK)
        result = hw_i2c_write_byte((uint8_t)(addr >> 8));
    if (result == HW_I2C_OK)
        result = hw_i2c_write_byte((uint8_t)addr);
    return result;
}

int eeprom_write(uint16_t addr, uint8_t dato)
{
    if (addr >= EEPROM_SIZE)
        return HW_I2C_ARG;

    int result = eeprom_set_pointer(addr);
    if (result == HW_I2C_OK)
        result = hw_i2c_write_byte(dato);
    if (result == HW_I2C_OK)
        result = hw_i2c_stop();
    if (result == HW_I2C_OK)
        result = eeprom_wait_write();
    return result;
}

static int valid_range(uint16_t addr, const void *datos, size_t count)
{
    return addr < EEPROM_SIZE && count <= EEPROM_SIZE - addr &&
           (count == 0u || datos != NULL);
}

int eeprom_write_block(uint16_t addr, const uint8_t *datos, size_t count)
{
    if (!valid_range(addr, datos, count))
        return HW_I2C_ARG;

    // Una escritura por byte como en I9. Funciona al cruzar límites de página.
    for (size_t n = 0; n < count; ++n) {
        int result = eeprom_write((uint16_t)(addr + n), datos[n]);
        if (result != HW_I2C_OK)
            return result;
    }
    return HW_I2C_OK;
}

int eeprom_read_block(uint16_t addr, uint8_t *datos, size_t count)
{
    if (!valid_range(addr, datos, count))
        return HW_I2C_ARG;
    if (count == 0u)
        return HW_I2C_OK;

    int result = eeprom_set_pointer(addr);
    if (result == HW_I2C_OK)
        result = hw_i2c_start(EEPROM_ADDR, 1u);
    for (size_t n = 0; n < count && result == HW_I2C_OK; ++n)
        result = hw_i2c_read_byte(&datos[n], n + 1u == count);
    return result;
}

int eeprom_read(uint16_t addr, uint8_t *dato)
{
    return eeprom_read_block(addr, dato, 1u);
}
