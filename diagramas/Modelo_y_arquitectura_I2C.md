## 1. Modelo y Arquitectura del Sistema (Criterio C2)

### 1.1 Diagrama de flujo de alto nivel. 
><img width="669" height="1202" alt="Diagramas I2C-Página-8 drawio" src="https://github.com/user-attachments/assets/9f893eff-2c38-422a-b57b-60e2702e4329" />


**Figura 1. Diagrama de flujo general protocolo I2C.**

### 1.2 Diagrama de bloques general.

El siguiente diagrama representa la integración del controlador I²C Master dentro de la arquitectura del sistema, mostrando la conexión entre el procesador, la interfaz CSR, el núcleo de comunicación y los dispositivos esclavos externos.

<img width="736" height="477" alt="Captura desde 2026-10-05 05-35-00" src="https://github.com/user-attachments/assets/8f54781b-395f-4de5-840c-a57e91b409fa" />

Fuente de (a): Example of Single-Master Transmit/Receive Using I2C Bus Interface. https://www.renesas.com/en/document/dst/ipdatasheetd-6i2c?srsltid=AYCX9vLh13SW_b_1LoOmPjjA_okOy-O2Uos2ZTlyrLFNmu5KJe_EcAlm. abril 2010


1.3. bloque de caja negra.

El controlado I2C recibe comandos, datos y parámetros de configuración desde el bloque CSR, ejecuta las operaciones de lectura y escritura según el protocolo I²C y devuelve los datos recibidos y la información de estado al procesador.

<img width="828" height="456" alt="ASMdatapath-Página-9" src="https://github.com/user-attachments/assets/9facccb9-21de-4507-9176-2be5cb6e35d1" />




### 1.3.1. Entradas del controlador

#### Señales de sincronización y control

| Señal | Ancho | Descripción |
|---|---|---|
| `clk` | 1 bit | Sincroniza la lógica interna del controlador. |
| `reset` | 1 bit | Inicializa la máquina de estados y los registros internos. |
| `cmd_start` | 1 bit | Solicita iniciar una comunicación. |
| `cmd_write` | 1 bit | Solicita una operación de escritura. |
| `cmd_read` | 1 bit | Solicita una operación de lectura. |
| `cmd_stop` | 1 bit | Solicita finalizar la comunicación. |

#### Señales de datos y configuración

| Señal | Ancho | Descripción |
|---|---|---|
| `slave_addr` | 7 bits | Dirección del dispositivo esclavo. |
| `rw` | 1 bit | Define la operación: escritura (0) o lectura (1). |
| `tx_byte` | 8 bits | Byte que será transmitido al dispositivo esclavo. |
| `prescaler` | Según implementación | Configura la temporización del bus I²C. |

### 1.3.2. Salidas del controlador

#### Señales de control y estado

| Señal | Ancho | Descripción |
|---|---|---|
| `ready` | 1 bit | Indica que el controlador está disponible. |
| `done` | 1 bit | Indica que la operación ha finalizado. |
| `ack_err` | 1 bit | Indica la detección de una respuesta NACK. |
| `rx_valid` | 1 bit | Indica que hay un nuevo byte recibido disponible para el CSR. |

#### Señales de datos

| Señal | Ancho | Descripción |
|---|---|---|
| `rx_byte` | 8 bits | Contiene el byte recibido desde el esclavo. |

#### Señales de conexión al bus físico

| Señal | Ancho | Descripción |
|---|---|---|
| `sda_low` | 1 bit | Controla si el maestro fuerza SDA a nivel bajo o libera la línea. |
| `scl_low` | 1 bit | Controla si el maestro fuerza SCL a nivel bajo o libera la línea. |

1.4. Interfaz entre el procesador y los registros CSR

La comunicación entre el procesador y el periférico se realiza mediante un conjunto de señales que permiten seleccionar registros, transferir información y definir el tipo de operación solicitada.

<img width="1651" height="752" alt="ASMdatapath-CPU-CSR-I2C" src="https://github.com/user-attachments/assets/9998c20a-666f-4c4e-b112-b1113d44070f" />


### 1.4.1. Interfaz entre el procesador y los registros CSR

#### Señales de sincronización y selección

