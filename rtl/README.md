# I2C Master | KUBIX2026

**Periférico I9 · Electrónica Digital · Implementación RTL en Verilog y control en C**

![HDL](https://img.shields.io/badge/HDL-Verilog-2563EB) ![Firmware](https://img.shields.io/badge/Firmware-C-475569) ![Protocolo](https://img.shields.io/badge/Protocolo-I2C-0F766E) ![Memoria](https://img.shields.io/badge/EEPROM-24C256-0F766E)

[**Comenzar**](#comienza-aquí) · [Arquitectura](#arquitectura-del-periférico) · [Hardware](#hardware-rtl) · [Firmware](#firmware-en-c) · [Documentación](#documentación-y-diseño) · [Integración](#integración-con-el-soc) · [Historial](https://github.com/KUBIX2026/I2C_Master/commits/main/)

---

Este repositorio reúne los archivos de diseño, implementación y documentación del periférico **I2C Master**, orientado a la comunicación entre un procesador y una memoria EEPROM externa. El proyecto separa la lógica digital del protocolo, la interfaz con el procesador y las funciones de software que permiten realizar operaciones de lectura y escritura.

El propósito de este README es facilitar la navegación del repositorio y orientar al lector hacia los archivos que necesita, sin exigir que revise todas las carpetas en orden.

## Comienza aquí

**¿Qué quieres hacer?** Selecciona una ruta de consulta según tu objetivo.

| Objetivo | Ruta recomendada |
| :--- | :--- |
| Comprender el propósito y alcance del proyecto | [Especificaciones y restricciones](docs/Especificaciones_y_restricciones.md) → [Modelo y arquitectura](diagramas/Modelo_y_arquitectura_I2C.md) |
| Conocer el funcionamiento del protocolo | [Referencia I2C](docs/datasheets/I2C.md) → [Diagrama de bloques](diagramas/Diagrama_de_bloques_I2C.md) |
| Revisar la implementación en Verilog | [Hardware RTL](#hardware-rtl) → [Núcleo I2C](rtl/i2c_master_core.v) |
| Programar la EEPROM desde C | [Firmware en C](#firmware-en-c) → [Ejemplo de uso](firmware/i2c_eeprom_example.c) |
| Integrar el periférico al procesador | [Integración con el SoC](#integración-con-el-soc) → [Mapa de registros](firmware/i2c_regs.h) |
| Comprender el almacenamiento de puntajes | [Almacenamiento y visualización de puntajes](diagramas/Almacenamiento_y_visualizacion_de_puntajes.md) |
| Consultar las pruebas y referencias de placa | [Pruebas y demostración](#pruebas-y-demostración) |
| Encontrar la función de cada archivo | [Guía de archivos](docs/GUIA_DE_ARCHIVOS.md) → [Mapa del repositorio](#mapa-del-repositorio) |

> [!TIP]
> Si eres nuevo en el proyecto, comienza por las especificaciones, continúa con el diagrama de bloques y termina con el código RTL y el ejemplo en C.

## Arquitectura del periférico

El siguiente esquema presenta una vista funcional de las capas del proyecto. Los detalles de señales, interfaces y estados se encuentran en los documentos y módulos correspondientes.

```mermaid
flowchart TB
    A[Programa en C] --> B[Controlador EEPROM e I2C]
    B --> C[Procesador y acceso a registros MMIO]
    C --> D[perip_i2c.v]
    D --> E[peripheral_i2c.v]
    E --> F[i2c_master_core.v]
    F <-->|SDA / SCL| G[EEPROM externa]
    classDef sw fill:#e0f2fe,stroke:#0369a1,color:#0c4a6e;
    classDef hw fill:#ccfbf1,stroke:#0f766e,color:#134e4a;
    class A,B,C sw;
    class D,E,F,G hw;
```

Para profundizar, consulta el [modelo y arquitectura del sistema](diagramas/Modelo_y_arquitectura_I2C.md), el [diagrama de bloques](diagramas/Diagrama_de_bloques_I2C.md) y la [guía de archivos](docs/GUIA_DE_ARCHIVOS.md).

[Volver al inicio](#i2c-master--kubix2026)

## Mapa del repositorio

| Carpeta | Contenido | Entrada recomendada |
| :--- | :--- | :--- |
| [`rtl/`](rtl/) | Implementación del periférico en Verilog y Makefile | [Módulo de integración](rtl/perip_i2c.v) |
| [`firmware/`](firmware/) | Controlador I2C, API EEPROM y ejemplo en C | [README del firmware](firmware/README.md) |
| [`diagramas/`](diagramas/) | Diseño, arquitectura y aplicación de almacenamiento | [Índice de diagramas](diagramas/README.md) |
| [`docs/`](docs/) | Especificaciones, guía técnica y referencias | [Guía de archivos](docs/GUIA_DE_ARCHIVOS.md) |
| [`docs/datasheets/`](docs/datasheets/) | Referencias del protocolo y de la EEPROM | [I2C](docs/datasheets/I2C.md) · [EEPROM](docs/datasheets/EEPROM.md) |
| [`demo_colorlight/`](demo_colorlight/) | Referencia de la demostración en Colorlight | [README de la demostración](demo_colorlight/I9_CRIUS_definitivo/README.md) |
| [`planificacion/`](planificacion/) | Organización y planificación del proyecto | [README de planificación](planificacion/README.md) |
| [`.github/`](.github/) | Configuración de GitHub | [Plantilla de tareas](.github/ISSUE_TEMPLATE/tarea.yml) |

<details>
<summary><strong>Expandir árbol de archivos</strong></summary>

```text
I2C_Master/
├── README.md
├── .gitignore
├── .github/
│   └── ISSUE_TEMPLATE/tarea.yml
├── rtl/
│   ├── Makefile
│   ├── perip_i2c.v
│   ├── peripheral_i2c.v
│   └── i2c_master_core.v
├── firmware/
│   ├── README.md
│   ├── hwi2c.c
│   ├── hwi2c.h
│   ├── i2c_eeprom.c
│   ├── i2c_eeprom.h
│   ├── i2c_eeprom_example.c
│   └── i2c_regs.h
├── diagramas/
│   ├── README.md
│   ├── Almacenamiento_y_visualizacion_de_puntajes.md
│   ├── Diagrama_de_bloques_I2C.md
│   └── Modelo_y_arquitectura_I2C.md
├── docs/
│   ├── Especificaciones_y_restricciones.md
│   ├── GUIA_DE_ARCHIVOS.md
│   └── datasheets/
│       ├── EEPROM.md
│       └── I2C.md
├── demo_colorlight/
│   └── I9_CRIUS_definitivo/README.md
└── planificacion/
    └── README.md
```

</details>

[Volver al inicio](#i2c-master--kubix2026)

## Hardware RTL

La implementación de hardware se encuentra en [`rtl/`](rtl/). La lectura recomendada comienza por el módulo de integración y desciende hasta el núcleo del protocolo.

| Orden | Archivo | Función dentro del diseño |
| :---: | :--- | :--- |
| 01 | [`perip_i2c.v`](rtl/perip_i2c.v) | Interfaz de integración del periférico con el sistema. |
| 02 | [`peripheral_i2c.v`](rtl/peripheral_i2c.v) | Adaptación de las operaciones del periférico y sus registros al núcleo. |
| 03 | [`i2c_master_core.v`](rtl/i2c_master_core.v) | Lógica central del protocolo I2C, secuencias y control de SDA/SCL. |
| 04 | [`Makefile`](rtl/Makefile) | Reglas de ejecución y construcción disponibles para el RTL. |

<details>
<summary><strong>¿Qué revisar para entender el protocolo?</strong></summary>

- Generación de START, START repetido y STOP.
- Transmisión y recepción de datos.
- Reconocimiento ACK/NACK.
- Control del reloj SCL y de la línea SDA.
- Máquina de estados y señales de control.

Consulta el [núcleo RTL](rtl/i2c_master_core.v) junto con la [referencia I2C](docs/datasheets/I2C.md) y las [restricciones del proyecto](docs/Especificaciones_y_restricciones.md).

</details>

## Firmware en C

La carpeta [`firmware/`](firmware/) contiene el software de acceso al periférico. Para una aplicación que utiliza la EEPROM, el punto de entrada recomendado es la cabecera [`i2c_eeprom.h`](firmware/i2c_eeprom.h).

| Archivo | Uso |
| :--- | :--- |
| [`i2c_eeprom.h`](firmware/i2c_eeprom.h) | API de lectura, escritura e inicialización de la EEPROM. |
| [`i2c_eeprom.c`](firmware/i2c_eeprom.c) | Implementación de las operaciones de almacenamiento. |
| [`hwi2c.h`](firmware/hwi2c.h) | Interfaz de bajo nivel y códigos de retorno. |
| [`hwi2c.c`](firmware/hwi2c.c) | Acceso al controlador I2C desde C. |
| [`i2c_regs.h`](firmware/i2c_regs.h) | Dirección base, registros y definiciones de control. |
| [`i2c_eeprom_example.c`](firmware/i2c_eeprom_example.c) | Ejemplo de utilización de la API. |

<details>
<summary><strong>Ruta rápida para lectura y escritura</strong></summary>

1. Consulta las declaraciones de la [API EEPROM](firmware/i2c_eeprom.h).
2. Revisa el reloj real del periférico y el [mapa de registros](firmware/i2c_regs.h).
3. Inicializa el controlador y comprueba la respuesta del dispositivo.
4. Utiliza las operaciones de lectura y escritura descritas en el [ejemplo en C](firmware/i2c_eeprom_example.c).
5. Comprueba los códigos de retorno definidos en [hwi2c.h](firmware/hwi2c.h).

Los parámetros y las firmas vigentes son los que figuran en las cabeceras del repositorio. No dupliques el mapa de registros en la aplicación.

</details>

**Lectura complementaria:** [documentación del firmware](firmware/README.md).

[Volver al inicio](#i2c-master--kubix2026)

## Documentación y diseño

### Especificaciones y referencias

- [Especificaciones y restricciones](docs/Especificaciones_y_restricciones.md): punto de partida para comprender los requisitos del diseño.
- [Referencia del protocolo I2C](docs/datasheets/I2C.md): conceptos y características de comunicación.
- [Referencia de la EEPROM](docs/datasheets/EEPROM.md): documentación asociada al dispositivo de almacenamiento.
- [Guía de archivos](docs/GUIA_DE_ARCHIVOS.md): orientación técnica para localizar los componentes del proyecto.

### Diagramas del sistema

| Documento | Pregunta que ayuda a responder |
| :--- | :--- |
| [Modelo y arquitectura I2C](diagramas/Modelo_y_arquitectura_I2C.md) | ¿Cómo se organiza el sistema? |
| [Diagrama de bloques I2C](diagramas/Diagrama_de_bloques_I2C.md) | ¿Qué bloques intervienen en la comunicación? |
| [Almacenamiento y visualización de puntajes](diagramas/Almacenamiento_y_visualizacion_de_puntajes.md) | ¿Cómo se relaciona el periférico con la aplicación? |

[Consultar todos los diagramas](diagramas/) · [Volver al inicio](#i2c-master--kubix2026)

## Integración con el SoC

Para incorporar el periférico a un sistema con procesador, utiliza los módulos de [`rtl/`](rtl/) y los controladores de [`firmware/`](firmware/).

<details>
<summary><strong>Lista de comprobación para el equipo de integración</strong></summary>

- [ ] Incorporar los tres módulos RTL y revisar los puertos del [módulo superior](rtl/perip_i2c.v).
- [ ] Confirmar la dirección base y los offsets en [i2c_regs.h](firmware/i2c_regs.h).
- [ ] Comprobar que la región MMIO no se solapa con la de otros periféricos.
- [ ] Añadir los archivos C y sus cabeceras a la compilación del firmware.
- [ ] Utilizar la frecuencia real del reloj al inicializar el controlador.
- [ ] Comprobar la asignación de pines, tensión y resistencias pull-up para la placa empleada.
- [ ] Verificar la respuesta del dispositivo antes de escribir datos.
- [ ] Realizar una prueba de escritura y lectura en una región de memoria reservada para pruebas.

</details>

> [!IMPORTANT]
> La dirección MMIO del periférico, la dirección I2C del dispositivo y la dirección interna de la EEPROM son conceptos diferentes. Comprueba las definiciones vigentes en [i2c_regs.h](firmware/i2c_regs.h) e [i2c_eeprom.h](firmware/i2c_eeprom.h) antes de integrar el sistema.

## Pruebas y demostración

| Recurso | Consulta |
| :--- | :--- |
| Reglas de ejecución del RTL | [rtl/Makefile](rtl/Makefile) |
| Ejemplo de aplicación en C | [firmware/i2c_eeprom_example.c](firmware/i2c_eeprom_example.c) |
| Referencia de la plataforma Colorlight | [README de I9_CRIUS_definitivo](demo_colorlight/I9_CRIUS_definitivo/README.md) |

Para consultar una copia local del proyecto:

```bash
git clone https://github.com/KUBIX2026/I2C_Master.git
cd I2C_Master
```

Consulta el Makefile y la documentación antes de ejecutar pruebas. Los comandos de síntesis y simulación, las asignaciones de pines y los archivos generados dependen de la versión y la placa utilizada. No traslades las restricciones de una placa a otra sin revisarlas.

[Volver al inicio](#i2c-master--kubix2026)

## Seguimiento del proyecto

| Recurso | Acceso |
| :--- | :--- |
| Planificación | [planificacion/README.md](planificacion/README.md) |
| Historial de desarrollo | [Commits de main](https://github.com/KUBIX2026/I2C_Master/commits/main/) |
| Tareas y problemas | [Issues](https://github.com/KUBIX2026/I2C_Master/issues) |
| Propuestas de integración | [Pull requests](https://github.com/KUBIX2026/I2C_Master/pulls) |

Al reportar un problema técnico, incluye la versión o commit utilizado, la placa, el procedimiento ejecutado, el comportamiento esperado y el resultado obtenido. Adjunta registros o capturas de simulación cuando corresponda.

---

**KUBIX2026 · Periférico I9 — I2C Master**

[Inicio](#i2c-master--kubix2026) · [Mapa del repositorio](#mapa-del-repositorio) · [Hardware](#hardware-rtl) · [Firmware](#firmware-en-c) · [Integración](#integración-con-el-soc)
