###############################################################################
# MCAL EBTresos S32K144 - Dual Board CAN Communication Project
# Makefile for building Board 1 and Board 2
###############################################################################

# Project name
PROJECT = MCAL_S32K144_CAN

# Board selection (BOARD1 or BOARD2)
BOARD ?= BOARD1

# Toolchain
CC = arm-none-eabi-gcc
LD = arm-none-eabi-gcc
AR = arm-none-eabi-ar
AS = arm-none-eabi-as
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump
SIZE = arm-none-eabi-size

# Directories
BUILD_DIR = Build
OBJ_DIR = $(BUILD_DIR)/obj
CFG_DIR = $(BUILD_DIR)/cfg
AUTOSAR_DIR = Autosar
COMMON_DIR = Common
LINKER_DIR = Linker

ifeq ($(BOARD),BOARD1)
    APP_DIR = Board1_ErrorLog
    LINKER_SCRIPT = $(LINKER_DIR)/S32K144_board1.ld
else
    APP_DIR = Board2_ADC_LED
    LINKER_SCRIPT = $(LINKER_DIR)/S32K144_board2.ld
endif

# Include directories
INCLUDES = \
    -I$(APP_DIR)/include \
    -I$(COMMON_DIR)/include \
    -I$(AUTOSAR_DIR)/Mcal/Adc/include \
    -I$(AUTOSAR_DIR)/Mcal/Can/include \
    -I$(AUTOSAR_DIR)/Mcal/Dio/include \
    -I$(AUTOSAR_DIR)/Mcal/Port/include \
    -I$(AUTOSAR_DIR)/Mcal/Mcu/include \
    -I$(AUTOSAR_DIR)/Mcal/Gpt/include \
    -I$(AUTOSAR_DIR)/Mcal/Base/include \
    -I$(AUTOSAR_DIR)/Mcal/Platform/include \
    -I$(AUTOSAR_DIR)/CanIf/include \
    -I$(AUTOSAR_DIR)/Det/include \
    -I$(AUTOSAR_DIR)/EcuM/include \
    -I$(AUTOSAR_DIR)/Os/include \
    -I$(CFG_DIR)/include

# Compiler flags
CPU = -mcpu=cortex-m4
FPU = -mfpu=fpv4-sp-d16
FLOAT_ABI = -mfloat-abi=hard

CFLAGS = $(CPU) $(FPU) $(FLOAT_ABI) -mthumb
CFLAGS += -O2 -g3 -Wall -Wextra
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -DBOARD_$(BOARD)
CFLAGS += $(INCLUDES)

# Linker flags
LDFLAGS = $(CPU) $(FPU) $(FLOAT_ABI) -mthumb
LDFLAGS += -T$(LINKER_SCRIPT)
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,-Map=$(BUILD_DIR)/$(PROJECT)_$(BOARD).map
LDFLAGS += --specs=nano.specs

# Source files
COMMON_SRCS = $(wildcard $(COMMON_DIR)/src/*.c)
APP_SRCS = $(wildcard $(APP_DIR)/src/*.c)

# MCAL source files
MCAL_SRCS = \
    $(wildcard $(AUTOSAR_DIR)/Mcal/Base/src/*.c) \
    $(wildcard $(AUTOSAR_DIR)/Mcal/Can/src/*.c) \
    $(wildcard $(AUTOSAR_DIR)/Mcal/Dio/src/*.c) \
    $(wildcard $(AUTOSAR_DIR)/Mcal/Port/src/*.c) \
    $(wildcard $(AUTOSAR_DIR)/Mcal/Mcu/src/*.c) \
    $(wildcard $(AUTOSAR_DIR)/Mcal/Gpt/src/*.c) \
    $(wildcard $(AUTOSAR_DIR)/Mcal/Platform/src/*.c)

ifeq ($(BOARD),BOARD2)
    MCAL_SRCS += $(wildcard $(AUTOSAR_DIR)/Mcal/Adc/src/*.c)
endif

# BSW source files
BSW_SRCS = \
    $(wildcard $(AUTOSAR_DIR)/CanIf/src/*.c) \
    $(wildcard $(AUTOSAR_DIR)/Det/src/*.c) \
    $(wildcard $(AUTOSAR_DIR)/EcuM/src/*.c) \
    $(wildcard $(AUTOSAR_DIR)/Os/src/*.c)

# Configuration files
CFG_SRCS = $(wildcard $(CFG_DIR)/src/*.c)

# All source files
SRCS = $(COMMON_SRCS) $(APP_SRCS) $(MCAL_SRCS) $(BSW_SRCS) $(CFG_SRCS)

# Object files
OBJS = $(patsubst %.c,$(OBJ_DIR)/%.o,$(notdir $(SRCS)))

# Output files
ELF = $(BUILD_DIR)/$(PROJECT)_$(BOARD).elf
HEX = $(BUILD_DIR)/$(PROJECT)_$(BOARD).hex
BIN = $(BUILD_DIR)/$(PROJECT)_$(BOARD).bin

# Default target
all: $(HEX) $(BIN)
	@echo "Build complete for $(BOARD)"
	@$(SIZE) $(ELF)

# Create hex file
$(HEX): $(ELF)
	@echo "Creating hex file..."
	@$(OBJCOPY) -O ihex $< $@

# Create binary file
$(BIN): $(ELF)
	@echo "Creating binary file..."
	@$(OBJCOPY) -O binary $< $@

# Link
$(ELF): $(OBJS)
	@echo "Linking..."
	@$(LD) $(LDFLAGS) $^ -o $@

# Compile
$(OBJ_DIR)/%.o: $(COMMON_DIR)/src/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(APP_DIR)/src/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(AUTOSAR_DIR)/Mcal/*/src/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(AUTOSAR_DIR)/*/src/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(CFG_DIR)/src/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

# Clean
clean:
	@echo "Cleaning build files..."
	@rm -rf $(BUILD_DIR)/*.elf $(BUILD_DIR)/*.hex $(BUILD_DIR)/*.bin $(BUILD_DIR)/*.map
	@rm -rf $(OBJ_DIR)/*

# Clean all
distclean: clean
	@echo "Deep cleaning..."
	@rm -rf $(BUILD_DIR)

# Flash to board (requires appropriate flash tool)
flash: $(HEX)
	@echo "Flashing $(BOARD)..."
	@echo "Please use S32DS or J-Link to flash $(HEX)"

# Help
help:
	@echo "MCAL EBTresos S32K144 Build System"
	@echo "Usage:"
	@echo "  make BOARD=BOARD1 all    - Build Board 1 (Error Log)"
	@echo "  make BOARD=BOARD2 all    - Build Board 2 (ADC & LED)"
	@echo "  make clean               - Clean build files"
	@echo "  make distclean           - Deep clean"
	@echo "  make flash               - Flash to board"

.PHONY: all clean distclean flash help