| Señal | Ancho | Descripción |
|---|---|---|
| `clk` | 1 bit | Señal de reloj que sincroniza el funcionamiento del periférico. |
| `reset` | 1 bit | Inicializa los registros y la lógica interna del periférico. |
| `cs_i2c` | 1 bit | Habilita la selección del periférico I²C desde el decodificador de direcciones. |

#### Señales de dirección y datos

| Señal | Ancho | Descripción |
|---|---|---|
| `mem_addr` | Según implementación | Indica la dirección del registro interno al que se desea acceder. |
| `mem_wdata` | Según implementación | Transporta los datos que el procesador desea escribir en los registros CSR. |
| `mem_rdata` | Según implementación | Transporta hacia el procesador los datos obtenidos al leer un registro CSR. |

#### Señales de control de acceso

| Señal | Ancho | Descripción |
|---|---|---|
| `mem_wr` | 1 bit | Habilita una operación de escritura en los registros CSR. |
| `mem_rd` | 1 bit | Habilita una operación de lectura de los registros CSR. |

## 1.5. Funcionamiento secuencial del controlador I²C Master

En esta sección se presentan los diagramas ASMD correspondientes a las operaciones de escritura y lectura del controlador I²C Master. Estos diagramas describen la secuencia de estados, las condiciones de transición y las operaciones que se ejecutan durante cada proceso.

### 1.5.1. Secuencia de escritura

El proceso de escritura comienza cuando el controlador recibe la solicitud de inicio. Posteriormente, carga la dirección del dispositivo esclavo junto con el bit de escritura, genera la condición START y transmite la dirección bit a bit.

Después de verificar la respuesta ACK del esclavo, carga el byte de datos y realiza su transmisión. El controlador puede continuar enviando bytes mientras recibe nuevas solicitudes de escritura, mantener el bus ocupado o finalizar la comunicación mediante la condición STOP.

*Diagrama ASMD de escritura*
<img width="1591" height="1596" alt="ASMdatapath-I2C_escritura_ASM_datapath drawio" src="https://github.com/user-attachments/assets/9b742c1a-215c-4e9e-b4b4-436e26bb60be" />



### 1.5.2. Secuencia de lectura

El proceso de lectura comienza con la transmisión de la dirección del dispositivo esclavo y el bit de lectura. Una vez recibida la confirmación ACK, el controlador libera la línea SDA para permitir que el esclavo transmita los datos.

Los bits recibidos se almacenan progresivamente en el registro de desplazamiento. Al completar un byte, se verifica si se desea continuar la lectura o finalizarla mediante una respuesta ACK o NACK del maestro. Finalmente, se ejecuta la condición STOP cuando corresponde.

*Diagrama ASMD de lectura*

<img width="1597" height="1956" alt="ASMdatapath-I2C_lectura_ASM_datapath drawio" src="https://github.com/user-attachments/assets/6277662d-68df-4af1-a0f6-1d3bab7a8676" />

### 1.5.3. Señales de control y datos utilizadas en los diagramas

Las siguientes señales permiten coordinar las operaciones del controlador y la transferencia de información entre los bloques del Datapath.

#### Señales de control de registros y temporización

| Señal | Ancho | Descripción |
|---|---|---|
| q_tick | 1 bit | Indica que se ha cumplido el intervalo de temporización y permite avanzar en las fases de comunicación. |
| load_addr | 1 bit | Habilita la carga de la dirección del esclavo y el bit R/W en el registro D. |
| load_tx | 1 bit | Habilita la carga del byte que será transmitido en el registro D. |
| clear_index | 1 bit | Reinicia el contador de bits. |
| increment_index | 1 bit | Ordena incrementar el contador durante la transmisión o recepción. |
| shift_in | 1 bit | Habilita el desplazamiento de los bits recibidos en el registro rx_sh. |
| sample_ack | 1 bit | Habilita la captura del nivel de SDA para verificar la respuesta del esclavo. |

#### Señales del contador y selección de datos

| Señal | Ancho | Descripción |
|---|---|---|
| bit_index (i) | 3 bits* | Indica la posición del bit que se está transmitiendo o recibiendo. |
| last_bit | 1 bit | Indica que se ha completado la secuencia de ocho bits. |
| D_out[7:0] | 8 bits | Representa la salida del registro D hacia el multiplexor. |
| tx_bit | 1 bit | Contiene el bit seleccionado del registro D para su transmisión. |

#### Señales de selección de SDA y SCL

