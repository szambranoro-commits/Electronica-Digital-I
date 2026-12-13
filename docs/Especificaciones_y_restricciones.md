# Especificación y Restricciones del Sistema: Periférico `I2C_Master`

---

## 1. Introducción y Propósito del Sistema
El presente repositorio implementa un bloque IP de hardware reutilizable correspondiente a un controlador maestro **$I^2C$ (*Inter-Integrated Circuit*)**, encapsulado en el adaptador `cores/i2c/perip_i2c.v` e integrado como periférico mapeado en memoria (MMIO) dentro del SoC basado en **FemtoRV32** (`rtl/SOC.v`, dirección base `0x00460000` – `0x0046FFFF`).

Su función dentro del sistema del videojuego es actuar como puente de comunicación síncrona para **almacenar y recuperar de forma no volátil las puntuaciones (*Scores*) en una memoria EEPROM externa**, liberando a la CPU de la gestión temporal bit a bit del protocolo.

---

## 2. Especificación Técnica y Restricciones

### 2.1. Definición de Interfaces, Entradas y Salidas (`perip_i2c`)
El periférico divide su interfaz en la **Interfaz del Bus del Procesador (FemtoRV32)** y la **Interfaz Física del Bus $I^2C$**:

| Señal | Dirección | Ancho | Dominio / Tipo | Descripción Funcional |
| :--- | :---: | :---: | :---: | :--- |
| **Interfaz del Bus del Procesador (SoC / FemtoRV32)** | | | | |
| `clk` | `input` | 1 bit | Reloj Sistema | Reloj principal del SoC ($25\text{ MHz}$) que sincroniza los registros CSR, la FSM y el divisor de frecuencia. |
| `reset` | `input` | 1 bit | Reset (Activo Alto) | Reinicio síncrono (conectado a `!resetn` en `SOC.v`); reinicia registros a valor por defecto y libera el bus $I^2C$. |
| `cs` | `input` | 1 bit | Control Bus | *Chip Select* (`cs[7]` del SoC): habilita el periférico al decodificar el rango `0x00460000`–`0x0046FFFF`. |
| `addr` | `input` | 16 bits | Dirección Bus | *Offset* de dirección en bytes dentro del espacio del periférico (`0x0000` a `0x000C`). |
| `d_in` | `input` | 32 bits | Datos Bus | Palabra de datos de 32 bits escrita por la CPU en los registros habilitados (`CTRL`, `DATA`, `PRESCALER`). |
| `rd` | `input` | 1 bit | Control Bus | Habilitación de lectura desde el registro seleccionado por `addr` hacia `d_out`. |
| `wr` | `input` | 1 bit | Control Bus | Habilitación de escritura desde la CPU hacia el registro seleccionado por `addr`. |
| `wmask` | `input` | 4 bits | Control Bus | Máscara de escritura por byte; el adaptador exige escritura de palabra completa (`4'hF`). |
| `d_out` | `output` | 32 bits | Datos Bus | Palabra de datos de 32 bits leída por la CPU (retiene el dato leído tras finalizar el pulso `rd`). |
| **Interfaz Física del Bus $I^2C$** | | | | |
| `scl` | `inout` | 1 bit | *Open-Drain* | Línea bidireccional de reloj serie (*Serial Clock*) generada por el maestro con soporte de *Clock Stretching*. |
| `sda` | `inout` | 1 bit | *Open-Drain* | Línea bidireccional de datos serie (*Serial Data*). Opera únicamente entre `1'b0` y alta impedancia (`1'bZ`). |

---

### 2.2. Mapa de Memoria (*Memory Map*)
Dentro del mapa general del SoC (`rtl/SOC.v`), el periférico ocupa el rango **`0x00460000` – `0x0046FFFF`** mediante 4 registros de 32 bits alineados a palabra (`4 bytes`):

| Dirección Absoluta | Offset | Registro | Acceso | Valor Reset | Descripción de Campos de Bits `[31:0]` |
| :---: | :---: | :--- | :---: | :---: | :--- |
| `0x00460000` | `0x00` | `I2C_CTRL` | R/W | `0x0000_0000` | **`[0] START`**: Inicia condición `START` / `Repeated START` y envía dirección.<br>**`[1] STOP`**: Genera condición `STOP` para liberar el bus.<br>**`[2] WRITE`**: Transmite el byte cargado en `I2C_DATA`.<br>**`[3] READ`**: Recibe un byte desde el esclavo.<br>**`[4] RW`**: Bit `R/W` de la trama de dirección (`0` = Escritura, `1` = Lectura) / control ACK-NACK.<br>**`[5] SW_RST`**: Reinicio por software de la FSM y banderas.<br>**`[14:8] SLAVE_ADDR`**: Dirección de 7 bits del esclavo (se captura cuando `START = 1`, ej. `0x50` para EEPROM).<br>*Nota: Cada escritura genera un pulso de comando (`cmd_strobe`); la lectura devuelve el último comando y dirección retenidos.* |
| `0x00460004` | `0x04` | `I2C_STATUS` | RO | `0x0000_0001` | **`[0] READY`**: `1` cuando el núcleo está libre (`ST_IDLE`) y listo para recibir comandos.<br>**`[1] BUS_HOLD`**: `1` cuando el maestro retiene el bus (`ST_HOLD`) tras un byte sin `STOP`.<br>**`[2] DONE`**: `1` al completar la operación solicitada (persiste hasta el siguiente comando o reset).<br>**`[3] ACK_ERR`**: `1` si el esclavo no respondió con `ACK` (`SDA = 1` en el 9.º pulso).<br>**`[31:4]`**: Reservados (`0`). |
| `0x00460008` | `0x08` | `I2C_DATA` | R/W | `0x0000_0000` | **`[7:0] DATA`**: Al **escribir**, carga el byte `tx_data` a transmitir (`MSB-first`). Al **leer**, devuelve el último byte recibido `rx_data`.<br>**`[31:8]`**: Reservados (`0`). |
| `0x0046000C` | `0x0C` | `I2C_PRESCALER` | R/W | `0x0000_003E` | **`[15:0] PRESCALE_VAL`**: Divisor de frecuencia para las 4 sub-fases ($Q_0$–$Q_3$) de `SCL` ($f_{SCL} = \frac{f_{CLK}}{4 \cdot (\text{PRESCALER} + 1)}$). Valor por defecto `62` (`0x3E`) $\rightarrow \approx 100\text{ kHz}$ @ $25\text{ MHz}$.<br>**`[31:16]`**: Reservados (`0`). |

---

### 2.3. Restricciones Técnicas y Capa Física
1. **Topología *Open-Drain* (Drenador Abierto):** Las salidas `scl` y `sda` nunca inyectan un `1` lógico activo (*push-pull*); conmutan exclusivamente entre `1'b0` (`oe_n = 0`) y alta impedancia `1'bZ` (`oe_n = 1`),
