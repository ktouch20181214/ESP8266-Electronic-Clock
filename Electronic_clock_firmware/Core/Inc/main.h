/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 STMicroelectronics.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define MCU_A_Pin GPIO_PIN_0
#define MCU_A_GPIO_Port GPIOA
#define MCU_B_Pin GPIO_PIN_1
#define MCU_B_GPIO_Port GPIOA
#define MCU_C_Pin GPIO_PIN_2
#define MCU_C_GPIO_Port GPIOA
#define MCU_D_Pin GPIO_PIN_3
#define MCU_D_GPIO_Port GPIOA
#define MCU_E_Pin GPIO_PIN_4
#define MCU_E_GPIO_Port GPIOA
#define MCU_F_Pin GPIO_PIN_5
#define MCU_F_GPIO_Port GPIOA
#define MCU_G_Pin GPIO_PIN_6
#define MCU_G_GPIO_Port GPIOA
#define MCU_DOT_Pin GPIO_PIN_7
#define MCU_DOT_GPIO_Port GPIOA
#define MCU_DIC5_P_Pin GPIO_PIN_0
#define MCU_DIC5_P_GPIO_Port GPIOB
#define MCU_DIC1_Pin GPIO_PIN_1
#define MCU_DIC1_GPIO_Port GPIOB
#define MCU_DIC2_Pin GPIO_PIN_2
#define MCU_DIC2_GPIO_Port GPIOB
#define MCU_DIC3_Pin GPIO_PIN_10
#define MCU_DIC3_GPIO_Port GPIOB
#define MCU_DIC4_Pin GPIO_PIN_11
#define MCU_DIC4_GPIO_Port GPIOB
#define MCU_DIC5_N_Pin GPIO_PIN_12
#define MCU_DIC5_N_GPIO_Port GPIOB
#define MCU_CHECK0_Pin GPIO_PIN_13
#define MCU_CHECK0_GPIO_Port GPIOB
#define MCU_CHECK1_Pin GPIO_PIN_14
#define MCU_CHECK1_GPIO_Port GPIOB
#define MCU_CHECK2_Pin GPIO_PIN_15
#define MCU_CHECK2_GPIO_Port GPIOB
#define MCU_CHECK3_Pin GPIO_PIN_8
#define MCU_CHECK3_GPIO_Port GPIOA
#define MCU_BEEP_Pin GPIO_PIN_7
#define MCU_BEEP_GPIO_Port GPIOC

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
