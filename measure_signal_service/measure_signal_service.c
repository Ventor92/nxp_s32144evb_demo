/*
 * measure_signal_service.c
 *
 *  Created on: 12 kwi 2026
 *      Author: Ventor
 */


#include "sdk_project_config.h"
#include "measure_signal_service.h"

static uint32_t ftm0_freq = 8000000;
static ftm_state_t ftm1StateStruct;

static void setFtm0Freq(const uint32_t newFreq)
{
	ftm0_freq = newFreq;
}

static uint32_t getFtm0Freq(void)
{
	return ftm0_freq;
}

void measureSignalService_init(void)
{
//	ftm_state_t ftm1StateStruct;
	FTM_DRV_Init(INST_FLEXTIMER_IC_1, &flexTimer_ic_1_InitConfig, &ftm1StateStruct);
	FTM_DRV_InitInputCapture(INST_FLEXTIMER_IC_1, &flexTimer_ic_1_InputCaptureConfig);

	uint32_t freq = 0;
	status_t status = CLOCK_SYS_GetFreq(FTM0_CLK, &freq);
	DEV_ASSERT(status == STATUS_SUCCESS);
	setFtm0Freq(freq);
}

void measureSignalService_start(void)
{

}

uint32_t measureSignalService_getFrequency(void)
{
    uint16_t inputCaptureMeas = FTM_DRV_GetInputCaptureMeasurement(INST_FLEXTIMER_IC_1, 0U);
    /* Calculate the signal frequency using recorded data*/
    const uint32_t frq = getFtm0Freq();
    const uint32_t signalFrq = frq / inputCaptureMeas;

    return signalFrq;

}
