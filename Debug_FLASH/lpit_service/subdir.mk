################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../lpit_service/lpit_service.c 

OBJS += \
./lpit_service/lpit_service.o 

C_DEPS += \
./lpit_service/lpit_service.d 


# Each subdirectory must supply rules for building sources it contributes
lpit_service/%.o: ../lpit_service/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@lpit_service/lpit_service.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


