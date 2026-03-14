# Hydroponics Controller - STM32F103C8T6 Makefile

# Project
TARGET = hydro-ctrl
BUILD_DIR = build

# Sources
C_SOURCES = \
	src/main.c \
	src/system.c \
	src/gpio.c \
	src/uart.c \
	src/adc.c \
	src/delay.c \
	src/dht22.c \
	src/ds18b20.c \
	src/tds.c \
	src/relay.c \
	src/startup_stm32f103.c

# ASM sources
ASM_SOURCES =

# Toolchain
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
AS = $(PREFIX)gcc -x assembler-with-cpp
CP = $(PREFIX)objcopy
SZ = $(PREFIX)size
HEX = $(CP) -O ihex
BIN = $(CP) -O binary -S

# MCU flags
CPU = -mcpu=cortex-m3
MCU = $(CPU) -mthumb

# Compiler flags
OPT = -Og
C_DEFS = -DSTM32F103xB
C_INCLUDES = -Iinc

CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT)
CFLAGS += -Wall -Wextra -Wpedantic
CFLAGS += -fdata-sections -ffunction-sections
CFLAGS += -g -gdwarf-2

# Linker flags
LDSCRIPT = stm32f103c8.ld
LDFLAGS = $(MCU) -specs=nano.specs -specs=nosys.specs
LDFLAGS += -T$(LDSCRIPT)
LDFLAGS += -Wl,-Map=$(BUILD_DIR)/$(TARGET).map,--cref
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -lm

# Default target
all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

# Object files
OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
vpath %.c $(sort $(dir $(C_SOURCES)))

$(BUILD_DIR)/%.o: %.c Makefile | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) Makefile $(LDSCRIPT)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SZ) $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(HEX) $< $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(BIN) $< $@

$(BUILD_DIR):
	mkdir -p $@

# Flash via ST-Link
flash: $(BUILD_DIR)/$(TARGET).bin
	st-flash write $< 0x8000000

# Clean
clean:
	rm -rf $(BUILD_DIR)

# Dependencies
-include $(wildcard $(BUILD_DIR)/*.d)

.PHONY: all clean flash
