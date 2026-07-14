/*
 * uart_bsp.h
 *
 *  Created on: Jul 2, 2026
 *      Author: vuhlm
 */

#ifndef SRC_UART_BSP_H_
#define SRC_UART_BSP_H_
#include "usart.h"
#include <stdint.h>


#define UART_BSP_RX_BUFFER_SIZE 128
#define DATA_LENGTH 20
#define printf_debug(...) uart_bsp_send_message((uint8_t * restrict)&__VA_ARGS__, sizeof(__VA_ARGS__))
// extern uint8_t rx_buffer[UART_BSP_RX_BUFFER_SIZE];

#pragma pack(push, 1)
typedef struct
{
    uint8_t header;
    uint8_t data[DATA_LENGTH];
    uint8_t check_sum;
} uart_bsp_tx_buffer_t;


typedef struct
{
    uint8_t header;
    uint8_t data[DATA_LENGTH];
    uint8_t check_sum;
} uart_bsp_rx_buffer_t;

extern uart_bsp_tx_buffer_t tx_buffer;
extern uart_bsp_rx_buffer_t rx_buffer;
#pragma pack(pop)
void uart_bsp_receive_message(uint8_t *data, uint16_t size);
void uart_bsp_send_message(uint8_t *data, uint16_t size);






#endif /* SRC_UART_BSP_H_ */
