/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "eth.h"
#include "memorymap.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "core_cm7.h"


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define LED_Green_Toggle() HAL_GPIO_TogglePin(GPIOB, LED_GREEN_Pin)
//#define SLO_IN()  {GPIOD->CRH&=0x0FFFFFFF; GPIOD->CRH|= (8 << 28);}
#define SLO_OUT() {GPIOD->MODER&= ~(3<<(7*2));GPIOD->MODER|=(1<<(7*2));GPIOD->OTYPER&= ~(1<<(7*2));GPIOD->PUPDR&=~(3<<(7*2));}  // 模�?��?�推?��輸出 50MHz
#define SLO_IN()  {GPIOD->MODER&= ~(3<<(7*2));GPIOD->PUPDR&=~(3<<(7*2));GPIOD->PUPDR|=(0<<(7*2));}



/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
GPIO_PinState keyState;
uint8_t buffer[30];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

uint32_t us_tick;


void HAL_DWT_Init(void)
{
	// us_tick = HAL_RCC_GetHCLKFreq() / (1000 * 1000);
	us_tick =  HAL_RCC_GetSysClockFreq() / (1000 * 1000);
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	#if (__CORTEX_M == 7)
	DWT->LAR = 0xC5ACCE55;
	#endif
	DWT->CTRL |= DWT_CTRL_CYCEVTENA_Msk;

return;
}

void HAL_DWT_Refreshustick(void)
{
	// us_tick = HAL_RCC_GetHCLKFreq() / (1000 * 1000);
	us_tick =  HAL_RCC_GetSysClockFreq() / (1000 * 1000);


return;
}

void HAL_DWT_USDelay(uint32_t us_time)
{
	uint32_t usdelay_cnt;

	usdelay_cnt = us_time * us_tick;
	DWT->CYCCNT = 0;
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
	while (DWT->CYCCNT < usdelay_cnt)
	{
	}

return;
}


void HAL_DWT_NSDelay(uint32_t ns_time)
{
	uint32_t nsdelay_cnt;

	nsdelay_cnt = ns_time * us_tick / 1000;
	DWT->CYCCNT = 0;
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
	while (DWT->CYCCNT < nsdelay_cnt)
	{
	}

return;
}


// 精�?�延?��（以 ns ?��?��位�??
void delay_ns(uint32_t ns) {
    uint32_t cycles = (SystemCoreClock * ns / 1000000000 );
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < cycles);
}



