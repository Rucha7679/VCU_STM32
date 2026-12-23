################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/app.c \
../Core/Src/bms_sim.c \
../Core/Src/buttons.c \
../Core/Src/can.c \
../Core/Src/can_bus.c \
../Core/Src/can_db.c \
../Core/Src/gpio.c \
../Core/Src/i2c.c \
../Core/Src/inverter_sim.c \
../Core/Src/main.c \
../Core/Src/oled.c \
../Core/Src/sim_params.c \
../Core/Src/stm32f4xx_hal_msp.c \
../Core/Src/stm32f4xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f4xx.c \
../Core/Src/ui.c \
../Core/Src/vcu.c 

OBJS += \
./Core/Src/app.o \
./Core/Src/bms_sim.o \
./Core/Src/buttons.o \
./Core/Src/can.o \
./Core/Src/can_bus.o \
./Core/Src/can_db.o \
./Core/Src/gpio.o \
./Core/Src/i2c.o \
./Core/Src/inverter_sim.o \
./Core/Src/main.o \
./Core/Src/oled.o \
./Core/Src/sim_params.o \
./Core/Src/stm32f4xx_hal_msp.o \
./Core/Src/stm32f4xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f4xx.o \
./Core/Src/ui.o \
./Core/Src/vcu.o 

C_DEPS += \
./Core/Src/app.d \
./Core/Src/bms_sim.d \
./Core/Src/buttons.d \
./Core/Src/can.d \
./Core/Src/can_bus.d \
./Core/Src/can_db.d \
./Core/Src/gpio.d \
./Core/Src/i2c.d \
./Core/Src/inverter_sim.d \
./Core/Src/main.d \
./Core/Src/oled.d \
./Core/Src/sim_params.d \
./Core/Src/stm32f4xx_hal_msp.d \
./Core/Src/stm32f4xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f4xx.d \
./Core/Src/ui.d \
./Core/Src/vcu.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/app.cyclo ./Core/Src/app.d ./Core/Src/app.o ./Core/Src/app.su ./Core/Src/bms_sim.cyclo ./Core/Src/bms_sim.d ./Core/Src/bms_sim.o ./Core/Src/bms_sim.su ./Core/Src/buttons.cyclo ./Core/Src/buttons.d ./Core/Src/buttons.o ./Core/Src/buttons.su ./Core/Src/can.cyclo ./Core/Src/can.d ./Core/Src/can.o ./Core/Src/can.su ./Core/Src/can_bus.cyclo ./Core/Src/can_bus.d ./Core/Src/can_bus.o ./Core/Src/can_bus.su ./Core/Src/can_db.cyclo ./Core/Src/can_db.d ./Core/Src/can_db.o ./Core/Src/can_db.su ./Core/Src/gpio.cyclo ./Core/Src/gpio.d ./Core/Src/gpio.o ./Core/Src/gpio.su ./Core/Src/i2c.cyclo ./Core/Src/i2c.d ./Core/Src/i2c.o ./Core/Src/i2c.su ./Core/Src/inverter_sim.cyclo ./Core/Src/inverter_sim.d ./Core/Src/inverter_sim.o ./Core/Src/inverter_sim.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/oled.cyclo ./Core/Src/oled.d ./Core/Src/oled.o ./Core/Src/oled.su ./Core/Src/sim_params.cyclo ./Core/Src/sim_params.d ./Core/Src/sim_params.o ./Core/Src/sim_params.su ./Core/Src/stm32f4xx_hal_msp.cyclo ./Core/Src/stm32f4xx_hal_msp.d ./Core/Src/stm32f4xx_hal_msp.o ./Core/Src/stm32f4xx_hal_msp.su ./Core/Src/stm32f4xx_it.cyclo ./Core/Src/stm32f4xx_it.d ./Core/Src/stm32f4xx_it.o ./Core/Src/stm32f4xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32f4xx.cyclo ./Core/Src/system_stm32f4xx.d ./Core/Src/system_stm32f4xx.o ./Core/Src/system_stm32f4xx.su ./Core/Src/ui.cyclo ./Core/Src/ui.d ./Core/Src/ui.o ./Core/Src/ui.su ./Core/Src/vcu.cyclo ./Core/Src/vcu.d ./Core/Src/vcu.o ./Core/Src/vcu.su

.PHONY: clean-Core-2f-Src

