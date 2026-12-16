# ============ settings ============
APP      ?= blink_cmsis
BUILD    := build
 
CC       := arm-none-eabi-gcc
CPU      := -mcpu=cortex-m4 -mthumb -mfloat-abi=soft
CMSIS    := -isystem third_party/cmsis_device_f4/Include \
            -isystem third_party/cmsis_core/CMSIS/Core/Include
CFLAGS   := -std=c11 $(CPU) -Os -g3 -Wall -Wextra -Wconversion -Werror \
            -ffunction-sections -fdata-sections -DSTM32F407xx -Iinclude $(CMSIS) -MMD -MP
LDFLAGS  := $(CPU) -T linker/stm32f407.ld -nostartfiles --specs=nano.specs --specs=nosys.specs \
            -Wl,--gc-sections -Wl,-Map=$(BUILD)/$(APP).map
 
DRIVER_SRC := startup/startup_stm32f407.c src/system.c src/gpio.c src/clock.c \
              src/systick.c src/uart.c src/ringbuf.c src/timer.c src/dma.c \
              src/button.c src/shell.c src/i2c.c src/spi.c src/sensors.c \
              src/adc.c src/adc_math.c src/movavg.c src/fault.c


OBJ      := $(DRIVER_SRC:%.c=$(BUILD)/%.o) $(BUILD)/app/$(APP).o
 
RENODE   ?= renode

HOST_CC  := gcc
HOST_CFLAGS := -std=c11 -Wall -Wextra -Wconversion -Werror -g -Itest/fake -Iinclude -Itest/unity
 
# ============ targets ============
.PHONY: all size run test clean
 
all: $(BUILD)/$(APP).elf size
 
$(BUILD)/$(APP).elf: $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $@
 
size: $(BUILD)/$(APP).elf
	arm-none-eabi-size $<
 
# Run the firmware in the Renode simulator (no board needed).
run: $(BUILD)/$(APP).elf
	$(RENODE) --disable-xwt --console --plain renode/$(APP).resc

# Unit tests on the PC: no board, no simulator, no ARM compiler.
test:
	mkdir -p $(BUILD)/host
	$(HOST_CC) $(HOST_CFLAGS) test/test_gpio.c test/unity/unity.c src/gpio.c -o $(BUILD)/host/test_gpio
	./$(BUILD)/host/test_gpio
	$(HOST_CC) $(HOST_CFLAGS) test/test_adc_math.c test/unity/unity.c src/adc_math.c src/movavg.c -o $(BUILD)/host/test_adc_math
	./$(BUILD)/host/test_adc_math
	$(HOST_CC) $(HOST_CFLAGS) test/test_shell.c test/unity/unity.c src/shell.c -o $(BUILD)/host/test_shell
	./$(BUILD)/host/test_shell
	$(HOST_CC) $(HOST_CFLAGS) test/test_sensors.c test/unity/unity.c src/sensors.c -o $(BUILD)/host/test_sensors
	./$(BUILD)/host/test_sensors
# one rule that builds ANY .o file from the .c file with the same name
$(BUILD)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
 
$(BUILD)/app/%.o: app/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
 
clean:
	rm -rf $(BUILD)
 
-include $(OBJ:.o=.d)
