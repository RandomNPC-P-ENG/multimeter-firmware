# Multimeter firmware build / 万用表固件构建
# ARM GCC toolchain required / 需要ARM GCC工具链

CC = arm-none-eabi-gcc
CFLAGS = -mcpu=cortex-m3 -mthumb -Os -Wall -Iinclude
LDFLAGS = -T linker.ld -nostartfiles

TARGET = multimeter
SRCS = src/main.c src/adc.c src/display.c src/ranging.c src/calibration.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET).bin

$(TARGET).elf: $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

$(TARGET).bin: $(TARGET).elf
	arm-none-eabi-objcopy -O binary $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

flash: $(TARGET).bin
	st-flash write $(TARGET).bin 0x08000000

clean:
	rm -f $(OBJS) $(TARGET).elf $(TARGET).bin
