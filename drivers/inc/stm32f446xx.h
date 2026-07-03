 /*
 * stm32f446xx.h
 *
 *  Created on: Dec 15, 2025
 *      Author: shubh
 */

#ifndef INC_STM32F446XX_H_
#define INC_STM32F446XX_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** @addtogroup Configuration_section_for_CMSIS
  * @{
  */

/**
  * @brief Configuration of the Cortex-M4 Processor and Core Peripherals
  */
// ====================================================================
// SECTION 1: Standard Integer Types (Ensures uint32_t is available)
// ====================================================================
// We include this to define uint32_t, uint8_t, etc., without conflicting
// with the compiler's own standard library definition.
#include <stdint.h>

#include<stddef.h>
#include "stm32f446xx_usart_driver.h"
#include "stm32f446xx_i2c_driver.h"
#include "stm32f446xx_rcc_driver.h"
#define __weak __attribute__((weak))
// ====================================================================
// SECTION 2: NVIC Register Definitions (Fixed Pointers)
// ====================================================================
// Base address for Cortex-M4 System Peripherals (NVIC)
#define NVIC_BASEADDR       (0xE000E100U)

// Corrected NVIC Priority Base Address definition (Casted as pointer)
#define NVIC_PR_BASE_ADDR   ((volatile uint32_t*)0xE000E400U)

// Number of priority bits implemented in Interrupt Priority Register
#define NO_PR_BITS_IMPLEMENTED  4

/*
 * NVIC Interrupt Set-Enable Registers (ISER) - Casted as pointers
 */
#define NVIC_ISER0   ((volatile uint32_t*) (NVIC_BASEADDR + 0x000)) // For IRQs 0-31
#define NVIC_ISER1   ((volatile uint32_t*) (NVIC_BASEADDR + 0x004)) // For IRQs 32-63
#define NVIC_ISER2   ((volatile uint32_t*) (NVIC_BASEADDR + 0x008)) // For IRQs 64-95
#define NVIC_ISER3   ((volatile uint32_t*) (NVIC_BASEADDR + 0x00C)) // For IRQs 96-127

/*
 * NVIC Interrupt Clear-Enable Registers (ICER) - Casted as pointers
 */
#define NVIC_ICER0   ((volatile uint32_t*) (NVIC_BASEADDR + 0x080)) // For IRQs 0-31
#define NVIC_ICER1   ((volatile uint32_t*) (NVIC_BASEADDR + 0x084)) // For IRQs 32-63
#define NVIC_ICER2   ((volatile uint32_t*) (NVIC_BASEADDR + 0x088)) // For IRQs 64-95
#define NVIC_ICER3   ((volatile uint32_t*) (NVIC_BASEADDR + 0x08C)) // For IRQs 96-127
#define __CM4_REV                 0x0001U  /*!< Core revision r0p1                            */
#define __MPU_PRESENT             1U       /*!< STM32F4XX provides an MPU                     */
#define __NVIC_PRIO_BITS          4U       /*!< STM32F4XX uses 4 Bits for the Priority Levels */
#define __Vendor_SysTickConfig    0U       /*!< Set to 1 if different SysTick Config is used  */
#define __FPU_PRESENT             1U       /*!< FPU present                                   */

#define I2C1_BASEADDR        (APB1PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR        (APB1PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR        (APB1PERIPH_BASEADDR + 0x5C00)


#define USART2_BASEADDR      (APB1PERIPH_BASEADDR + 0x4400)
#define USART3_BASEADDR      (APB1PERIPH_BASEADDR + 0x4800)
#define UART4_BASEADDR      (APB1PERIPH_BASEADDR + 0x4C00)
#define USART5_BASEADDR      (APB1PERIPH_BASEADDR + 0x5000)





// In stm32f446xx.h within the RCC_TypeDef structure:


// In stm32f446xx.h
// ====================================================================
// Peripheral Base Addresses (Add this where APB2 peripherals are listed)
// ====================================================================
#define SYSCFG_BASEADDR        (0x40013800U)

// ====================================================================
// Peripheral Access Macros (Add this where you define RCC, EXTI, etc.)
// ====================================================================
#define SYSCFG                 ((SYSCFG_TypeDef*)SYSCFG_BASEADDR)

#define __IO volatile
typedef struct
{
  __IO uint32_t MEMRMP;       /*!< SYSCFG memory remap register,                      Address offset: 0x00      */
  __IO uint32_t PMC;          /*!< SYSCFG peripheral mode configuration register,     Address offset: 0x04      */
  __IO uint32_t EXTICR[4];    /*!< SYSCFG external interrupt configuration registers, Address offset: 0x08-0x14 */
  uint32_t      RESERVED[2];  /*!< Reserved, 0x18-0x1C                                                          */
  __IO uint32_t CMPCR;        /*!< SYSCFG Compensation cell control register,         Address offset: 0x20      */
  uint32_t      RESERVED1[2]; /*!< Reserved, 0x24-0x28                                                          */
  __IO uint32_t CFGR;         /*!< SYSCFG Configuration register,                     Address offset: 0x2C      */
} SYSCFG_TypeDef;


// ====================================================================
// SECTION X: SPI Status Register (SPI_SR) Bit Position Macros
// ====================================================================

#define SPI_SR_RXNE     0  // Receive buffer not empty
#define SPI_SR_TXE      1  // Transmit buffer empty
#define SPI_SR_CRCERR   4  // CRC error flag
#define SPI_SR_MODF     5  // Mode fault
#define SPI_SR_OVR      6  // Overrun flag
#define SPI_SR_BSY      7  // Busy flag
#define SPI_SR_FRE      8  // Frame format error

// In stm32f446xx.h, along with other peripheral structs (like EXTI_TypeDef)
// ====================================================================
// Peripheral Base Addresses
// ====================================================================
#define RCC_BASEADDR        (0x40023800U)

// ====================================================================
// Peripheral Access Macros (for peripherals with defined structs)
// ====================================================================
#define RCC                 ((RCC_TypeDef*)RCC_BASEADDR)


#define PERIPH_BASE           0x40000000UL
#define APB1PERIPH_BASE       PERIPH_BASE
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x00010000UL)
#define AHB1PERIPH_BASE       (PERIPH_BASE + 0x00020000UL)
#define AHB2PERIPH_BASE       (PERIPH_BASE + 0x10000000UL)


