#pragma once
#include "main.h"
#define TIM_CHANNEL_1 1U
static int htim14;
#define __HAL_TIM_SET_COMPARE(timer, channel, value) ((void)(timer), (void)(channel), (void)(value))
static inline int HAL_TIM_PWM_Stop(int *t,unsigned c) {(void)t;(void)c;return HAL_OK;}
static inline int HAL_TIM_PWM_Start(int *t,unsigned c) {(void)t;(void)c;return HAL_OK;}
