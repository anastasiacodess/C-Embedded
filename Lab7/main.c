/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdlib.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LED_GREEN   GPIO_PIN_12   /* tilt left     */
#define LED_ORANGE  GPIO_PIN_13   /* tilt right    */
#define LED_RED     GPIO_PIN_14   /* tilt forward  */
#define LED_BLUE    GPIO_PIN_15   /* tilt backward */
#define LED_ALL     (LED_GREEN | LED_ORANGE | LED_RED | LED_BLUE)

#define ACC_CS_PORT GPIOE
#define ACC_CS_PIN  GPIO_PIN_3

#define REG_WHO_AM_I    0x0F
#define ID_LIS302DL     0x3B
#define ID_LIS3DSH      0x3F

/* LIS302DL */
#define L302_CTRL_REG1  0x20      /* 0x47: power on, 100 Hz, X/Y/Z enabled, +/-2 g */
#define L302_OUT_X      0x29      /* 8-bit signed, 18 mg per digit */
#define L302_OUT_Y      0x2B
#define L302_OUT_Z      0x2D

/* LIS3DSH */
#define L3DSH_CTRL_REG4 0x20      /* 0x67: 100 Hz, X/Y/Z enabled */
#define L3DSH_OUT_X_L   0x28      /* 16-bit, +/-2 g: 16384 per g */

#define SPI_READ        0x80
#define SPI_AUTOINC     0x40      /* LIS302DL: increment address on multi-byte read */

#define TILT_MG         300       /* about 17 degrees from horizontal */

/* Which board axis is "forward" and "left". If the LEDs light
   for the opposite side, swap the sign here. */
#define FORWARD_AXIS_X  1         /* forward/back is the X axis */
#define FORWARD_SIGN    (+1)
#define LEFT_SIGN       (+1)

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

/* USER CODE BEGIN PV */
volatile uint8_t  acc_id = 0;           /* 0x3B = LIS302DL, 0x3F = LIS3DSH */
volatile int16_t  acc_x_mg = 0, acc_y_mg = 0, acc_z_mg = 0;   /* for Live Expressions */
volatile uint8_t  tilt = 0;             /* 0 level, 1 forward, 2 back, 3 left, 4 right */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static void acc_write(uint8_t reg, uint8_t val)
{
  uint8_t buf[2] = { reg, val };
  HAL_GPIO_WritePin(ACC_CS_PORT, ACC_CS_PIN, GPIO_PIN_RESET);
  HAL_SPI_Transmit(&hspi1, buf, 2, 10);
  HAL_GPIO_WritePin(ACC_CS_PORT, ACC_CS_PIN, GPIO_PIN_SET);
}

static void acc_read(uint8_t reg, uint8_t *dst, uint16_t len)
{
  uint8_t addr = reg | SPI_READ;
  if (len > 1 && acc_id == ID_LIS302DL)
    addr |= SPI_AUTOINC;
  HAL_GPIO_WritePin(ACC_CS_PORT, ACC_CS_PIN, GPIO_PIN_RESET);
  HAL_SPI_Transmit(&hspi1, &addr, 1, 10);
  HAL_SPI_Receive(&hspi1, dst, len, 10);
  HAL_GPIO_WritePin(ACC_CS_PORT, ACC_CS_PIN, GPIO_PIN_SET);
}

static void acc_init(void)
{
  uint8_t id;
  acc_read(REG_WHO_AM_I, &id, 1);
  acc_id = id;
  if (acc_id == ID_LIS3DSH)
    acc_write(L3DSH_CTRL_REG4, 0x67);
  else
    acc_write(L302_CTRL_REG1, 0x47);
  HAL_Delay(20);
}

/* Reads X, Y, Z and converts them to milli-g */
static void acc_update(void)
{
  if (acc_id == ID_LIS3DSH)
  {
    uint8_t r[6];
    for (int i = 0; i < 6; i++)          /* one register per transfer: no auto-increment needed */
      acc_read((uint8_t)(L3DSH_OUT_X_L + i), &r[i], 1);
    acc_x_mg = (int16_t)((int32_t)(int16_t)(r[1] << 8 | r[0]) * 1000 / 16384);
    acc_y_mg = (int16_t)((int32_t)(int16_t)(r[3] << 8 | r[2]) * 1000 / 16384);
    acc_z_mg = (int16_t)((int32_t)(int16_t)(r[5] << 8 | r[4]) * 1000 / 16384);
  }
  else
  {
    uint8_t r[5];                       /* OUT_X, -, OUT_Y, -, OUT_Z */
    acc_read(L302_OUT_X, r, 5);
    acc_x_mg = (int16_t)((int8_t)r[0] * 18);
    acc_y_mg = (int16_t)((int8_t)r[2] * 18);
    acc_z_mg = (int16_t)((int8_t)r[4] * 18);
  }
}

/* Lights the LED for the side the board is tilted to; level - all off */
static void show_tilt(void)
{
  int fb = FORWARD_AXIS_X ? acc_x_mg : acc_y_mg;   /* forward / backward */
  int lr = FORWARD_AXIS_X ? acc_y_mg : acc_x_mg;   /* left / right */
  fb *= FORWARD_SIGN;
  lr *= LEFT_SIGN;

  uint16_t led = 0;
  tilt = 0;
  if (abs(fb) >= abs(lr))
  {
    if (fb >  TILT_MG) { led = LED_RED;    tilt = 1; }
    if (fb < -TILT_MG) { led = LED_BLUE;   tilt = 2; }
  }
  else
  {
    if (lr >  TILT_MG) { led = LED_GREEN;  tilt = 3; }
    if (lr < -TILT_MG) { led = LED_ORANGE; tilt = 4; }
  }
  HAL_GPIO_WritePin(GPIOD, LED_ALL & ~led, GPIO_PIN_RESET);
  if (led)
    HAL_GPIO_WritePin(GPIOD, led, GPIO_PIN_SET);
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
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  HAL_GPIO_WritePin(ACC_CS_PORT, ACC_CS_PIN, GPIO_PIN_SET);
  acc_init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    acc_update();
    show_tilt();
    HAL_Delay(50);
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
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pin : PE3 */
  GPIO_InitStruct.Pin = GPIO_PIN_3;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : PD12 PD13 PD14 PD15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pin : PE0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
#ifdef USE_FULL_ASSERT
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
