#include "stm32f10x.h"
#include "usart.h"
#include "KEY.h"
#include "LED.h"
#include "Delay.h"

UART_QUEN uart_quen;

int LED_callback(const uint8_t *payload,uint16_t payload_len)
{
    printf("LED_callback\r\n");
		GPIO_WriteBit(GPIOB, GPIO_Pin_0, Bit_RESET);
    return CMD_SUCCESS; 
}
int KEY_callback(const uint8_t *payload,uint16_t payload_len)
{   
    GPIO_WriteBit(GPIOB, GPIO_Pin_0, Bit_SET);
    printf("KEY_callback\r\n");
    return CMD_SUCCESS; 
}
cmd_entry_t cmd_table[] = {
    { .cmd_id = 1, .handler = LED_callback, .cmd_name = "CMD1" },
    { .cmd_id = 2, .handler = KEY_callback, .cmd_name = "CMD2" },
};

uint8_t data;
int main(void)
{  
    SysTick_Config(SystemCoreClock / 1000);
    UART_init(115200);
    UART_QUEN_Init(&uart_quen);
    led_init();
	

    dispatcher_init(cmd_table, 2);
    printf("Stm32 start\r\n");
	
	

    while (1)
    {
        if(UART_QUEN_GET(&uart_quen,&data) == UART_QUEN_OK)
        {
           dispatcher_handle(data, NULL, 0);
        }
    }
    // key_init();
    // event_st event;
		// 	printf("Event Start : \r\n");

    // while(1)
    // {
    //     /* 从事件队列中取事件 */
    //     if(quent_pop(&key_queue, &event) == quent_OK)
    //     {           
    //         if(event.event_name == KEY1_EVENT && event.event_flag == KEY1_PRESS)
    //         {
    //                 printf("key_event START\r\n");
    //         }
    //     }
    // }
}

void USART1_IRQHandler(void)
{
    uint8_t rx_data;
    while (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        rx_data = USART_ReceiveData(USART1);

        UART_QUEN_ADD(&uart_quen, rx_data);
    }
    USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    if (USART_GetITStatus(USART1, USART_IT_IDLE) != RESET)
    {
        volatile uint32_t tmp = USART1->SR;
        tmp = USART1->DR;
        (void)tmp;

        USART_ClearITPendingBit(USART1, USART_IT_IDLE);
    }
}
