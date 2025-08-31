/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : UART IMU Receiver Example (Blue Pill)
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"
#include <string.h>
#include <stdio.h>

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1; // USART1 handle

#define FRAME_HEADER 0x55
#define RX_BUFFER_SIZE 9

uint8_t rx_byte;
uint8_t rx_buffer[RX_BUFFER_SIZE];
uint8_t rx_index = 0;

typedef struct {
    int16_t ax, ay, az;
} IMU_Data;

IMU_Data imu;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
void process_frame(uint8_t *frame);

/* Main ----------------------------------------------------------------------*/
int main(void)
{
    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* Configure the system clock */
    SystemClock_Config();

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_USART1_UART_Init();

    /* Infinite loop */
    while (1)
    {
        /* Receive one byte in blocking mode */
        if (HAL_UART_Receive(&huart1, &rx_byte, 1, HAL_MAX_DELAY) == HAL_OK)
        {
            /* Frame start detection */
            if (rx_index == 0)
            {
                if (rx_byte == FRAME_HEADER)
                {
                    rx_buffer[rx_index++] = rx_byte;
                }
            }
            else
            {
                rx_buffer[rx_index++] = rx_byte;
                if (rx_index == RX_BUFFER_SIZE)
                {
                    process_frame(rx_buffer);
                    rx_index = 0;
                }
            }
        }
    }
}

/* USER CODE BEGIN 0 */

/* Process received 9-byte acceleration frame */
void process_frame(uint8_t *frame)
{
    if (frame[0] != FRAME_HEADER) return;

    uint8_t type = frame[1];
    if (type != 0x50) return; // Only handle accel frame

    int16_t x = frame[2] | (frame[3] << 8);
    int16_t y = frame[4] | (frame[5] << 8);
    int16_t z = frame[6] | (frame[7] << 8);
    uint8_t checksum = frame[8];

    /* Verify checksum */
    uint16_t sum = 0;
    for (int i = 0; i < 8; i++) sum += frame[i];
    if ((sum & 0xFF) != checksum) return;

    imu.ax = x;
    imu.ay = y;
    imu.az = z;

    /* Print decoded data over UART */
    char buf[100];
    int len = snprintf(buf, sizeof(buf), "Acc:%d,%d,%d\r\n", imu.ax, imu.ay, imu.az);
    HAL_UART_Transmit(&huart1, (uint8_t*)buf, len, HAL_MAX_DELAY);
}

/* USART1 init function ------------------------------------------------------*/
static void MX_USART1_UART_Init(void)
{
    /* USER CODE BEGIN USART1_Init 0 */

    /* USER CODE END USART1_Init 0 */

    /* USER CODE BEGIN USART1_Init 1 */

    /* USER CODE END USART1_Init 1 */

    huart1.Instance = USART1;
    huart1.Init.BaudRate = 9600;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart1);

    /* USER CODE BEGIN USART1_Init 2 */

    /* USER CODE END USART1_Init 2 */
}

/* GPIO init function --------------------------------------------------------*/
static void MX_GPIO_Init(void)
{
    /* GPIO Ports Clock Enable */
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* USER CODE BEGIN MX_GPIO_Init 0 */

    /* USER CODE END MX_GPIO_Init 0 */

    /* USER CODE BEGIN MX_GPIO_Init 1 */

    /* USER CODE END MX_GPIO_Init 1 */
}

/* System Clock Configuration ------------------------------------------------*/
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /* Initializes the CPU, AHB and APB busses clocks */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    /* Initializes the CPU, AHB and APB busses clocks */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2);
}
