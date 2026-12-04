#include "uart_communication.h"
#include "command_parser.h"
#include <stdio.h>

#define UART_TIMEOUT_MS 3000U

typedef enum {
  UART_IDLE,
  UART_WAIT_OK
} UartCommState;

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;
extern uint32_t ADC_value;
extern char str[50];

static UartCommState uart_state = UART_IDLE;
static uint32_t last_send_tick = 0;

static void send_adc_packet(void)
{
  int len = sprintf(str, "!ADC=%lu#\r\n", (unsigned long)ADC_value);
  if (len > 0)
  {
    HAL_UART_Transmit(&huart2, (uint8_t *)str, (uint16_t)len, 1000);
  }
}

void uart_communiation_fsm(void)
{
  switch (uart_state)
  {
    case UART_IDLE:
      if (command_flag == 1)
      {
        command_flag = 0;
        if (command_data == CMD_RST)
        {
          ADC_value = HAL_ADC_GetValue(&hadc1);
          send_adc_packet();
          last_send_tick = HAL_GetTick();
          uart_state = UART_WAIT_OK;
        }
      }
      break;

    case UART_WAIT_OK:
      if (command_flag == 1)
      {
        command_flag = 0;
        if (command_data == CMD_OK)
        {
          uart_state = UART_IDLE;
        }
        else if (command_data == CMD_RST)
        {
          ADC_value = HAL_ADC_GetValue(&hadc1);
          send_adc_packet();
          last_send_tick = HAL_GetTick();
        }
      }
      else if ((HAL_GetTick() - last_send_tick) >= UART_TIMEOUT_MS)
      {
        send_adc_packet();
        last_send_tick = HAL_GetTick();
      }
      break;
  }
}
