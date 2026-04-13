/*
 * can_service.h
 *
 *  Created on: 13 kwi 2026
 *      Author: Ventor
 */

#ifndef CAN_SERVICE_H_
#define CAN_SERVICE_H_

void canService_init(void);
void canService_sendMessage(const uint32_t value);
#endif /* CAN_SERVICE_H_ */
