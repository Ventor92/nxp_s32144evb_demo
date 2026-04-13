#include "sdk_project_config.h"

/******************************************************************************
 * Definitions
 ******************************************************************************/

/* This example is setup to work by default with EVB. To use it with other boards
   please comment the following line
*/

#define EVB

#ifdef EVB
    #define LED_PORT        PORTD
    #define GPIO_PORT       PTD
    #define PCC_INDEX       PCC_PORTD_INDEX
    #define LED0            15U
    #define LED1            16U
    #define BTN_GPIO        PTC
    #define BTN1_PIN        13U
    #define BTN2_PIN        12U
    #define BTN_PORT        PORTC
    #define BTN_PORT_IRQn   PORTC_IRQn
#else
    #define LED_PORT        PORTC
    #define GPIO_PORT       PTC
    #define PCC_INDEX       PCC_PORTC_INDEX
    #define LED0            0U
    #define LED1            1U
    #define BTN_GPIO        PTC
    #define BTN1_PIN        13U
    #define BTN2_PIN        12U
    #define BTN_PORT        PORTC
    #define BTN_PORT_IRQn   PORTC_IRQn
#endif

/* Use this define to specify if the application runs as master or slave */
#define MASTER
/* #define SLAVE */

/* Definition of the TX and RX message buffers depending on the bus role */
#if defined(MASTER)
    #define TX_MAILBOX  (1UL)
    #define TX_MSG_ID   (1UL)
    #define RX_MAILBOX  (0UL)
    #define RX_MSG_ID   (2UL)
#elif defined(SLAVE)
    #define TX_MAILBOX  (0UL)
    #define TX_MSG_ID   (2UL)
    #define RX_MAILBOX  (1UL)
    #define RX_MSG_ID   (1UL)
#endif

/*
 * @brief : Initialize clocks, pins and power modes
 */
void BoardInit(void)
{

    /* Initialize and configure clocks
     *  -   Setup system clocks, dividers
     *  -   Configure FlexCAN clock, GPIO
     *  -   see clock manager component for more details
     */
    CLOCK_DRV_Init(&clockMan1_InitConfig0);


    /* Initialize pins
     *  -   Init FlexCAN and GPIO pins
     *  -   See PinSettings component for more info
     */
    PINS_DRV_Init(NUM_OF_CONFIGURED_PINS0, g_pin_mux_InitConfigArr0);
}

#define LPIT_CHANNEL_CAN_NOTIF 			(2U)
#define LPIT_CHANNEL_IRQ_N_CAN_NOTIF	(LPIT0_Ch2_IRQn)

static bool flag_sendMessage = true;

static void setSendMessage(const bool newState)
{
	flag_sendMessage = newState;
}

static void sendMessage_lpitHandler(void)
{
	LPIT_DRV_ClearInterruptFlagTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_CAN_NOTIF));
	setSendMessage(true);
	LPIT_DRV_StartTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_CAN_NOTIF));
}


void canService_sendMessage(const uint32_t value)
{
    if (flag_sendMessage == true)
    {
    	setSendMessage(false);

        const can_message_t message = {
            .cs = 0U,
            .id = TX_MSG_ID,
			.data[0] = (value >> 24) & 0xFF,
			.data[1] = (value >> 16) & 0xFF,
			.data[2] = (value >> 8)  & 0xFF,
			.data[3] = (value >> 0)  & 0xFF,
            .length = 4U
        };

        if(CAN_GetTransferStatus(&can_instance0, TX_MAILBOX) != STATUS_BUSY)
        {
        	/* Send the information via CAN */
        	CAN_Send(&can_instance0, TX_MAILBOX, &message);
        }
    }
}

void canService_init(void)
{
	BoardInit();

	const bool isInit = lpitService_checkInit();
	if(isInit == false)
	{
		lpitService_init();
	}

	status_t status = STATUS_UNSUPPORTED;
    status = LPIT_DRV_InitChannel(INST_LPIT_CONFIG_1, LPIT_CHANNEL_CAN_NOTIF, &lpit1_ChnConfig2);
    DEV_ASSERT(status == STATUS_SUCCESS);

    INT_SYS_InstallHandler(LPIT_CHANNEL_IRQ_N_CAN_NOTIF, &sendMessage_lpitHandler, NULL);
    LPIT_DRV_StartTimerChannels(INST_LPIT_CONFIG_1, (1 << LPIT_CHANNEL_CAN_NOTIF));

    CAN_Init(&can_instance0, &can_config0);

    can_buff_config_t buffCfg =  {
        .enableFD = false,
        .enableBRS = false,
        .fdPadding = 0U,
        .idType = CAN_MSG_ID_STD,
        .isRemote = false
    };

    CAN_ConfigRxBuff(&can_instance0, RX_MAILBOX, &buffCfg, RX_MSG_ID);
    CAN_SetRxFilter(&can_instance0, FLEXCAN_MSG_ID_STD, RX_MAILBOX, 0x00);

    CAN_ConfigTxBuff(&can_instance0, TX_MAILBOX, &buffCfg);
}
