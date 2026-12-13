# Guía de Archivos y Estructura del Repositorio (`I2C_Master`)

Este documento describe la organización estandarizada del repositorio del periférico **I2C Master** para su integración en la consola **KUBIX (SoC FemtoRV32)** y detalla la migración realizada desde las carpetas originales por criterio (`C1`–`C4`).

---

## 1. Arquitectura General del Repositorio

```text
.
├── .github/ISSUE_TEMPLATE/tarea.yml    # Plantilla de issues para GitHub Projects
├── planificacion/README.md             # Guía de gestión y seguimiento en GitHub Projects
├── diagramas/                          # Diagramas generales de la consola (KUBIX) y flujo de puntajes
├── cores/i2c/
│   ├── README.md                       # Especificación del IP: función, registros CSR, errores y criterios
│   ├── diagramas/                      # Diagramas de flujo, bloques, FSM/ASMD y EEPROM (.md, .png, .pdf)
│   ├── rtl/
│   │   ├── Makefile                    # Automatización: sim, sim_post_syn y svg
│   │   ├── perip_i2c.v                 # Adaptador al bus FemtoRV32 (0x00460000)
│   │   ├── peripheral_i2c.v            # Banco de registros CSR
│   │   ├── i2c_master_core.v           # Núcleo FSM + Datapath Open-Drain I2C
│   │   ├── *_TB.v / *_sim.gtkw / *.svg # Testbenches, formas de onda y esquemáticos por módulo
│   │   └── integracion_tb.v / ft24c256a_model.v
│   └── firmware/
│       ├── i2c_regs.h                  # Definiciones de direcciones base, offsets y máscaras CSR
│       ├── hwi2c.h                     # Interfaz pública del driver C bare-metal
│       └── hwi2c.c                     # Implementación unificada del driver I2C y rutinas EEPROM
├── firmware/
│   └── i2c_test/main.c                 # Programa de prueba de integración SoC + EEPROM
├── demo_colorlight/I9_CRIUS_definitivo/# Evidencia de síntesis y pruebas en hardware FPGA Colorlight i9
├── docs/
│   ├── GUIA_DE_ARCHIVOS.md             # Este documento
│   ├── Especificaciones_y_restricciones.md
│   └── datasheets/                     # Enlaces a hojas de datos (AT24CXX EEPROM y Renesas I2C)
└── README.md                           # Documentación principal del repositorio
```

---

## 2. Tabla de Migración desde la Estructura Anterior

| Ubicación Anterior | Nueva Ubicación | Observaciones |
| :--- | :--- | :--- |
| `.github/ISSUE_TEMPLATE/tarea.yml` | `.github/ISSUE_TEMPLATE/tarea.yml` | Conservado en la raíz para habilitar formularios de GitHub. |
| `planificacion/README.md` | `planificacion/README.md` | Conservado sin cambios. |
| `C1 Especificaciones y restricciones./Especificaciones y restricciones.md` | `cores/i2c/README.md` y `docs/Especificaciones_y_restricciones.md` | Tabla de registros CSR, interfaces y manejo de errores integrados en `cores/i2c/README.md`. |
| `C1 Especificaciones y restricciones./Datasheets/*` | `docs/datasheets/*` | Hojas de datos de referencia preservadas en `docs/`. |
| `C2 Modelo y arquitectura del sistema/Modelo y arquitectura del sistema1.md` | `cores/i2c/diagramas/Modelo_y_arquitectura_I2C.md` | Documentación arquitectónica movida al directorio de diagramas del core. |
| `C3. Implementación técnica/Cores/*.v` | `cores/i2c/rtl/*.v` | Módulos RTL (`perip_i2c.v`, `peripheral_i2c.v`, `i2c_master_core.v`) ubicados junto al `Makefile`. |
| `C4. Integración Hardware-Software/Firmware/` | `cores/i2c/firmware/` (`i2c_regs.h`, `hwi2c.h`, `hwi2c.c`) | Driver consolidado en `hwi2c.c` + cabeceras CSR. |
| `diagramas/protocolo/*.md` | `diagramas/*.md` | Diagramas generales de flujo y almacenamiento de puntajes en la raíz de `diagramas/`. |

---

## 3. Archivos Pendientes por Incorporar Localmente
1. **Testbenches y ondas (`cores/i2c/rtl/`):** Añadir `perip_i2c_TB.v`, `peripheral_i2c_TB.v`, `i2c_master_core_TB.v`, `integracion_tb.v`, `ft24c256a_model.v`, sus archivos `*_sim.gtkw` y ejecutar `make svg` para generar los `*.svg`.
2. **Diagramas exportados (`cores/i2c/diagramas/` y `diagramas/`):** Exportar desde draw.io en formato `.png` y `.pdf` los diagramas enlazados en `Modelo_y_arquitectura_I2C.md` y los diagramas generales de KUBIX.
3. **Evidencia de hardware (`demo_colorlight/I9_CRIUS_definitivo/`):** Copiar la carpeta completa con el proyecto de síntesis y pruebas en la FPGA Colorlight i9.
