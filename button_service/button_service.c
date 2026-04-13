/*
 * button_service.c
 *
 *  Created on: 13 kwi 2026
 *      Author: Ventor
 */

#include "sdk_project_config.h"
#include "button_service.h"

#define LPIT_CHANNEL_DEBOUNCE        (1UL)
#define LPIT_CHANNEL_IRQ_N_DEBOUNCE  (LPIT0_Ch1_IRQn)
#define PORTC_IRQ PORTC_IRQn

#define SW2 (12u)
#define SW3 (13u)

typedef struct {
    uint8_t state;
    uint8_t event;
} button_t;

#define BTN_IDLE        0
#define BTN_DEBOUNCE    1
#define BTN_PRESSED     2


volatile button_t sw2 = {
		.state = BTN_IDLE,
		.event = 0,
	};

volatile button_t sw3 = {
		.state = BTN_IDLE,
		.event = 0,
	};

void PORTC_IRQHandler(void)
{
    uint32_t flags = PINS_DRV_GetPortIntFlag(PORTC);

    if (flags & (1 << SW2))
    {
        PINS_DRV_ClearPinIntFlagCmd(PORTC, SW2);
        if (sw2.state == BTN_IDLE)
        {
        	sw2.state = BTN_DEBOUNCE;

            // start LPIT (one-shot 30 ms)
            LPIT_DRV_StartTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_DEBOUNCE));
        }
    }

    if (flags & (1 << SW3))
    {
        PINS_DRV_ClearPinIntFlagCmd(PORTC, SW3);
        if (sw3.state == BTN_IDLE)
        {
        	sw3.state = BTN_DEBOUNCE;

            // start LPIT (one-shot 30 ms)
            LPIT_DRV_StartTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_DEBOUNCE));
        }
    }
}
static void ltip_debounce(void)
{
    LPIT_DRV_ClearInterruptFlagTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_DEBOUNCE));

    LPIT_DRV_StopTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_DEBOUNCE));

    if ((PINS_DRV_ReadPins(PTC) & (1 << SW2)) && (sw2.state = BTN_DEBOUNCE))
    {
    	sw2.state = BTN_PRESSED;
    }
    else
    {
    	sw2.state = BTN_IDLE;
    }

    if ((PINS_DRV_ReadPins(PTC) & (1 << SW3)) && (sw3.state = BTN_DEBOUNCE))
    {
    	sw3.state = BTN_PRESSED;
    }
    else
    {
    	sw3.state = BTN_IDLE;
    }

}

bool buttonService_isSW2Pressed(void)
{
	if(sw2.state == BTN_PRESSED)
	{
		sw2.state = BTN_IDLE;
		return true;
	}
	else
	{
		return false;
	}
}

bool buttonService_isSW3Pressed(void)
{
	if(sw3.state == BTN_PRESSED)
	{
		sw3.state = BTN_IDLE;
		return true;
	}
	else
	{
		return false;
	}

}

void buttonService_init(void)
{
	status_t status = STATUS_UNSUPPORTED;
    status = LPIT_DRV_InitChannel(INST_LPIT_CONFIG_1, LPIT_CHANNEL_DEBOUNCE, &lpit1_ChnConfig1);
    DEV_ASSERT(status == STATUS_SUCCESS);

    INT_SYS_InstallHandler(LPIT_CHANNEL_IRQ_N_DEBOUNCE, &ltip_debounce, NULL);
    INT_SYS_InstallHandler(PORTC_IRQ, PORTC_IRQHandler, NULL);
    INT_SYS_EnableIRQ(PORTC_IRQ);

//    LPIT_DRV_StartTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_DEBOUNCE));
}