typedef struct
{
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile uint32_t AHB3RSTR;
    uint32_t      RESERVED0;     // 0x1C
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    uint32_t      RESERVED1[2];  // 0x28-0x2C
    volatile uint32_t AHB1ENR;       // 0x30
    volatile uint32_t AHB2ENR;       // 0x34 <-- IMPORTANT: Add this
    volatile uint32_t AHB3ENR;       // 0x38 <-- IMPORTANT: Add this
    uint32_t      RESERVED4;         // 0x3C <-- IMPORTANT: Add this
    volatile uint32_t APB1ENR;       // 0x40
    volatile uint32_t APB2ENR;       // 0x44 <-- IMPORTANT: Fixes the original error
    // ... continue with other RCC registers
} RCC_TypeDef;

// Note: If you have __vo defined as volatile, use that instead of volatile uint32_t.

#define __IO volatile
typedef struct
{
  __IO uint32_t IMR;    /*!< EXTI Interrupt mask register,            Address offset: 0x00 */
  __IO uint32_t EMR;    /*!< EXTI Event mask register,                Address offset: 0x04 */
  __IO uint32_t RTSR;   /*!< EXTI Rising trigger selection register,  Address offset: 0x08 */
  __IO uint32_t FTSR;   /*!< EXTI Falling trigger selection register, Address offset: 0x0C */
  __IO uint32_t SWIER;  /*!< EXTI Software interrupt event register,  Address offset: 0x10 */
  __IO uint32_t PR;     /*!< EXTI Pending register,                   Address offset: 0x14 */
} EXTI_TypeDef;
/*
 * bit postion defination
 */
// SPI Control Register 1 Positions
#define SPI_CR1_CPHA           0
#define SPI_CR1_CPOL           1
#define SPI_CR1_MSTR            2
#define SPI_CR1_BR              3
#define SPI_CR1_SPE             6
#define SPI_CR1_LSBFIRST        7
#define SPI_CR1_SSI             8
#define SPI_CR1_SSM             9
#define SPI_CR1_RXONLY          10
#define SPI_CR1_DFF             11
#define SPI_CR1_CRCNEXT         12
#define SPI_CR1_CRCEN           13
#define SPI_CR1_BIDIOE          14
#define SPI_CR1_BIDIMODE        15