/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* Enable the CPU Cache */

  /* Enable I-Cache---------------------------------------------------------*/
  SCB_EnableICache();

  /* Enable D-Cache---------------------------------------------------------*/
  SCB_EnableDCache();

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ETH_Init();
  MX_USART3_UART_Init();
  MX_USB_OTG_HS_USB_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  HAL_DWT_Init();
  HAL_DWT_Refreshustick();


  HAL_UART_Receive_IT(&huart2, rxBuffer, RX_CMD_LEN);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  uint8_t frame[1] = {0x41};
  uint8_t framecount = 200;

  while (1)
  {


		  HAL_Delay(200);

		  LED_Green_Toggle();
		  // HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);
		  // HAL_Delay(10);
		  // HAL_DWT_USDelay(10);
		  // HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_RESET);

		  SLO_OUT();
		  HAL_GPIO_WritePin(GPIOD, SLO_DATA_Pin, GPIO_PIN_SET);

		  // HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);
		  LL_GPIO_SetOutputPin(GPIOA, MA_CLK_Pin);

		  HAL_DWT_USDelay(100);

			  // HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_RESET);
			  LL_GPIO_SetOutputPin(GPIOA, MA_CLK_Pin);
			  //__NOP();
			  //delay_ns(5000);
			  // HAL_DWT_USDelay(1);
			  // HAL_DWT_NSDelay(100);
			  delay_ns(200);
			  //HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);
			  LL_GPIO_ResetOutputPin(GPIOA, MA_CLK_Pin);
			  //__NOP();
			  //delay_ns(5000);
			  //HAL_DWT_USDelay(1);
			  //HAL_DWT_NSDelay(100);
			  delay_ns(200);

		  HAL_GPIO_WritePin(GPIOD, SLO_DATA_Pin, GPIO_PIN_RESET);
		  SLO_IN();

		  for(int i=0;i<40;i++){
			  //HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_RESET);
			  LL_GPIO_ResetOutputPin(GPIOA, MA_CLK_Pin);
			  //LL_GPIO_ResetOutputPin(GPIOC, TX485_Pin);
			  //__NOP();
			  //delay_ns(5000);
			  // HAL_DWT_USDelay(1);
			  // HAL_DWT_NSDelay(100);
			  delay_ns(200);
			  //HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);000000000000000000000000000000000000000000000000000.000000000000000000000
			  LL_GPIO_SetOutputPin(GPIOA, MA_CLK_Pin);
			  //LL_GPIO_SetOutputPin(GPIOC, TX485_Pin);
			  //delay_ns(25);

//			  keyState = HAL_GPIO_ReadPin(GPIOD, SLO_DATA_Pin);
//			  if (keyState == GPIO_PIN_SET){
//				  buffer[i] = 1;
//			  }
//			  else
//			  {
//				  buffer[i] = 0;
//			  }

			  //__NOP();
			  //delay_ns(5000);
			  //HAL_DWT_USDelay(1);
			  // HAL_DWT_NSDelay(100);
			  delay_ns(200);

//			  keyState = HAL_GPIO_ReadPin(GPIOD, SLO_DATA_Pin);
//			  if (keyState == GPIO_PIN_SET){
//				  buffer[i] = 1;
//			  }
//			  else
//			  {
//				  buffer[i] = 0;
//			  }

		  }
		  // HAL_DWT_USDelay(10);
		  // HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);
		  LL_GPIO_SetOutputPin(GPIOA, MA_CLK_Pin);
		  HAL_DWT_USDelay(10);

		  SLO_OUT();
		  HAL_GPIO_WritePin(GPIOD, SLO_DATA_Pin, GPIO_PIN_SET);

		  //HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_RESET);


		  // send_smartabs_frame();

//		  // 26, 50, 234
//		  frame[0] = framecount;
//		  HAL_UART_Transmit(&huart2,frame, 8, 500 );
//		  HAL_Delay(250);
//
//		  framecount++;
//		  if(framecount > 256){
//			  framecount = 0;
//		  }

//		  frame[0] = 026;
//		  HAL_UART_Transmit(&huart2,frame , 16, 500 );
//
//		  HAL_Delay(500);
//
//		  frame[0] = 50;
//		  HAL_UART_Transmit(&huart2,frame , 16, 500 );
//
//		  HAL_Delay(500);
//
//		  frame[0] = 234;
//		  HAL_UART_Transmit(&huart2,frame , 16, 500 );

		  frame[0] = 0x1A;
		  HAL_UART_Transmit_IT(&huart2, (uint8_t*) frame, sizeof(frame) );

		  // HAL_Delay(100);

//		  frame[0] = 0x2C;
//		  HAL_UART_Transmit(&huart2, (uint8_t*) frame, sizeof(frame), 500 );
//
//		  HAL_Delay(500);
//
//		  frame[0] = 0x3C;
//		  HAL_UART_Transmit(&huart2, (uint8_t*) frame, sizeof(frame), 500 );
//
//		  HAL_Delay(500);




//	  keyState = HAL_GPIO_ReadPin(GPIOC, B1_Pin);
//	  if (keyState == GPIO_PIN_SET){
//		  HAL_Delay(200);
//		  if (keyState == GPIO_PIN_SET){
//			  LED_Green_Toggle();
//			  // HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);
//			  // HAL_Delay(10);
//			  // HAL_DWT_USDelay(10);
//			  // HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_RESET);
//
//			  SLO_OUT();
//			  HAL_GPIO_WritePin(GPIOD, SLO_DATA_Pin, GPIO_PIN_SET);
//
//			  HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);
//			  HAL_DWT_USDelay(100);
//
//				  HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_RESET);
//				  //__NOP();
//				  delay_ns(500);
//				  HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);
//				  //__NOP();
//				  delay_ns(500);
//
//			  HAL_GPIO_WritePin(GPIOD, SLO_DATA_Pin, GPIO_PIN_RESET);
//			  SLO_IN();
//
//			  for(int i=0;i<40;i++){
//				  HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_RESET);
//				  //__NOP();
//				  delay_ns(500);
//				  HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);
//				  //__NOP();
//				  delay_ns(500);
//			  }
//			  // HAL_DWT_USDelay(10);
//			  HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_SET);
//			  HAL_DWT_USDelay(100);
//
//			  //HAL_GPIO_WritePin(GPIOA, MA_CLK_Pin, GPIO_PIN_RESET);
//
//		  }
//
//	  }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }



  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 68;
  RCC_OscInitStruct.PLL.PLLP = 1;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_3;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 6144;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */




/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
