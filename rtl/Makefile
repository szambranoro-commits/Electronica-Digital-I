RISCV_PREFIX ?= riscv64-unknown-elf-
PYTHON ?= python3
IVERILOG ?= iverilog
VVP ?= vvp
VCD ?= 0

CORE = soc/cores/i2c
DEMO = demo_colorlight/I9_CRIUS_definitivo
RTL = $(CORE)/i2c_master_core.v $(CORE)/peripheral_i2c.v $(CORE)/perip_i2c.v
SIM_RTL = $(DEMO)/rtl/bram.v $(DEMO)/tests/cpu_compat.v sim/ft24c256a_model.v sim/integracion_tb.v
C_FILES = sim/firmware_tb.c firmware/hwi2c.c firmware/i2c_eeprom.c
HEADERS = $(wildcard firmware/*.h)
START = $(DEMO)/firmware/ps2_start.S
LINKER = $(DEMO)/firmware/i2c_linker.ld
ELF2HEX = $(DEMO)/firmware/elf2hex.py
CFLAGS = -march=rv32i -mabi=ilp32 -Os -ffreestanding -fno-builtin -fno-pic -fno-pie \
         -msmall-data-limit=0 -mno-relax -ffunction-sections -fdata-sections \
         -Wall -Wextra -Werror -Ifirmware
LDFLAGS = -nostdlib -nostartfiles -static -Wl,--no-relax,--gc-sections -T $(LINKER)

.PHONY: test test-litex synth-demo verify-origin
test: verify-origin build/femto/sim.out build/femto/firmware.hex
	cd build/femto && $(VVP) sim.out $(if $(filter 1,$(VCD)),+vcd)

test-litex: verify-origin build/litex/sim.out build/litex/firmware.hex
	cd build/litex && $(VVP) sim.out $(if $(filter 1,$(VCD)),+vcd)

synth-demo:
	cd $(DEMO) && bash build.sh

verify-origin:
	cd $(DEMO) && sha256sum -c ORIGINAL.sha256
	@for path in $(RTL); do cmp "$$path" "$(DEMO)/rtl/$$(basename "$$path")" || exit; done

build/femto build/litex:
	mkdir -p $@

build/femto/sim.out: $(RTL) $(SIM_RTL) | build/femto
	$(IVERILOG) -g2012 -Wall -s integracion_tb -o $@ $^

build/litex/sim.out: $(RTL) $(CORE)/i2c_wishbone.v $(SIM_RTL) build/litex/i2c_litex_top.v
	$(IVERILOG) -g2012 -Wall -DTEST_LITEX -s integracion_tb -o $@ $^

build/litex/i2c_litex_top.v build/litex/generated/mem.h &: sim/litex_gen.py $(CORE)/i2c_litex.py | build/litex
	PYTHONDONTWRITEBYTECODE=1 $(PYTHON) sim/litex_gen.py build/litex

build/femto/firmware.elf: $(C_FILES) $(HEADERS) $(START) $(LINKER) | build/femto
	$(RISCV_PREFIX)gcc $(CFLAGS) $(LDFLAGS) $(C_FILES) $(START) -lgcc -o $@

build/litex/firmware.elf: $(C_FILES) $(HEADERS) $(START) $(LINKER) build/litex/generated/mem.h
	$(RISCV_PREFIX)gcc $(CFLAGS) -Ibuild/litex -DI2C_EEPROM_LITEX -DTEST_CLK_HZ=27000000u $(LDFLAGS) $(C_FILES) $(START) -lgcc -o $@

build/%/firmware.hex: build/%/firmware.elf $(ELF2HEX)
	$(PYTHON) $(ELF2HEX) $< $@
