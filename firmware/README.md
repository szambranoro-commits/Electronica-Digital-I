# Firmware de Integración

Este directorio contiene los programas de prueba e integración en C para el SoC FemtoRV32. Los drivers propios de cada periférico se alojan en `cores/<periferico>/firmware/`.

- `i2c_test/main.c`: Programa de verificación del controlador `I2C_Master` y escritura/lectura de puntajes en memoria EEPROM (`0x50`).
