/* Driver del I9 adaptado para el firmware compartido del juego. */
#include "hwi2c.h"
#include "i2c_regs.h"

#define I2C_QUARTER_HZ 100000u
#define I2C_MIN_QUARTER_CYCLES 4u

/* Limite en iteraciones, no en milisegundos; evita espera infinita. */
#define POLL_LIMIT 100000u
#define STATUS_IDLE_DONE (I2C_STATUS_READY | I2C_STATUS_DONE)
#define STATUS_HELD_DONE (STATUS_IDLE_DONE | I2C_STATUS_BUS_HOLD)

static volatile uint32_t *const registers = (volatile uint32_t *)(uintptr_t)I2C_BASE;

static uint32_t hw_i2c_read(uint32_t offset)
{
    return registers[offset / 4u];
}

static void hw_i2c_write(uint32_t offset, uint32_t value)
{
    registers[offset / 4u] = value;
}

void hw_i2c_reset(void)
{
    /* Un solo acceso genera el strobe. No escribir cero despues. */
    hw_i2c_write(I2C_CTRL, I2C_CMD_SW_RST);
}

static int wait_ready(uint32_t *status)
{
    for (uint32_t i = 0; i < POLL_LIMIT; ++i) {
        *status = hw_i2c_read(I2C_STATUS) & I2C_STATUS_MASK;
        if (*status & I2C_STATUS_READY) return HW_I2C_OK;
    }
    hw_i2c_reset();
    return HW_I2C_TIMEOUT;
}

int hw_i2c_init(uint32_t clk_hz)
{
    if (clk_hz == 0u)
        return HW_I2C_ARG;

    uint32_t cycles_per_quarter = (clk_hz - 1u) / I2C_QUARTER_HZ + 1u;
    if (cycles_per_quarter < I2C_MIN_QUARTER_CYCLES)
        cycles_per_quarter = I2C_MIN_QUARTER_CYCLES;
    uint32_t prescaler = cycles_per_quarter - 1u;

    hw_i2c_reset();
    hw_i2c_write(I2C_PRESCALER, prescaler);
    if ((hw_i2c_read(I2C_PRESCALER) & I2C_PRESCALER_MASK) != prescaler)
        return HW_I2C_STATE;
    for (uint32_t i = 0; i < POLL_LIMIT; ++i) {
        if ((hw_i2c_read(I2C_STATUS) & I2C_STATUS_MASK) == I2C_STATUS_READY)
            return HW_I2C_OK;
    }
    hw_i2c_reset();
    return HW_I2C_TIMEOUT;
}

/* Espera READY=0 antes del nuevo READY|DONE para descartar DONE anterior. */
static int command(uint32_t cmd, uint32_t expected, int require_hold)
{
    uint32_t s;
    int rc = wait_ready(&s);
    if (rc) return rc;
    if (require_hold && !(s & I2C_STATUS_BUS_HOLD)) return HW_I2C_STATE;
    hw_i2c_write(I2C_CTRL, cmd);
    uint32_t busy_seen = 0;
    for (uint32_t i = 0; i < POLL_LIMIT; ++i) {
        s = hw_i2c_read(I2C_STATUS) & I2C_STATUS_MASK;
        if (!(s & I2C_STATUS_READY)) busy_seen = 1;
        if (busy_seen && (s & (I2C_STATUS_READY | I2C_STATUS_DONE)) ==
                         (I2C_STATUS_READY | I2C_STATUS_DONE)) {
            /* El nucleo genera STOP automaticamente ante NACK. */
            if (s & I2C_STATUS_ACK_ERR) return HW_I2C_NACK;
            if (s == expected)
                return HW_I2C_OK;
            hw_i2c_reset();
            return HW_I2C_STATE;
        }
    }
    hw_i2c_reset();
    return HW_I2C_TIMEOUT;
}

int hw_i2c_start(uint8_t address, uint8_t read_mode)
{
    if (address > I2C_ADDR_MASK || read_mode > 1u) return HW_I2C_ARG;
    return command(((uint32_t)address << I2C_ADDR_SHIFT) | I2C_CMD_START |
                   (read_mode ? I2C_CMD_RW : 0u), STATUS_HELD_DONE, 0);
}

int hw_i2c_write_byte(uint8_t value)
{
    uint32_t s;
    int rc = wait_ready(&s);
    if (rc) return rc;
    if (!(s & I2C_STATUS_BUS_HOLD)) return HW_I2C_STATE;
    hw_i2c_write(I2C_DATA, value);
    return command(I2C_CMD_WRITE, STATUS_HELD_DONE, 1);
}

int hw_i2c_read_byte(uint8_t *value, uint8_t last)
{
    if (!value || last > 1u) return HW_I2C_ARG;
    int rc = command(I2C_CMD_READ | (last ? I2C_CMD_STOP : 0u),
                     last ? STATUS_IDLE_DONE : STATUS_HELD_DONE, 1);
    if (!rc) *value = (uint8_t)(hw_i2c_read(I2C_DATA) & I2C_DATA_MASK);
    return rc;
}

int hw_i2c_stop(void)
{
    return command(I2C_CMD_STOP, STATUS_IDLE_DONE, 1);
}
