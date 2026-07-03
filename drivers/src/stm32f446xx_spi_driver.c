/*
 * stm32f446xx_spi_driver.c
 *
 *  Created on: Dec 15, 2025
 *      Author: shubh
 */
/*
 * stm32f446xx_spi_driver.c
 *
 * Created on: Dec 5, 2025
 * Author: shubh
 */
#include "stm32f446_gpio_driver.h"
#include "stm32f446_spi_driver.h"

#include "stm32f446xx.h"
static void spi_txe_interrupt_handle();

static void spi_rxne_interrupt_handle();
static void spi_ovr_err_interrupt_handle();


// --- 1. Definition for SPI_Init ---
void SPI_Init(SPI_Handle_t *pSPIHandle){
    uint32_t tempreg = 0;
    // enable the peripheral clock
    SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

    // [omitted configuration code for brevity]
    tempreg |=pSPIHandle->SPIConfig.SPI_DeviceMode << 2;
    //2 configure the bus configration
    if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD){
    	//Bidi mode should be cleared
    	tempreg &=~(1<<15);
    }else if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUS_CONFIG_HD){
    	tempreg |=~(1<<15);
    }else if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUS_CONFIG_SIMPLEX_RXONLY){
    	//bidi mode should be cleared
    	tempreg &=~(1<<15);
    	//rxonly bit must be set
    	tempreg |=(1<<10);
    }
    //3 configure the spi serial clock speed (baud rate)
    tempreg |=pSPIHandle->SPIConfig.SPI_SclkSpeed<<1;
    //4 configure the dff
    tempreg |=pSPIHandle->SPIConfig.SPI_DFF<<11 ;
    //5 configure the cpol
    tempreg |=pSPIHandle->SPIConfig.SPI_CPOL<<1;
    //6 CONFIGURE THE CHPHA
    tempreg |=pSPIHandle->SPIConfig.SPI_CPHA<<0;
    // ... all other configuration ...

    pSPIHandle->pSPIx->CR1=tempreg;
}
// End of SPI_Init function
// ------------------------------------

// --- 2. Definition for SPI_GetFlagStatus ---
uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx,uint32_t FlagName)
{
    if(pSPIx->SR & FlagName){
        return FLAG_SET;
    }
    return FLAG_RESET;
}
// ---------------------------------------------

// --- 3. Definition for SPI_SendData ---
void SPI_SendData(SPI_RegDef_t *pSPIx,uint8_t *pTxBuffer,uint32_t Len){
    while(Len>0){
        // Wait until TXE is set
        while(SPI_GetFlagStatus(pSPIx,SPI_TXE_FLAG) == FLAG_RESET);
        // check the dff bit is CR1
        if(pSPIx->CR1 & (1<< SPI_CR1_DFF)){
            //16 BIT DFF
            pSPIx -> DR = *((uint16_t*)pTxBuffer);
            Len-=2;
            pTxBuffer += 2; // Correct way to increment pointer by 2 bytes
        }
        else
        {
            //8 bit dff
            pSPIx->DR = *pTxBuffer;
            Len--;
            pTxBuffer++;
        }
    }
}
// ------------------------------------

