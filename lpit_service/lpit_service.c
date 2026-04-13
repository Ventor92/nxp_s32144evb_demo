/*
 * lpit_service.c
 *
 *  Created on: 12 kwi 2026
 *      Author: Ventor
 */

#include "sdk_project_config.h"
#include "lpit_service.h"
#include <stdbool.h>

#define SUCCESS (0x00)

static bool isInit = false;

bool lpitService_checkInit()
{
	return isInit;
}

uint32_t lpitService_init()
{
    LPIT_DRV_Init(INST_LPIT_CONFIG_1, &lpit1_InitConfig);
    isInit = true;
    return SUCCESS;
}



