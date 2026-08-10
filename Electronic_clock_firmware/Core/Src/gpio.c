/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, MCU_A_Pin|MCU_B_Pin|MCU_C_Pin|MCU_D_Pin
                          |MCU_E_Pin|MCU_F_Pin|MCU_G_Pin|MCU_DOT_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MCU_DIC5_P_GPIO_Port, MCU_DIC5_P_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, MCU_DIC1_Pin|MCU_DIC2_Pin|MCU_DIC3_Pin|MCU_DIC4_Pin
                          |MCU_DIC5_N_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MCU_BEEP_GPIO_Port, MCU_BEEP_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : MCU_A_Pin MCU_B_Pin MCU_C_Pin MCU_D_Pin
                           MCU_E_Pin MCU_F_Pin MCU_G_Pin MCU_DOT_Pin */
  GPIO_InitStruct.Pin = MCU_A_Pin|MCU_B_Pin|MCU_C_Pin|MCU_D_Pin
                          |MCU_E_Pin|MCU_F_Pin|MCU_G_Pin|MCU_DOT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : MCU_DIC5_P_Pin MCU_DIC1_Pin MCU_DIC2_Pin MCU_DIC3_Pin
                           MCU_DIC4_Pin MCU_DIC5_N_Pin */
  GPIO_InitStruct.Pin = MCU_DIC5_P_Pin|MCU_DIC1_Pin|MCU_DIC2_Pin|MCU_DIC3_Pin
                          |MCU_DIC4_Pin|MCU_DIC5_N_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : MCU_CHECK0_Pin MCU_CHECK1_Pin MCU_CHECK2_Pin */
  GPIO_InitStruct.Pin = MCU_CHECK0_Pin|MCU_CHECK1_Pin|MCU_CHECK2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : MCU_CHECK3_Pin */
  GPIO_InitStruct.Pin = MCU_CHECK3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(MCU_CHECK3_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : MCU_BEEP_Pin */
  GPIO_InitStruct.Pin = MCU_BEEP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(MCU_BEEP_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
