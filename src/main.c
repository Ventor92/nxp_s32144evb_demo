
/* Including necessary configuration files. */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "sdk_project_config.h"
#include "interrupt_manager.h"
#include "signal_service.h"
#include "measure_signal_service.h"
#include "lpit_service.h"
#include "button_service.h"
#include "can_service.h"
volatile int exit_code = 0;

void delayCycles(volatile uint32_t cycles)
{
    while (cycles--);
}

void uartInit(void)
{
	LPUART_DRV_Init(INST_LPUART_1, &lpUartState1, &lpuart_1_InitConfig0);
}

void uartPrint(const char * sourceStr)
{
    uint32_t bytesRemaining;
    LPUART_DRV_SendData(INST_LPUART_1, (uint8_t *)sourceStr, strlen(sourceStr));
    while (LPUART_DRV_GetTransmitStatus(INST_LPUART_1, &bytesRemaining) != STATUS_SUCCESS);
}


void generalInit(void)
{
	status_t status = STATUS_UNSUPPORTED;
	status = CLOCK_DRV_Init(&clockMan1_InitConfig0);
    DEV_ASSERT(status == STATUS_SUCCESS);

	status = PINS_DRV_Init(NUM_OF_CONFIGURED_PINS0, g_pin_mux_InitConfigArr0);
    DEV_ASSERT(status == STATUS_SUCCESS);
}

int main(void)
{
	status_t status = STATUS_UNSUPPORTED;
	generalInit();

	uartInit();

	signalService_init();
	signalService_startGenerate();

	buttonService_init();

    measureSignalService_init();
	canService_init();

    uint32_t frequency = 0;
    frequency = FTM_DRV_GetFrequency(INST_FLEXTIMER_IC_1);
    uint32_t lpit0_freq = 0;
    uint32_t ftm0_freq = 0;
    uint32_t can_clk = 0;
    status = CLOCK_SYS_GetFreq(LPIT0_CLK, &lpit0_freq);
    status = CLOCK_SYS_GetFreq(FTM0_CLK, &ftm0_freq);
    status = CLOCK_SYS_GetFreq(FlexCAN0_CLK, &can_clk);

    uartPrint("This RAFI demo show to use: LPIT, FTM's signal measurement, BTN and GPIO.\r\n");

    char txBuff[512];

    sprintf(txBuff, "can_clk:%6u, frequency:%6u[Hz], lpit0_freq:%6u[Hz], ftm0_freq:%6u[Hz]\r\n",
    		can_clk, frequency, lpit0_freq, ftm0_freq);
    uartPrint(txBuff);

    uartPrint("Press any key to initiate a new conversion...\r\n");
    LPUART_DRV_ReceiveDataBlocking(INST_LPUART_1, (uint8_t *)&txBuff, 1U, 1 << 31U);

    /* Infinite loop */
    for ( ;; )
    {
        delayCycles(0xFFFFFU);
        const bool isSW2Pressed = buttonService_isSW2Pressed();
        const bool isSW3Pressed = buttonService_isSW3Pressed();
        if(isSW2Pressed == true)
        {
            uartPrint("SW2 Pressed...\r\n");
            signalService_downFreq();
        }
        else if(isSW3Pressed == true)
        {
            uartPrint("SW3 Pressed...\r\n");
            signalService_upFreq();
        }

        const uint32_t signalFrq = measureSignalService_getFrequency();

        sprintf(txBuff, "Signal frequency:%6u[Hz]\r\n",
        		signalFrq);

        uartPrint(txBuff);

        canService_sendMessage(signalFrq);
    }
    return exit_code;
}

/* END main */
/*!
** @}
*/
