################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../measure_signal_service/measure_signal_service.c 

OBJS += \
./measure_signal_service/measure_signal_service.o 

C_DEPS += \
./measure_signal_service/measure_signal_service.d 


# Each subdirectory must supply rules for building sources it contributes
measure_signal_service/%.o: ../measure_signal_service/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@measure_signal_service/measure_signal_service.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


