/*
 * uart_bsp.c
 *
 *  Created on: Jul 2, 2026
 *      Author: vuhlm
 */

#include "uart_bsp.h"

// uint8_t rx_buffer[UART_BSP_RX_BUFFER_SIZE];
uart_bsp_tx_buffer_t tx_buffer;
uart_bsp_rx_buffer_t rx_buffer;

void uart_bsp_send_dma(uint8_t *data, uint16_t size)
{
    HAL_UART_Transmit_DMA(&huart2, data, size);
}

void uart_bsp_send_message(uint8_t *data, uint16_t size)
{
    tx_buffer.header = 0xAA; // Example header
    memcpy(tx_buffer.data, data, size);
    checksum(tx_buffer.data, size, &tx_buffer.check_sum);
    uart_bsp_send_dma(&tx_buffer, sizeof(tx_buffer));
}

void uart_bsp_receive_dma(uint8_t *data, uint16_t size)
{
    HAL_UART_Receive_DMA(&huart2, data, size);
}

void uart_bsp_receive_message(uint8_t *data, uint16_t size)
{
    uart_bsp_receive_dma(data, size);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        uart_bsp_receive_message(&rx_buffer, sizeof(rx_buffer));
    }
}

void checksum(uint8_t *data, uint16_t size, uint8_t *checksum)
{
    uint8_t sum = 0;
    for (uint16_t i = 0; i < size; i++)
    {
        sum += data[i];
    }
    *checksum = sum & 0xFF;
}