| Señal | Ancho | Descripción |
|---|---|---|
| sda_select | Según implementación | Controla la selección del comportamiento de la línea SDA, permitiendo conducirla a nivel bajo o liberarla. |
| scl_select | Según implementación | Controla la selección del comportamiento de la línea SCL, permitiendo conducirla a nivel bajo o liberarla. |
| sda_low | 1 bit | Ordena al buffer SDA conducir la línea a nivel bajo cuando está activa. |
| scl_low | 1 bit | Ordena al buffer SCL conducir la línea a nivel bajo cuando está activa. |

#### Señales de recepción y confirmación

| Señal | Ancho | Descripción |
|---|---|---|
| sda_in | 1 bit | Representa el nivel lógico presente en la línea SDA. |
| rx_sh[7:0] | 8 bits | Registro de desplazamiento que almacena progresivamente los bits recibidos. |
| rx_byte[7:0] | 8 bits | Contiene el byte recibido una vez completada su captura. |
| ack_bit | 1 bit | Almacena el nivel de SDA muestreado para determinar si el esclavo respondió ACK o NACK. |
| ack_error | 1 bit | Indica que se detectó una respuesta NACK del dispositivo esclavo. |

1.6. Activación de señales de control

En esta sección se presentan los diagramas de activación de señales correspondientes a las operaciones de escritura y lectura del controlador I²C Master.

Estos diagramas complementan los modelos ASMD anteriores, mostrando la relación entre los estados de la máquina de control y las señales que se activan durante cada etapa del protocolo. De esta manera, es posible identificar cuándo se habilitan las operaciones de carga de registros, incremento del contador, desplazamiento de datos, selección de las líneas SDA y SCL, y verificación de las respuestas ACK/NACK.

#### 1.6.1. Activación de señales durante la escritura

El diagrama representa las señales de control activadas en cada estado de la secuencia de escritura, desde la solicitud de inicio hasta la finalización de la comunicación. Se identifican las operaciones realizadas por los bloques del Datapath durante la transmisión de la dirección y los bytes de datos.

*Diagrama de activación de señales – Escritura*


<img width="2280" height="13527" alt="ASMdatapath-Comandos Escritura (2)" src="https://github.com/user-attachments/assets/a4aa1c0c-6741-4f12-8f59-60aae4c865da" />



#### 1.6.2. Activación de señales durante la lectura

El diagrama muestra las señales de control activadas durante la secuencia de lectura, incluyendo la transmisión de la dirección, la recepción y almacenamiento de los bits, la verificación de las respuestas del esclavo y la generación de ACK/NACK por parte del maestro.

*Diagrama de activación de señales – Lectura*


<img width="2340" height="13947" alt="ASMdatapath-Comandos lectura (1)" src="https://github.com/user-attachments/assets/b2f4c0eb-222f-4f51-94ac-0c5331846eab" />


1.7

4. Arquitectura funcional interna del controlador I²C Master

En esta sección se presenta la organización interna del núcleo I²C Master mediante dos diagramas complementarios. El primero representa la interconexión entre el Controller y el Datapath, mientras que el segundo muestra la estructura interna del camino de datos y las conexiones entre sus bloques funcionales.

1.7.1. Interconexión entre Controller y Datapath

El núcleo I²C Master está compuesto por dos bloques principales:

- Controller: implementa la máquina de estados, interpreta las solicitudes de operación y genera las señales de control necesarias para ejecutar las secuencias de lectura, escritura y finalización de la comunicación.
- Datapath: contiene los registros, el contador, el temporizador y los circuitos de selección que permiten procesar los datos y controlar las líneas SDA y SCL.

La interacción entre ambos bloques se realiza mediante señales de control y estado. El Controller ordena las operaciones que debe ejecutar el Datapath y recibe información sobre el avance de estas operaciones para determinar las transiciones de la máquina de estados.

Diagrama de interconexión Controller–Datapath

<img width="3684" height="1878" alt="ASMdatapath-Diagrama de Bloques I2C (1)" src="https://github.com/user-attachments/assets/cdff1a1f-da62-41dc-8774-9c65b1bd560c" />

1.7.2. Arquitectura interna del Datapath

El Datapath está organizado en bloques funcionales que trabajan conjuntamente durante las operaciones de transmisión y recepción:

