################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../button_service/button_service.c 

OBJS += \
./button_service/button_service.o 

C_DEPS += \
./button_service/button_service.d 


# Each subdirectory must supply rules for building sources it contributes
button_service/%.o: ../button_service/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@button_service/button_service.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


