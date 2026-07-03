/*
 * stm32f446xx_gpio_driver.c
 *
 *  Created on: Dec 15, 2025
 *      Author: shubh
 */

/*
 * stm32f446xx_gpio_driver.c
 *
 * Created on: Oct 31, 2025
 * Author: shubh
 */



#include "stm32f446_gpio_driver.h"
#include "stm32f446xx.h"



/*********************************************************************
 * @fn      - GPIO_PeriClockControl
 *
 * @brief   - Enables or disables the peripheral clock for the given GPIO port
 *
 * @param[in]   - Base address of the GPIO peripheral
 * @param[in]   - ENABLE or DISABLE macro
 *
 * @return  - none
 *
 * @Note    - The clock enable/disable macros (like GPIOA_PCLK_EN) are defined in the header.
 ********************************************************************/
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi) {
    if (EnorDi == ENABLE) {
        if (pGPIOx == GPIOA) {
            GPIOA_PCLK_EN();
        } else if (pGPIOx == GPIOB) {
            GPIOB_PCLK_EN();
        } else if (pGPIOx == GPIOC) {
            GPIOC_PCLK_EN();
        } else if (pGPIOx == GPIOD) {
            GPIOD_PCLK_EN();
        } else if (pGPIOx == GPIOE) {
            GPIOE_PCLK_EN();
        }
        // Add other ports (GPIOF, GPIOG, GPIOH) if needed for STM32F446xx
    } else {
        if (pGPIOx == GPIOA) {
            GPIOA_PCLK_DI();
        } else if (pGPIOx == GPIOB) {
            GPIOB_PCLK_DI();
        } else if (pGPIOx == GPIOC) {
            GPIOC_PCLK_DI();
        } else if (pGPIOx == GPIOD) {
            GPIOD_PCLK_DI();
        } else if (pGPIOx == GPIOE) {
            GPIOE_PCLK_DI();
        }
    }
}

/*********************************************************************
 * @fn      - GPIO_Init
 *
 * @brief   - Initializes the GPIO pin with the settings provided in the handle
 *
 * @param[in]   - GPIO Handle structure
 *
 * @return  - none
 *
 * @Note    - none
 ********************************************************************/
void GPIO_Init(GPIO_Handle_t *pGPIOHandle) {
    uint32_t temp = 0;
    GPIO_PeriClockControl(pGPIOHandle->pGPIOx,ENABLE);
    uint8_t pinNumber = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;

    // 1. Configure the mode of the GPIO pin
    if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG) {
          // Non-interrupt modes (Input, Output, Alt. Function, Analog)
          temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pinNumber));
          // Clear the two bits for the pin number and then set the new mode
          pGPIOHandle->pGPIOx->MODER &= ~(0x3 << (2 * pinNumber));
          pGPIOHandle->pGPIOx->MODER |= temp;

      }
    else {
        // Interrupt modes (Falling/Rising edge, etc.) - To be implemented in IRQ section
    	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT ){
    		EXTI->FTSR |=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    		EXTI->RTSR &=~(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

    	}else if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT){
    		EXTI->RTSR |= (1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

    	    		//1. Configure the FTSR
    	    EXTI->FTSR &= ~(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    		//1. Configure the RTSR
    	}

    	else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT){
    		//1.Configure both FTSR AND RT }
    		EXTI->FTSR |= (1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

    	    //1. Configure the FTSR
    	    EXTI->RTSR |= (1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

    }
    	uint8_t temp1=pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/4;
        uint8_t temp2=pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%4;
        uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);
        SYSCFG_PCLK_EN();
        SYSCFG->EXTICR[temp1] = portcode <<(temp2 *4);
        EXTI->IMR= 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;

    }
    // 2. Configure the speed
    temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed=(0x3 <<2*PinNumber));
    pGPIOHandle->pGPIOx->OSPEEDR &=~(0x3 <<(2*pinNumber));
    pGPIOHandle->pGPIOx->OSPEEDR |= temp;
    // 3. Configure the Pull-up Pull-down settings
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (2 * pinNumber));
    pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 << (2 * pinNumber)); // Correctly clear 2 bits
    pGPIOHandle->pGPIOx->PUPDR |= temp;

    // 4. Configure the Output Type
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << pinNumber);
    pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 << pinNumber);
    pGPIOHandle->pGPIOx->OTYPER |= temp;

    // 5. Configure the Alternate Functionality
    if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN) {
        uint8_t regIndex, bitPosition;

        regIndex = pinNumber / 8; // AFR[0] or AFR[1]
        bitPosition = pinNumber % 8; // Bit position within the register

        pGPIOHandle->pGPIOx->AFR[regIndex] &= ~(0xF << (4 * bitPosition)); // Clear 4 bits
        pGPIOHandle->pGPIOx->AFR[regIndex] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * bitPosition));
    }
}

