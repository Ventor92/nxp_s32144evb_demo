################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../can_service/can_service.c 

OBJS += \
./can_service/can_service.o 

C_DEPS += \
./can_service/can_service.d 


# Each subdirectory must supply rules for building sources it contributes
can_service/%.o: ../can_service/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@can_service/can_service.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