void SPI_SSIConfig(SPI_RegDef_t *pSPIx,uint8_t EnOrDi){
	if(EnorDi==ENABLE){
		pSPIx->CR1 |=(1<<SPI_CR1_SSI);
	}else{
		pSPIx->CR2 &=~(1<SPI_CR2_SSI);
	}
}
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx,uint8_t EnOrDi){
	if (EnOrDi == ENABLE) {
		pSPIx->CR2 |=(1<<SPI_CR2_SSOE);
	        } else  {
	        	pSPIx->CR2 &=~(1<<SPI_CR2_SSOE);


}}

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pTxBuffer,uint32_t Len){
	uint8_t state = pSPIHandle->TxState;
	if(state !=SPI_BUSY_IN_TX){
		pSPIHandle->pTxBuffer = pTxBuffer;
		pSPIHandle->TxLen =Len;
		pSPIHandle->TxState=SPI_BUSY_IN_TX;
		pSPIHandle->pSPIx->CR2 |=(1<< SPI_CR2_TXEIE);

}
	return state;
}
uint8_t SPI_ReceiveIT(SPI_Handle_t *pSPIHandle,uint8_t *pRxBuffer,uint32_t Len)
{
	uint8_t state = pSPIHandle->RxState;
	if(state !=SPI_BUSY_IN_RX){
		//1 save the tx buffer adress and len information in some global variables
		pSPIHandle->pRxBuffer = pRxBuffer;
		pSPIHandle->RxLen =Len;
		//2 mark the spi state as busy in trasmission so that no other code can take over same spi peripheral until trasnmission is over
		pSPIHandle->RxState=SPI_BUSY_IN_RX;
		//3 enable the txeie control bit to get interrupt whenever txe flag is set in set
		pSPIHandle->pSPIx->CR2 |=(1<< SPI_CR2_RXNEIE);

}
	return state;

}


	// Corrected function definition
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx,uint8_t EnorDi){
	if (EnorDi == ENABLE) {
		pSPIx->CR1 |=(1<<SPI_CR1_SPE);
	}
	else {
		pSPIx->CR1 &=~(1<<SPI_CR1_SPE);
	}



	/* Private helper functions prototypes */


}
void SPI_IRQHandling(SPI_Handle_t *pHandle){
	uint8_t temp1,temp2;
	//first we need to check where does interrupt happpend
	temp1=pHandle->pSPIx->SR  &(1<< SPI_SR_TXE);
	temp2=pHandle->pSPIx->CR2 &(1<< SPI_CR2_TXEIE);

	if(temp1 && temp2){
		//handle txe
		spi_txe_interrupt_handle(pHandle);

	}
	temp1=pHandle->pSPIx->SR & (1<<SPI_SR_RXNE);
	temp1=pHandle->pSPIx->CR2 & (1<<SPI_CR2_RXNEIE);
	if(temp1 && temp2){
		spi_rxne_interrupt_handle(pHandle);
	}

	//check for ovr flag
	temp1=pHandle->pSPIx->SR & (1<<SPI_SR_OVR);
	temp1=pHandle->pSPIx->CR2 & (1<<SPI_CR2_ERRIE);
	if(temp1 && temp2){
		spi_ovr_err_interrupt_handle(pHandle);

	}


}
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	if(pSPIHandle->pSPIx->CR1 & (1<< SPI_CR1_DFF)){
		pSPIHandle->pSPIx->DR = *((uint16_t*)pSPIHandle->pRxBuffer);
		pSPIHandle->RxLen--;
		pSPIHandle->RxLen--;
		(uint16_t*)(pSPIHandle->pRxBuffer+=2); // Correct way to increment pointer by 2 bytes
	 }else
	 {
		 *(pSPIHandle->pRxBuffer)=(uint8_t)pSPIHandle->pSPIx->DR;
		 pSPIHandle->RxLen--;
		 pSPIHandle->pRxBuffer++;
	 }
	if(! pSPIHandle->RxLen)
	{
		//txlen is zero
		SPI_CloseReception(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);
	}
}
static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	//check the dff bit in cr1
	if(pSPIHandle->pSPIx->CR1 & (1<< SPI_CR1_DFF)){
		//16 but dff
		//1 load the data in to the dr
		pSPIHandle->pSPIx->DR = *((uint16_t*)pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen--;
		pSPIHandle->TxLen--;
		(uint16_t*)(pSPIHandle->pTxBuffer+=2); // Correct way to increment pointer by 2 bytes
	 }else
	 {
		 pSPIHandle->pSPIx->DR = *pSPIHandle->pTxBuffer;
		 pSPIHandle->TxLen--;
		 pSPIHandle->pTxBuffer++;
	 }
	if(! pSPIHandle->TxLen)
	{
		//txlen is zero
		SPI_CloseTransmission(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_TX_CMPLT);
	}
}
static void spi_over_err_interrupt_handle(SPI_Handle_t *pSPIHandle){
	uint8_t temp;
	//1 clear the over flag
	if(pSPIHandle->TxState !=SPI_BUSY_IN_TX){
		temp =pSPIHandle->pSPIx->DR;
		temp =pSPIHandle->pSPIx->SR;
	}
	(void)temp;
	//2 inform the application
	SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_OVR_ERR);
}


void SPI_CloseTransmisson(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &=~( 1 << SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer =NULL;
	pSPIHandle->TxLen=0;
	pSPIHandle->TxState=SPI_READY;
}
void SPI_CloseReception(SPI_Handle_t *pSPIHandle){
	pSPIHandle->pSPIx->CR2 &=~( 1 << SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer =NULL;
	pSPIHandle->RxLen=0;
	pSPIHandle->RxState=SPI_READY;
}

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx){
	uint8_t temp;
	temp=pSPIx->DR;
	temp=pSPIx->SR;
	(void)temp;
}
__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEV){

}
