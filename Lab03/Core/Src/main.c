/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f4xx.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

// Bang SinTable (100..9900), chu ky 192 mau
const uint16_t SinTable[256] = {
    9900, 9899, 9894, 9887, 9876, 9863, 9847, 9828, 9806, 9781, 9753, 9723, 9689, 9653, 9614, 9572,
    9527, 9480, 9430, 9377, 9321, 9263, 9202, 9137, 9070, 9000, 8928, 8853, 8775, 8695, 8612, 8527,
    8439, 8348, 8256, 8161, 8063, 7964, 7862, 7758, 7651, 7543, 7432, 7319, 7204, 7087, 6968, 6847,
    6724, 6599, 6472, 6344, 6214, 6083, 5950, 5815, 5680, 5543, 5405, 5266, 5125, 4984, 4842, 4699,
    4555, 4410, 4265, 4119, 3973, 3826, 3679, 3531, 3383, 3235, 3087, 2939, 2791, 2643, 2495, 2348,
    2201, 2055, 1909, 1764, 1619, 1475, 1332, 1190, 1049, 909, 771, 634, 499, 366, 235, 106,
    100, 106, 235, 366, 499, 634, 771, 909, 1049, 1190, 1332, 1475, 1619, 1764, 1909, 2055,
    2201, 2348, 2495, 2643, 2791, 2939, 3087, 3235, 3383, 3531, 3679, 3826, 3973, 4119, 4265, 4410,
    4555, 4699, 4842, 4984, 5125, 5266, 5405, 5543, 5680, 5815, 5950, 6083, 6214, 6344, 6472, 6599,
    6724, 6847, 6968, 7087, 7204, 7319, 7432, 7543, 7651, 7758, 7862, 7964, 8063, 8161, 8256, 8348,
    8439, 8527, 8612, 8695, 8775, 8853, 8928, 9000, 9070, 9137, 9202, 9263, 9321, 9377, 9430, 9480,
    9527, 9572, 9614, 9653, 9689, 9723, 9753, 9781, 9806, 9828, 9847, 9863, 9876, 9887, 9894, 9899,
    9900, 9899, 9894, 9887, 9876, 9863, 9847, 9828, 9806, 9781, 9753, 9723, 9689, 9653, 9614, 9572,
    9527, 9480, 9430, 9377, 9321, 9263, 9202, 9137, 9070, 9000, 8928, 8853, 8775, 8695, 8612, 8527,
    8439, 8348, 8256, 8161, 8063, 7964, 7862, 7758, 7651, 7543, 7432, 7319, 7204, 7087, 6968, 6847,
    6724, 6599, 6472, 6344, 6214, 6083, 5950, 5815, 5680, 5543, 5405, 5266, 5125, 4984, 4842, 4699
};

// Che do nhap nhay 2 Hz: tick 1 ms, chu ky 500 ms
static void Mode_Blink(uint8_t duty)
{
    TIM2->PSC  = 15999;
    TIM2->ARR  = 499;
    TIM2->CCR1 = (500U * duty) / 100U;
    TIM2->EGR  = TIM_EGR_UG;      // nap PSC/ARR/CCR1 ngay
}

// Che do den tho ~100 Hz: tick 1 us, chu ky 10 ms
static void Mode_Breathe(void)
{
    TIM2->PSC  = 15;
    TIM2->ARR  = 9999;
    TIM2->CCR1 = SinTable[0];
    TIM2->EGR  = TIM_EGR_UG;
}

void TIM2_PWM_Init(void)
{
    // Bat clock TIM2
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    TIM2->CR1 = 0;

    TIM2->CCMR1 &= ~(7U << 4);
    TIM2->CCMR1 |= (6U << 4) | TIM_CCMR1_OC1PE;
    TIM2->CCER |= TIM_CCER_CC1E;

    TIM2->CR1 |= TIM_CR1_ARPE;

    // Khoi dong: nhap nhay 2 Hz, duty 30%
    Mode_Blink(30);

    // Bat dau Timer
    TIM2->CR1 |= TIM_CR1_CEN;
}

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  /* USER CODE BEGIN 2 */
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

  // PA15: Alternate Function, AF1 (TIM2_CH1)
  GPIOA->MODER &= ~(3U << (15 * 2));
  GPIOA->MODER |=  (2U << (15 * 2));
  GPIOA->AFR[1] &= ~(0xFU << 28);
  GPIOA->AFR[1] |=  (1U << 28);

  // PA1,PA2 input, pull-down
  GPIOA->MODER &= ~((3U << (1 * 2)) | (3U << (2 * 2)));
  GPIOA->PUPDR &= ~((3U << (1 * 2)) | (3U << (2 * 2)));
  GPIOA->PUPDR |=  ((2U << (1 * 2)) | (2U << (2 * 2)));

  TIM2_PWM_Init();   // khoi dong: nhap nhay 2 Hz, duty 30%

  const uint8_t duty_tab[] = {30, 50, 70, 90, 10};
  uint8_t  duty_index = 0;
  uint8_t  last_change = 0;
  uint8_t  breathing = 0;
  uint16_t i = 0;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    uint8_t change_now = (GPIOA->IDR & (1U << 1)) ? 1 : 0;
    if (GPIOA->IDR & (1U << 2))                 // giu nut Breathe (PA2)
    {
      if (!breathing)
      {
        breathing = 1;
        i = 0;
        Mode_Breathe();                         // PWM ~100 Hz
      }
      TIM2->CCR1 = SinTable[i];
      i = (i + 1) % 192;                        // 1 chu ky sin = 192 mau
      HAL_Delay(5);
      last_change = change_now;                 // tranh kich Change sai khi nha
    }
    else
    {
      if (breathing)                            // vua nha Breathe
      {
        breathing = 0;
        Mode_Blink(duty_tab[duty_index]);       // ve nhap nhay 2 Hz
      }

      if (change_now && !last_change)           // nhan nut Change (PA1)
      {
        duty_index = (duty_index + 1) % 5;
        TIM2->CCR1 = (500U * duty_tab[duty_index]) / 100U;
        HAL_Delay(30);                          // chong rung
      }
      last_change = change_now;
    }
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pins : PA1 PA2 */
  GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PA15 */
  GPIO_InitStruct.Pin = GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