- Registro D: almacena la dirección del dispositivo esclavo junto con el bit R/W o el byte que será transmitido.
- Contador (i): determina la posición del bit que se procesa durante la comunicación.
- Temporizador: genera la señal de temporización utilizada para sincronizar las fases del protocolo.
- Registro rx_sh: almacena progresivamente los bits recibidos desde la línea SDA.
- Selector SDA/SCL: determina el comportamiento lógico de las líneas de comunicación según las señales de control recibidas.
- REGISTER_OUT: registra las señales de control destinadas a las salidas del controlador.
- Buffer SDA/SCL: implementa la interfaz de salida de drenador abierto para controlar eléctricamente las líneas del bus.

Diagrama interno del Datapath

<img width="2610" height="2193" alt="ASMdatapath-Bloques I2C (3)" src="https://github.com/user-attachments/assets/d4df752a-273f-4dd5-adb7-c84af4420ce6" />

1.7.3 3. Señales complementarias de la arquitectura funcional

Las señales de control y datos que aparecen en estos diagramas ya fueron descritas en los apartados anteriores. Por lo tanto, no se repiten sus definiciones en esta sección.

Se destaca únicamente la siguiente señal, que aparece en el diagrama de interconexión:

Señal| Ancho| Descripción
"launch_nack"| 1 bit| Indica al Datapath la generación de una respuesta NACK por parte del maestro durante una operación de lectura.

La nomenclatura de las señales debe mantenerse uniforme en los diagramas ASMD, los diagramas de activación y la arquitectura funcional. Las señales "sda_sel" y "scl_sel" deben utilizar los mismos nombres adoptados para "sda_select" y "scl_select" en el resto de la documentación, si se confirma que representan las mismas funciones.

5. Máquina de estados del controlador I²C Master

La máquina de estados (FSM) define el comportamiento secuencial del controlador I²C Master. Mediante sus estados y transiciones, coordina las operaciones de inicio, transmisión, recepción, confirmación y finalización de la comunicación.

El siguiente diagrama presenta la estructura general de la máquina de estados y las relaciones entre sus diferentes etapas.

Diagrama de estados del controlador I²C Master

<img width="779" height="359" alt="ESTADOS drawio" src="https://github.com/user-attachments/assets/7ed5fd94-7a0c-4b1f-af5c-43e014d760a7" />


2.2. ¿Cómo se guarda el *Score*? (Secuencia de Escritura en EEPROM)
Cuando la partida termina, el firmware en C invoca al driver `hwi2c.c` para ejecutar una transacción de escritura (*Byte Write* o *Page Write*) hacia la memoria EEPROM (`0x50`):

<img width="941" height="619" alt="Secuencia de escritura I2C EEPROM" src="https://github.com/user-attachments/assets/e30e214b-daa8-4b7f-8897-281087a25e0b" />

1. Disparo `START` y Direccionamiento: La CPU escribe en `I2C_CTRL` la dirección del esclavo (`SLAVE_ADDR = 0x50`), el bit de escritura (`RW = 0`) y activa `CMD_START = 1`.
2. Envío de Dirección de Memoria Interna: Una vez el núcleo entra en `BUS_HOLD` (`I2C_STATUS[1] = 1`), el firmware escribe en `I2C_DATA` la dirección de celda interna de la EEPROM donde se alojará el puntaje y activa `CMD_WRITE = 1` en `I2C_CTRL`, esperando `DONE = 1`.
3. Envío de Bytes del Puntaje (*Byte Write* vs. *Page Write*): El procesador envía secuencialmente los bytes que componen la variable del *Score* (ej. 2 o 4 bytes) depositándolos en `I2C_DATA`. Mientras que en modo *Byte Write* se escribe un byte por transacción (requiriendo enviar su dirección interna cada vez), en modo *Page Write* el maestro no envía `STOP` tras el primer dato: mientras la EEPROM responda `ACK`, puede escribir múltiples bytes consecutivos en una sola ráfaga (hasta el límite de página de 8 o 16 bytes según el modelo).
4. Condición `STOP` y Espera de Grabación: Al finalizar los bytes, el firmware ordena `CMD_STOP = 1` en `I2C_CTRL`. Tras emitirse el `STOP`, el software aguarda el tiempo de ciclo interno de escritura no volátil de la EEPROM ($t_{WR} \le 5\text{ ms}$).

