/*
 * stm32f446_gpio_driver.h
 *
 *  Created on: Dec 15, 2025
 *      Author: shubh
 */

#ifndef INC_STM32F446_GPIO_DRIVER_H_
#define INC_STM32F446_GPIO_DRIVER_H_

#include "stm32f446xx.h"

// =========================================================================================
// Peripheral Definitions (to establish GPIO_RegDef_t)
// We are aliasing the CMSIS type (GPIO_TypeDef) to the custom type (GPIO_RegDef_t).
// This must be done after including stm32f446xx.h.
// =========================================================================================
typedef GPIO_TypeDef GPIO_RegDef_t;

// =========================================================================================
// User Defined Structures for GPIO Configuration
// =========================================================================================

/**
 * @brief GPIO Pin Configuration Structure
 */
typedef struct
{
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;
	uint8_t GPIO_PinSpeed;
	uint8_t GPIO_PinPuPdControl;
	uint8_t GPIO_PinOPType;
	uint8_t GPIO_PinAltFunMode;
}GPIO_PinConfig_t;

/**
 * @brief GPIO Handle Structure (contains base address and configuration)
 */
typedef struct {
	GPIO_RegDef_t *pGPIOx; // Base address of the GPIO port to which the pin belongs
	GPIO_PinConfig_t GPIO_PinConfig; // Pin configuration settings
}GPIO_Handle_t;
#define __IO volatile


// =========================================================================================
// General Macros
// =========================================================================================
#define ENABLE             1
#define DISABLE            0
#define SET                ENABLE
#define RESET              DISABLE

// =========================================================================================
// GPIO Pin Number Macros
// =========================================================================================
#define GPIO_PIN_NO_0      0
#define GPIO_PIN_NO_1      1
#define GPIO_PIN_NO_2      2
#define GPIO_PIN_NO_3      3
#define GPIO_PIN_NO_4      4
#define GPIO_PIN_NO_5      5
#define GPIO_PIN_NO_6      6
#define GPIO_PIN_NO_7      7
#define GPIO_PIN_NO_8      8
#define GPIO_PIN_NO_9      9
#define GPIO_PIN_NO_10     10
#define GPIO_PIN_NO_11     11
#define GPIO_PIN_NO_12     12
#define GPIO_PIN_NO_13     13
#define GPIO_PIN_NO_14     14
#define GPIO_PIN_NO_15     15


// ====================================================================
// SECTION X: APB2 Peripheral Base Addresses (Add this where APB2 is defined)
// ====================================================================
#define EXTI_BASEADDR       (0x40013C00U)
// ====================================================================
// SECTION Y: Peripheral Access Macros (Add/check this section)
// ====================================================================

// Define the EXTI peripheral pointer
#define EXTI                ((EXTI_TypeDef*)EXTI_BASEADDR)
// =========================================================================================
// GPIO Pin Mode Macros
// =========================================================================================
#define GPIO_MODE_IN       0
#define GPIO_MODE_OUT      1
#define GPIO_MODE_ALTFN    2
#define GPIO_MODE_ANALOG   3
#define GPIO_MODE_IT_FT    4 // Input Fallin-Edge Trigger
#define GPIO_MODE_IT_RT    5 // Input Rising-Edge Trigger
#define GPIO_MODE_IT_RFT   6 // Input Rising-Falling Edge Trigger

// =========================================================================================
// GPIO Output Type Macros
// =========================================================================================
#define GPIO_OP_TYPE_PP    0 // Push-Pull
#define GPIO_OP_TYPE_OD    1 // Open-Drain

// =========================================================================================
// GPIO Output Speed Macros
// =========================================================================================
#define GPIO_SPEED_LOW     0
#define GPIO_SPEED_MEDIUM  1
#define GPIO_SPEED_FAST    2
#define GPIO_SPEED_HIGH    3

// =========================================================================================
// GPIO Pull-up Pull-down Macros
// =========================================================================================
#define GPIO_NO_PUPD       0
#define GPIO_PIN_PU        1 // Pull-Up
#define GPIO_PIN_PD        2 // Pull-Down

// Typically found in a device-specific header file (*.h)
#define GPIO_PIN_SET 1U
#define GPIO_PIN_RESET 0U

// =========================================================================================
// Clock Enable/Disable and Reset Macros (Fixes implicit declaration warnings)
// NOTE: These assume the RCC base address and register definitions are in stm32f446xx.h
// RCC AHB1 peripheral clock enable register (RCC_AHB1ENR) bit positions
// =========================================================================================
#define GPIOA_PCLK_EN()    (RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN()    (RCC->AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN()    (RCC->AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN()    (RCC->AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN()    (RCC->AHB1ENR |= (1 << 4))
// ... and so on for other ports

#define GPIOA_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 4))




#define SYSCFG_PCLK_EN()   (RCC->APB2ENR |= (1 << 14))

// RCC AHB1 peripheral reset register (RCC_AHB1RSTR) bit positions
#define GPIOA_REG_RESET()  do{ (RCC->AHB1RSTR |= (1 << 0)); (RCC->AHB1RSTR &= ~(1 << 0)); }while(0)
#define GPIOB_REG_RESET()  do{ (RCC->AHB1RSTR |= (1 << 1)); (RCC->AHB1RSTR &= ~(1 << 1)); }while(0)
#define GPIOC_REG_RESET()  do{ (RCC->AHB1RSTR |= (1 << 2)); (RCC->AHB1RSTR &= ~(1 << 2)); }while(0)
#define GPIOD_REG_RESET()  do{ (RCC->AHB1RSTR |= (1 << 3)); (RCC->AHB1RSTR &= ~(1 << 3)); }while(0)
#define GPIOE_REG_RESET()  do{ (RCC->AHB1RSTR |= (1 << 4)); (RCC->AHB1RSTR &= ~(1 << 4)); }while(0)
// ... and so on for other ports

// =========================================================================================
// Driver Function Prototypes
// =========================================================================================

// Peripheral Clock Setup
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx,uint8_t EnorDi);

// Init and De-Init
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

// Data Read and Write
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
// Corrected signature: Port Write takes 16-bit value
void GPIO_WriteFromOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void GPIO_WriteFromOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber,uint8_t Value);

// Toggle
// Corrected signature: Toggle takes PinNumber
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber);
void GPIO_IRQPrioityConfig(uint8_t IRQNumber,uint8_t IRQPriority);
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
// IRQ Configuration and ISR handling
void GPIO_IRQHandling(uint8_t PinNumber);

#endif /* INC_STM32F446_GPIO_DRIVER_H_ */
