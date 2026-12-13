# I2C Master

**KUBIX2026 · Periférico I9**

Selecciona una sección para encontrar los archivos del repositorio.

## Índice

| Sección | Contenido | Acceso |
| :--- | :--- | :--- |
| 01. Documentación | Especificaciones, restricciones y referencias | [Ver archivos](#01-documentación) |
| 02. Diagramas | Modelo, arquitectura y diagramas del sistema | [Ver archivos](#02-diagramas) |
| 03. Hardware | Código Verilog y Makefile | [Ver archivos](#03-hardware-rtl) |
| 04. Firmware | Código C, cabeceras y ejemplo de uso | [Ver archivos](#04-firmware-en-c) |
| 05. Demostración | Colorlight | [Ver archivos](#05-demostración) |
| 06. Planificación | Organización del proyecto | [Ver archivos](#06-planificación) |

---

## 01. Documentación

[📁 Abrir carpeta `docs/`](docs/)

- [Especificaciones y restricciones](docs/Especificaciones_y_restricciones.md)
- [Guía de archivos](docs/GUIA_DE_ARCHIVOS.md)
- [📁 Datasheets](docs/datasheets/)
  - [I2C](docs/datasheets/I2C.md)
  - [EEPROM](docs/datasheets/EEPROM.md)

[↑ Volver al índice](#índice)

## 02. Diagramas

[📁 Abrir carpeta `diagramas/`](diagramas/)

- [Índice de diagramas](diagramas/README.md)
- [Modelo y arquitectura I2C](diagramas/Modelo_y_arquitectura_I2C.md)
- [Diagrama de bloques I2C](diagramas/Diagrama_de_bloques_I2C.md)
- [Almacenamiento y visualización de puntajes](diagramas/Almacenamiento_y_visualizacion_de_puntajes.md)

[↑ Volver al índice](#índice)

## 03. Hardware RTL

[📁 Abrir carpeta `rtl/`](rtl/)

- [Interfaz del periférico — `perip_i2c.v`](rtl/perip_i2c.v)
- [Control del periférico — `peripheral_i2c.v`](rtl/peripheral_i2c.v)
- [Núcleo I2C — `i2c_master_core.v`](rtl/i2c_master_core.v)
- [Makefile](rtl/Makefile)

[↑ Volver al índice](#índice)

## 04. Firmware en C

[📁 Abrir carpeta `firmware/`](firmware/)

- [README del firmware](firmware/README.md)
- Controlador I2C: [`hwi2c.c`](firmware/hwi2c.c) · [`hwi2c.h`](firmware/hwi2c.h)
- Controlador EEPROM: [`i2c_eeprom.c`](firmware/i2c_eeprom.c) · [`i2c_eeprom.h`](firmware/i2c_eeprom.h)
- [Mapa de registros — `i2c_regs.h`](firmware/i2c_regs.h)
- [Ejemplo de uso — `i2c_eeprom_example.c`](firmware/i2c_eeprom_example.c)

[↑ Volver al índice](#índice)

## 05. Demostración

[📁 Abrir carpeta `demo_colorlight/`](demo_colorlight/)

- [README de I9_CRIUS_definitivo](demo_colorlight/I9_CRIUS_definitivo/README.md)

[↑ Volver al índice](#índice)

## 06. Planificación

[📁 Abrir carpeta `planificacion/`](planificacion/)

- [README de planificación](planificacion/README.md)

[↑ Volver al índice](#índice)

---

<details>
<summary>Otros archivos del repositorio</summary>

- [Configuración de archivos ignorados — `.gitignore`](.gitignore)
- [Plantilla de tareas](.github/ISSUE_TEMPLATE/tarea.yml)

</details>

[Inicio del repositorio](https://github.com/KUBIX2026/I2C_Master) · [Historial de commits](https://github.com/KUBIX2026/I2C_Master/commits/main/) · [Issues](https://github.com/KUBIX2026/I2C_Master/issues) · [Pull requests](https://github.com/KUBIX2026/I2C_Master/pulls)