2.3. ¿Cómo se recupera el *Score* para mostrarlo en pantalla?
Para desplegar la tabla de mejores puntajes en la interfaz gráfica, el procesador recupera los datos mediante una Transacción Combinada con `Repeated START`:

<img width="914" height="565" alt="Secuencia de lectura I2C EEPROM" src="https://github.com/user-attachments/assets/2a257fa0-b007-4cfc-ab24-818758ddbf05" />

1. Fase de Apuntamiento (*Dummy Write*): El maestro emite `START`, direcciona la EEPROM (`0x50`) en modo escritura (`RW = 0`) y envía el byte de dirección interna donde inicia el puntaje guardado, cargando así el puntero de direcciones del chip sin escribir datos.
2. Cambio de Modo (`Repeated START`): Sin liberar el bus (`BUS_HOLD = 1`), el maestro activa `CMD_START = 1` con `RW = 1` (Lectura) para generar un `Repeated START` y reenviar la dirección `0x50`. A partir de este punto, el maestro puede realizar una lectura aleatoria (leer 1 byte específico) o una lectura secuencial (leer bytes consecutivos aprovechando el autoincremento interno de la EEPROM).
3. Lectura de Datos y *Master NACK*: Por cada byte a leer, el firmware activa `CMD_READ = 1` en `I2C_CTRL`; para el último byte solicitado activa además `NACK_LAST = 1` para indicar a la EEPROM que finalice el envío. El dato recibido se lee desde `I2C_DATA[7:0]` y finalmente se emite `CMD_STOP = 1`.
4. Despliegue en Pantalla: La CPU reconstruye el valor del *Score* leído desde `I2C_DATA` y lo envía al controlador gráfico del SoC para renderizarlo en pantalla.

---

3. Partición Hardware–Software y Análisis de Alternativas

3.1. Partición Hardware–Software (*HW/SW Partitioning*)
| Subsistema | Responsabilidad Asignada | Justificación Técnica |
| :--- | :--- | :--- |
| **Hardware (RTL Verilog)**<br>`perip_i2c.v`, `peripheral_i2c.v`, `i2c_master_core.v` | Generación de reloj `SCL` y sub-fases $Q_0\text{–}Q_3$ (`q_tick`), serialización/deserialización *MSB-first* de 8 bits, muestreo y envío de `ACK`/`NACK`, máquina de estados FSM y control *Open-Drain*. | Requiere precisión determinista a nivel de microsegundos sin bloquear el ciclo de instrucciones de la CPU ni verse afectado por otras tareas del juego. |
| **Software (Firmware C)**<br>`hwi2c.c` y aplicación principal | Configuración de `I2C_PRESCALER`, segmentación del *Score* en bytes, direccionamiento de celdas de la EEPROM, sondeo (*polling*) de `I2C_STATUS`, espera de $t_{WR}$ y renderizado en pantalla. | Otorga flexibilidad para reutilizar el mismo bloque IP con otros esclavos $I^2C$ o cambiar el formato de almacenamiento sin resintetizar la FPGA. |

3.2. Análisis de Alternativas Arquitectónicas
* Periférico Hardware RTL (Elegida) vs. *Bit-Banging* por GPIO:** Descarga a la CPU de bucles bloqueantes de temporización por bit, garantizando márgenes temporales estrictos del estándar $I^2C$ mientras el procesador atiende los periféricos del videojuego.
* Diseño Síncrono con Sub-fases `q_tick` ($Q_0\text{–}Q_3$) (Elegida) vs. Relojes Derivados:** Todo el núcleo opera bajo un único dominio de reloj (`clk = 25 MHz`), evitando problemas de cruce de dominios (*CDC*) o *clock skew* en la FPGA y asegurando muestreo estable en el centro de `SCL`.
* Estado de Retención `ST_HOLD` Controlado por Firmware (Elegida) vs. Trama de Longitud Fija:** Permite encadenar escrituras multipágina (*Page Write*), ejecutar lecturas combinadas con `Repeated START` o abortar ante un `ACK_ERR` desde software, manteniendo el hardware compacto.
* Protocolo $I^2C$ de 2 Hilos (Elegida) vs. SPI:** Optimiza el uso de pines físicos en la FPGA a solo 2 líneas compartibles (`SDA`, `SCL`) e incorpora confirmación nativa por byte (`ACK`/`NACK`) para verificar la presencia y disponibilidad de la EEPROM.









