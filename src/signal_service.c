#include "sdk_project_config.h"
#include "lpit_service.h"

/* LPIT channel used */
#define LPIT_CHANNEL_SIGNAL        (0UL)
#define LPIT_CHANNEL_SIGNAL_IRQn   (LPIT0_Ch0_IRQn)

#define GPIO_PORT_LED   	(PTD)
#define GPIO_LED_BLUE   	(0U)
#define GPIO_PORT_SIGNAL	(PTB)
#define GPIO_SIGNAL			(2u)

const uint16_t period_lut[19] = {
    250,   // 0 -> 2000 Hz
    263,   // 1 -> 1900 Hz
    278,   // 2 -> 1800 Hz
    294,   // 3 -> 1700 Hz
    313,   // 4 -> 1600 Hz
    333,   // 5 -> 1500 Hz
    357,   // 6 -> 1400 Hz
    385,   // 7 -> 1300 Hz
    417,   // 8 -> 1200 Hz
    455,   // 9 -> 1100 Hz
    500,   // 10 -> 1000 Hz
    556,   // 11 -> 900 Hz
    625,   // 12 -> 800 Hz
    714,   // 13 -> 700 Hz
    833,   // 14 -> 600 Hz
    1000,  // 15 -> 500 Hz
    1250,  // 16 -> 400 Hz
    1667,  // 17 -> 300 Hz
    2500   // 18 -> 200 Hz
};

static uint32_t period_id = 0;

static void setPeriodId(const uint32_t id)
{
	uint32_t period = period_lut[id];
	if(id < 19)
	{
		period = period_lut[id];
		period_id = id;
	}
	else
	{
		period = period_lut[0];
		period_id = 0;
	}

	LPIT_DRV_SetTimerPeriodByUs(INST_LPIT_CONFIG_1, 0, period);
}

static uint32_t getPeriodId(void)
{
	return period_id;
}


static void lpitSignalIsr(void)
{
	if (LPIT_DRV_GetInterruptFlagTimerChannels(INST_LPIT_CONFIG_1,(1 << LPIT_CHANNEL_SIGNAL)))
	{
		LPIT_DRV_ClearInterruptFlagTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_SIGNAL));

		PINS_DRV_TogglePins(GPIO_PORT_SIGNAL, (1 << GPIO_SIGNAL));
		PINS_DRV_TogglePins(GPIO_PORT_LED, (1 << GPIO_LED_BLUE));
	}
}

void signalService_init(void)
{
	const bool isInit = lpitService_checkInit();
	if(isInit == false)
	{
		lpitService_init();
	}

	status_t status = STATUS_ERROR;
	status = LPIT_DRV_InitChannel(INST_LPIT_CONFIG_1, LPIT_CHANNEL_SIGNAL, &lpit1_ChnConfig0);
	DEV_ASSERT(status == STATUS_SUCCESS);

	INT_SYS_InstallHandler(LPIT_CHANNEL_SIGNAL_IRQn, &lpitSignalIsr, NULL);

}

void signalService_startGenerate(void)
{
	LPIT_DRV_StartTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_SIGNAL));
}

void signalService_upFreq(void)
{
	const uint32_t id = getPeriodId() + 1;
	setPeriodId(id);
}

void signalService_downFreq(void)
{
	const uint32_t id = getPeriodId() - 1;
	setPeriodId(id);
}