// Add these definitions to your header file (e.g., stm32f446xx_spi_driver.h)
// Or define them at the top of your C file if no header is used yet.
#define FLAG_RESET            RESET
#define FLAG_SET               SET


// Add these to a header file that is included by your driver
#define SPI1_PCLK_EN()    (RCC->APB2ENR |= (1 << 12)) // SPI1 clock is on APB2 bus
#define SPI2_PCLK_EN()    (RCC->APB1ENR |= (1 << 14)) // SPI2 clock is on APB1 bus
#define SPI3_PCLK_EN()    (RCC->APB1ENR |= (1 << 15)) // SPI3 clock is on APB1 bus
#define SPI4_PCLK_EN()    (RCC->APB2ENR |= (1 << 13)) // SPI4 clock is on APB2 bus
// Similarly, you will need SPIx_PCLK_DI() for the 'else' block in your function.
/*
 * Peripheral to Port Code Conversion Macro
 */


#define GPIOA_BASE            (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE            (AHB1PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE            (AHB1PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE            (AHB1PERIPH_BASE + 0x0C00UL)
#define GPIOE_BASE            (AHB1PERIPH_BASE + 0x1000UL)
#define GPIOF_BASE            (AHB1PERIPH_BASE + 0x1400UL)
#define GPIOG_BASE            (AHB1PERIPH_BASE + 0x1800UL)
#define GPIOH_BASE            (AHB1PERIPH_BASE + 0x1C00UL)
#define     __IO    volatile
#define GPIOA               ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB               ((GPIO_TypeDef *) GPIOB_BASE)
#define GPIOC               ((GPIO_TypeDef *) GPIOC_BASE)
#define GPIOD               ((GPIO_TypeDef *) GPIOD_BASE)
#define GPIOE               ((GPIO_TypeDef *) GPIOE_BASE)
#define GPIOF               ((GPIO_TypeDef *) GPIOF_BASE)
#define GPIOG               ((GPIO_TypeDef *) GPIOG_BASE)
#define GPIOH               ((GPIO_TypeDef *) GPIOH_BASE)

typedef enum
{
    FLAG_RESET = 0,
    FLAG_SET   = 1
} FlagStatus;

typedef struct
{
  __IO uint32_t MODER;    /*!< GPIO port mode register,               Address offset: 0x00      */
  __IO uint32_t OTYPER;   /*!< GPIO port output type register,        Address offset: 0x04      */
  __IO uint32_t OSPEEDR;  /*!< GPIO port output speed register,       Address offset: 0x08      */
  __IO uint32_t PUPDR;    /*!< GPIO port pull-up/pull-down register,  Address offset: 0x0C      */
  __IO uint32_t IDR;      /*!< GPIO port input data register,         Address offset: 0x10      */
  __IO uint32_t ODR;      /*!< GPIO port output data register,        Address offset: 0x14      */
  __IO uint32_t BSRR;     /*!< GPIO port bit set/reset register,      Address offset: 0x18      */
  __IO uint32_t LCKR;     /*!< GPIO port configuration lock register, Address offset: 0x1C      */
  __IO uint32_t AFR[2];   /*!< GPIO alternate function registers,     Address offset: 0x20-0x24 */
} GPIO_TypeDef;
// SPI Control Register 2 Positions
#define SPI_CR2_RXDMAEN         0
#define SPI_CR2_TXDMAEN         1
#define SPI_CR2_SSOE            2
#define SPI_CR2_FRF             4
#define SPI_CR2_ERRIE           5
#define SPI_CR2_RXNEIE          6
#define SPI_CR2_TXEIE           7

// SPI Status Register Positions
#define SPI_SR_RXNE             0
#define SPI_SR_TXE              1
#define SPI_SR_CHSIDE           2
#define SPI_SR_UDR              3
#define SPI_SR_CRCERR           4
#define SPI_SR_MODF             5
#define SPI_SR_OVR              6
#define SPI_SR_BSY              7
#define SPI_SR_FRE              8




// In stm32f446xx.h
// ... (previous definitions)