/*********************************************************************
 * @fn      - GPIO_DeInit
 *
 * @brief   - Resets the GPIO port to its default state
 *
 * @param[in]   - Base address of the GPIO peripheral
 *
 * @return  - none
 *
 * @Note    - Uses the Reset Control macros defined in the header.
 ********************************************************************/
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx) {
    if (pGPIOx == GPIOA) {
        GPIOA_REG_RESET();
    } else if (pGPIOx == GPIOB) {
        GPIOB_REG_RESET();
    } else if (pGPIOx == GPIOC) {
        GPIOC_REG_RESET();
    } else if (pGPIOx == GPIOD) {
        GPIOD_REG_RESET();
    } else if (pGPIOx == GPIOE) {
        GPIOE_REG_RESET();
    }
    // Add other ports (GPIOF, GPIOG, GPIOH) if needed for STM32F446xx
}

/*********************************************************************
 * @fn      - GPIO_ReadFromInputPin
 *
 * @brief   - Reads the value from a specific input pin
 *
 * @param[in]   - Base address of the GPIO peripheral
 * @param[in]   - Pin number to read
 *
 * @return  - 0 or 1 (GPIO_PIN_RESET or GPIO_PIN_SET)
 *
 * @Note    - none
 ********************************************************************/
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber) {
    // Read the IDR register, shift the PinNumber bit to position 0, and mask other bits
    uint8_t value = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
    return value;
}

/*********************************************************************
 * @fn      - GPIO_ReadFromInputPort
 *
 * @brief   - Reads the entire 16-bit value from the input port
 *
 * @param[in]   - Base address of the GPIO peripheral
 *
 * @return  - 16-bit value of the entire port
 *
 * @Note    - none
 ********************************************************************/
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx) {
    uint16_t value = (uint16_t)pGPIOx->IDR;
    return value;
}

/*********************************************************************
 * @fn      - GPIO_WriteFromOutputPin
 *
 * @brief   - Writes the specified value (SET/RESET) to an output pin
 *
 * @param[in]   - Base address of the GPIO peripheral
 * @param[in]   - Pin number to write to
 * @param[in]   - Value to write (GPIO_PIN_SET or GPIO_PIN_RESET)
 *
 * @return  - none
 *
 * @Note    - none
 ********************************************************************/
void GPIO_WriteFromOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value) {
    if (Value == GPIO_PIN_SET) {
        // Use ODR register to set the pin
        pGPIOx->ODR |= (1 << PinNumber);
    } else {
        // Use ODR register to reset the pin
        pGPIOx->ODR &= ~(1 << PinNumber);
    }
}

/*********************************************************************
 * @fn      - GPIO_WriteFromOutputPort
 *
 * @brief   - Writes the entire 16-bit value to the output port
 *
 * @param[in]   - Base address of the GPIO peripheral
 * @param[in]   - 16-bit value to write to the entire port
 *
 * @return  - none
 *
 * @Note    - This function signature has been corrected to only take the 16-bit Value.
 ********************************************************************/
void GPIO_WriteFromOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value) {
    pGPIOx->ODR = Value;
}

/*********************************************************************
 * @fn      - GPIO_ToggleOutputPin
 *
 * @brief   - Toggles the state of an output pin
 *
 * @param[in]   - Base address of the GPIO peripheral
 * @param[in]   - Pin number to toggle
 *
 * @return  - none
 *
 * @Note    - The function signature was corrected to take PinNumber instead of Value.
 ********************************************************************/
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber) {
    // XOR the ODR register with the bit corresponding to the PinNumber
	pGPIOx->ODR ^= (1 << PinNumber);
}

// Below functions are only prototypes in this file, the body is empty or for future IRQ implementation
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi) {
    // Implementation for IRQ configuration (NVIC side)
	 if(EnorDi ==ENABLE)
	 {
		 if(IRQNumber <=31)
		 {
			 //program ISER0 register
			 *NVIC_ISER0 |= (1<< IRQNumber);

		 }else if (IRQNumber > 31 && IRQNumber < 64){
			 *NVIC_ISER1 |= (1<< (IRQNumber % 32));
			 //program ISER1 register

		 }else if(IRQNumber >=64  && IRQNumber < 96){
			 *NVIC_ISER3 |=(1 << (IRQNumber %64));
			 //program ISER2 register
		 }
	 }else
	 {
		 if(IRQNumber <= 31){
			 //program ICER0 register
			 *NVIC_ICER0 |= (1<< IRQNumber);
		 }else if (IRQNumber > 31 && IRQNumber <64 )
		 {
			 //program ICER1 register
			 *NVIC_ICER0 |= (1<< IRQNumber %32);
		 }else if (IRQNumber >=64 && IRQNumber < 96)
		 {
			 *NVIC_ICER0 |= (1<< IRQNumber%64);
		 }
	 }
}
void GPIO_IRQPrioityConfig(uint8_t IRQNumber,uint8_t IRQPriority){
	uint8_t iprx =IRQNumber/4;
	uint8_t iprx_section =IRQNumber%4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED );
	*(NVIC_PR_BASE_ADDR +(iprx*4)) |= (IRQPriority <<shift_amount );
}
void GPIO_IRQHandling(uint8_t PinNumber) {
    // clear the exti pr register corresponding to the pin number
	if (EXTI->PR & (1 << PinNumber)){
		EXTI->PR |=(1<<PinNumber);
	}
}

