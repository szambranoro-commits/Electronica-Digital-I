# I2C Master para Consola de Videojuegos KUBIX (Almacenamiento EEPROM)

Controlador maestro **$I^2C$ (*Inter-Integrated Circuit*)** implementado en Verilog e integrado como periférico mapeado en memoria (MMIO) dentro del SoC **FemtoRV32** (`0x00460000` – `0x0046FFFF`). Su función principal es gestionar la lectura y escritura no volátil de puntajes altos (*High Scores*), configuraciones y estados de juego en una memoria **EEPROM** externa (`0x50`).

---

## Estructura del Repositorio

```text
├── .github/ISSUE_TEMPLATE/tarea.yml      # Plantilla de issues del proyecto
├── planificacion/README.md               # Planificación y seguimiento (GitHub Projects)
├── diagramas/                            # Diagramas generales de la consola (KUBIX)
├── cores/i2c/
│   ├── README.md                         # Especificación del periférico, CSR, errores y criterios
│   ├── diagramas/                        # Diagramas de flujo, bloques, FSM/ASMD y EEPROM
│   ├── rtl/                              # Código RTL (perip_i2c, peripheral_i2c, i2c_master_core) y Makefile
│   └── firmware/                         # Driver C bare-metal (i2c_regs.h, hwi2c.h, hwi2c.c)
├── firmware/i2c_test/main.c              # Programa de prueba de integración con EEPROM
├── demo_colorlight/I9_CRIUS_definitivo/  # Evidencia de síntesis y validación en hardware FPGA
└── docs/GUIA_DE_ARCHIVOS.md              # Guía detallada de organización y migración de archivos
```

---

## Resumen Técnico del Periférico (`cores/i2c`)

- **Dirección Base en SoC:** `0x00460000` – `0x0046FFFF` (`cs[7]`).
- **Registros CSR:**
  - `0x00` (`I2C_CTRL`): Comandos `START`, `STOP`, `WRITE`, `READ`, `RW`, `SW_RST` y `SLAVE_ADDR[14:8]`.
  - `0x04` (`I2C_STATUS`): Banderas `READY`, `BUS_HOLD`, `DONE` y `ACK_ERR`.
  - `0x08` (`I2C_DATA`): Buffer de transmisión (`tx_data`) y recepción (`rx_data`).
  - `0x0C` (`I2C_PRESCALER`): Divisor de reloj ($\text{reset} = 62 \rightarrow \approx 100\text{ kHz}$ @ $25\text{ MHz}$).
- **Características de Hardware:** Salidas *Open-Drain* (`1'b0` / `1'bZ`), sincronizadores de entrada 2-FF, soporte de *Clock Stretching* y aborto automático con `STOP` ante `NACK`.

Para detalles completos de registros, simulación y síntesis, consultar [`cores/i2c/README.md`](cores/i2c/README.md) y [`docs/GUIA_DE_ARCHIVOS.md`](docs/GUIA_DE_ARCHIVOS.md).