// Fix the incorrect register size (must be 32-bit)
#define __vo volatile
typedef struct
{
	__vo uint32_t CR1;       // Control Register 1
	__vo uint32_t CR2;       // Control Register 2
	__vo uint32_t SR;        // Status Register
	__vo uint32_t DR;        // Data Register
	__vo uint32_t CRCPR;     // CRC Polynomial Register
	__vo uint32_t RXCRCR;    // Rx CRC Register
	__vo uint32_t TXCRCR;    // Tx CRC Register
	__vo uint32_t I2SCFGR;   // I2S Configuration Register
	__vo uint32_t I2SPR;     // I2S Prescaler Register
} SPI_RegDef_t; // Renamed to PascalCase for convention

// Corrected Peripheral Base Addresses
#define APB2PERIPH_BASEADDR (APB2PERIPH_BASE) // Assuming APB2PERIPH_BASE is defined earlier
#define APB1PERIPH_BASEADDR (APB1PERIPH_BASE) // Assuming APB1PERIPH_BASE is defined earlier
// In stm32f446xx.h (Place this near your GPIO base address definitions)

/*
 * Peripheral to Port Code Conversion Macro (0=A, 1=B, 2=C, etc.)
 *
 * This macro takes the GPIO_TypeDef pointer (like GPIOA, GPIOB) and
 * returns the corresponding port code for clock enabling in RCC_AHB1ENR.
 */
#define GPIO_BASEADDR_TO_CODE(x) ( (x == GPIOA) ? 0 :\
                                   (x == GPIOB) ? 1 :\
                                   (x == GPIOC) ? 2 :\
                                   (x == GPIOD) ? 3 :\
                                   (x == GPIOE) ? 4 :\
                                   (x == GPIOF) ? 5 :\
                                   (x == GPIOG) ? 6 :\
                                   (x == GPIOH) ? 7 : 0 )

// NOTE: This relies on the GPIOA, GPIOB, etc. access macros being defined:
// #define GPIOA  ((GPIO_TypeDef *) GPIOA_BASE)
// #define GPIOB  ((GPIO_TypeDef *) GPIOB_BASE)
// ...
// Keep this section in stm32f446xx.h

//DEFINATION OF BASE ADDRESSS OF I2C


//peripherals for i2c

//I2C DEFINATION
#define I2C1             ((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2             ((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3             ((I2C_RegDef_t*)I2C3_BASEADDR)


//I2C CR1 MODE
#define I2C_CR1_PE       0
#define I2C_CR1_SMBUS    1
#define I2C_CR1_SMBTYPE  3
#define I2C_CR1_ENARP    4
#define I2C_CR1_ENPEC    5
#define I2C_CR1_ENGC     6
#define I2C_CR1_NOSTRETCH     7
#define I2C_CR1_START       8
#define I2C_CR1_STOP       9
#define I2C_CR1_ACK       10
#define I2C_CR1_POS       11
#define I2C_CR1_PEC       12
#define I2C_CR1_ALERT      13
//CLOCK ENABLE DISBALE MACROS OF I2C


#define I2C1_PCLK_EN() (RCC->APB2ENR |=(1<<21))
#define I2C2_PCLK_EN() (RCC->APB1ENR |=(1<<22))
#define I2C3_PCLK_EN() (RCC->APB1ENR |=(1<<23))

//BIT POSTION DEFINATION OF I2C
#define I2C_EV_TX_CMPLT     0
#define I2C_EV_STOP         1
#define I2C_EV_RX_CMPLT     2

/*
 * Generic macros
 */
#define ENABLE           1
#define DISABLE          0
#define SET              ENABLE
#define RESET            DISABLE
#define I2C_CR1_SWRST           15

#define SPI1_BASEADDR      (APB2PERIPH_BASEADDR + 0x3000UL)
#define SPI2_BASEADDR      (APB1PERIPH_BASEADDR + 0x3800UL)
#define SPI3_BASEADDR      (APB1PERIPH_BASEADDR + 0x3C00UL)
#define SPI4_BASEADDR      (APB2PERIPH_BASEADDR + 0x3400UL)

// Peripheral Access Macros
#define SPI1               ((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2               ((SPI_RegDef_t*)SPI2_BASEADDR)
#define SPI3               ((SPI_RegDef_t*)SPI3_BASEADDR)
#define SPI4               ((SPI_RegDef_t*)SPI4_BASEADDR)
// ... (rest of stm32f446xx.h)
#endif /* INC_STM32F446XX_H_ */
