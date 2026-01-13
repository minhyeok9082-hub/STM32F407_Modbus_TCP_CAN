/*
 * modbus_tcp.h
 *
 *  Created on: 2026-01-07
 */
#ifndef INC_MODBUS_TCP_H_
#define INC_MODBUS_TCP_H_

#include "stdint.h"

void modbus_tcp_init(void);
void modbus_tcp_poll(void);
void modbus_set_reg0(uint16_t value);
void modbus_update_from_can(uint16_t std_id, const uint8_t *data, uint8_t dlc);

#endif /* INC_MODBUS_TCP_H_ */
