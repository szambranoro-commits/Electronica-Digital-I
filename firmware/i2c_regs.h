#ifndef KUBIX_I2C_REGS_H
#define KUBIX_I2C_REGS_H

/* Una definición de I2C_BASE del proyecto tiene prioridad. */
#ifndef I2C_BASE
#ifdef I2C_EEPROM_LITEX
#include <generated/mem.h>
#define I2C_BASE I2C_EEPROM_BASE
#else
#define I2C_BASE 0x00460000u
#endif
#endif

#define I2C_CTRL             0x00u
#define I2C_STATUS           0x04u
#define I2C_DATA             0x08u
#define I2C_PRESCALER        0x0cu

#define I2C_CMD_START        (1u << 0)
#define I2C_CMD_STOP         (1u << 1)
#define I2C_CMD_WRITE        (1u << 2)
#define I2C_CMD_READ         (1u << 3)
#define I2C_CMD_RW           (1u << 4)
#define I2C_CMD_SW_RST       (1u << 5)
#define I2C_ADDR_SHIFT       8u
#define I2C_ADDR_MASK        0x7fu

#define I2C_STATUS_READY     (1u << 0)
#define I2C_STATUS_BUS_HOLD  (1u << 1)
#define I2C_STATUS_DONE      (1u << 2)
#define I2C_STATUS_ACK_ERR   (1u << 3)
#define I2C_STATUS_MASK      0x0fu
#define I2C_DATA_MASK        0xffu
#define I2C_PRESCALER_MASK   0xffffu

#endif
