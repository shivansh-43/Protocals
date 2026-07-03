/*
 * stm32f446xx_i2c_driver.c
 *
 *  Created on: Dec 19, 2025
 *      Author: shubh
 */
#include "stm32f446xx.h"
#include "stm32f446xx_i2c_driver.h"


void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi) {
    if(EnOrDi == ENABLE) {
        pI2Cx->CR1 |= (1 << I2C_CR1_PE);
    } else {
        pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
    }
}
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi){
	if(EnorDi ==ENABLE){
		pI2Cx->CR1 |=(1<<I2C_CR1_PE);
	}else{
		pI2Cx->CR1 &=~(1 << 0);
	}
}
uint32_t RCC_GetPLLOutputClock(){
	return;
}
uint16_t AHB_PreScaler[8]={2,4,8,16,64,128,256,512};
uint16_t APB1_PreScalar[4]={2,4,8,16};
static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx);

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx){
	pI2Cx->CR1 |=(1 << I2C_CR1_START);
}

static void I2C_ExecuteAddressPhase(I2C_RegDef_t *pI2Cx,uint8_t SlaveAddr){
	SlaveAddr=SlaveAddr << 1;
	SlaveAddr&= ~(1);//slave address is read and write bite
	pI2Cx->DR=SlaveAddr;
}
// Top of the file (Prototype)
// 1. Fixed Declaration (Added the * pointer)


/* --- Implementation Section --- */
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle) {
    uint32_t dummy_read;

    // Check if the device is in Master Mode
    if (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL)) {

        if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX) {
            if (pI2CHandle->RxSize == 1) {
                // For a 1-byte reception, ACK must be disabled before clearing ADDR
                I2C_ManageAcking(pI2CHandle->pI2Cx, DISABLE);

                // Clear ADDR flag: Read SR1 then SR2
                dummy_read = pI2CHandle->pI2Cx->SR1;
                dummy_read = pI2CHandle->pI2Cx->SR2;
                (void)dummy_read;
            } else {
                // More than 1 byte remaining
                dummy_read = pI2CHandle->pI2Cx->SR1;
                dummy_read = pI2CHandle->pI2Cx->SR2;
                (void)dummy_read;
            }
        } else {
            // Master is in TX Mode
            dummy_read = pI2CHandle->pI2Cx->SR1;
            dummy_read = pI2CHandle->pI2Cx->SR2;
            (void)dummy_read;
        } // <--- Added closing brace for TX/RX check

    } else {
        // Device is in Slave Mode
        dummy_read = pI2CHandle->pI2Cx->SR1;
        dummy_read = pI2CHandle->pI2Cx->SR2;
        (void)dummy_read;
    }
} // <--- Added closing brace for the whole function
static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx) {
    pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}
uint32_t RCC_GetPCLK1Value(void){
	uint32_t pclk1,SystemClk;
	uint8_t clksrc,temp,ahbp,apb1p;
	clksrc=((RCC->CFGR>>2) & 0x3);
	if(clksrc==0){
		SystemClk=16000000;
	}else if (clksrc==1){
		SystemClk=8000000;
	}else if (clksrc==2){
		SystemClk=RCC_GetPLLOutputClock();
	}
	temp=((RCC->CFGR>>10) & 0x7);
	if(temp<4){
		apb1p=1;
	}
	else{
		ahbp=APB1_PreScalar[temp-4];
	}
	pclk1=(SystemClk/ahbp)/apb1p;
	return pclk1;
}

static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx,uint8_t SlaveAddr){
	SlaveAddr=SlaveAddr<<1;
	SlaveAddr&=~(1);
	pI2Cx->DR=SlaveAddr;
}

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr){
	//1 genrate the start conditon
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);
	//2 conform that start genration is completed by checking sb flag in the sr1
	// until sb is cleared scl will be strected (pull to low )

	while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_SB_FLAG));
	//3 send the adress of the slave with r/nw bit set to R (1) (total 8 bit)
	I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,SlaveAddr);
	//4 wait until adress phase is completed by checking the addr flag in teh sr1
	while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_ADDR));
	if(Len==1){
		//disable acking
		I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_DISABLE);
		//clear the addr flag
		I2C_ClearADDRFlag(pI2CHandle);
		//wait until rxne become 1
		while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_RXNE));
		//GENRATE STOP CONDITON
		if(Sr==I2C_NO_SR)
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		//read data register
		*pRxBuffer=pI2CHandle->pI2Cx->DR;

	}
	if (Len>1){
		//clear the addr flag
		I2C_ClearADDRFlag(pI2CHandle);


		//read the data until len become zero
		for(uint32_t i=Len;i>0;i--){
			while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_RXNE));
			if(i==2)//if last 2 bytes are remaining
			{
				//disable until rxne becomes 1
				I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_DISABLE);
				if(Sr==I2C_NO_SR)
							I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

				//genrate stop condition
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

			}
			*pRxBuffer=pI2CHandle->pI2Cx->DR;
			pRxBuffer++;
		}
		if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE){
			I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_ENABLE);
		}

	}


}
void I2C_Init(I2C_Handle_t *pI2CHandle){

	uint32_t tempreg=0;
	//enabling the clock
	I2C_PeriClockControl(pI2CHandle->pI2Cx,ENABLE);
	//ACK control bit
	tempreg |= (pI2CHandle->I2C_Config.I2C_ACKControl<<10);
	pI2CHandle->pI2Cx->CR1=tempreg;
	//configure the frequecney field of cr2
	tempreg=0;
	uint8_t trise;
	tempreg=RCC_GetPCLK1Value()/1000000U;
	pI2CHandle->pI2Cx->CR2=(tempreg & 0x3F);
	//program the device own address
	tempreg = (pI2CHandle->I2C_Config.I2C_DeviceAddress<<1);
	pI2CHandle->pI2Cx->OAR1=tempreg;
	//CCR calculation
	uint16_t ccr_value=0;
	tempreg=0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <=I2C_SCL_SPEED_SM){
		//MODE is standard mode
		ccr_value =RCC_GetPCLK1Value() /(2 *pI2CHandle->I2C_Config.I2C_SCLSpeed);
		tempreg |=(ccr_value & 0xFFF);
	}else{
		//mode is fast mode
		tempreg |=(1<<15);
		tempreg |=(pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14 );
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle== I2C_FM_DUTY_2){
			ccr_value =RCC_GetPCLK1Value() /(3 *pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		else {
			ccr_value =RCC_GetPCLK1Value() /(25 *pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		tempreg |=(ccr_value & 0xFFF);
	}
	pI2CHandle->pI2Cx->CCR =tempreg;

	if(pI2CHandle->I2C_Config.I2C_SCLSpeed<=I2C_SCL_SPEED_SM){

		tempreg =(RCC_GetPCLK1Value() /1000000U) +1;
	}
	else{
		tempreg=((RCC_GetPCLK1Value()*300)/1000000000000U)+1;
	}
	pI2CHandle->pI2Cx->TRISE =(tempreg & 0x3F);
}

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx,uint32_t FlagName)
{
    if(pI2Cx->SR1 & FlagName){
        return FLAG_SET;
    }
    return FLAG_RESET;
}
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,uint8_t *pTxbuffer,uint32_t Len,uint8_t SlaveAddr,uint8_t Sr ){
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);
	//note until SB is cleared SCL will be strerched(pulled to low)
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));
	//3 send the address of the slave with r/nw bit set to w(0) (total 8 bits)
	I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx,SlaveAddr);
	//4confirm that adress phase is completed by checking the addr flag in teh sr1
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));
	//5 clear the addr falg accrding to its software sequence
	// not untill addr is clear SCL will be stretched (pulled to low)
	I2C_ClearADDRFlag(pI2CHandle);
	//6 send the data untile len become zero
	while(Len>0){
		while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
		pI2CHandle->pI2Cx->DR=*pTxbuffer;
		pTxbuffer++;
		Len--;
	}
	//7  when len becomes zero wait for txe =1 and btf =1 before genrating the stop conditon
	//not txe=1 btf=1 means that both sr and dr are empty and next transmission should begin
	// when btf=1 scl will be streched (pulled to low)
	while (! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
	while (! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_BTF));
	//8 genrate stop conditon and master need not to wait for the completion of stop condition
	//note genrating stop automatically clears the BTF
	if(Sr==I2C_NO_SR){
	I2C_GenerateStopCondition(pI2CHandle->pI2Cx);}
}


uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxbuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr){
	uint8_t busystate = pI2CHandle->TxRxState;
	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pTxBuffer = pTxbuffer;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);


		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);

	}

	return busystate;
}
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr){

}

void  I2C_IRQPrioityConfig(uint8_t IRQNumber,uint8_t IRQPriority){

}
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi){

}
// IRQ Configuration and ISR handling


void I2C_ManageAcking(I2C_RegDef_t *pI2Cx,uint8_t EnorDi){
	if(EnorDi ==I2C_ACK_ENABLE){
		pI2Cx->CR1 |=(1<<I2C_CR1_ACK);

	}else{
		pI2Cx->CR1 &=~(1<<I2C_CR1_ACK);

	}

}

void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx,uint8_t data){
	pI2Cx->DR=data;


}
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx){
	return (uint8_t) pI2Cx->DR;

}

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle){
	//interrupt handling for both master and slave mode of a device
	uint32_t temp1,temp2,temp3;
	temp1 =pI2CHandle->pI2Cx->CR2 & (1<<I2C_CR2_ITEVTEN);
	temp2 =pI2CHandle->pI2Cx->CR2 & (1<<I2C_CR2_ITBUFEN);
	temp3 =pI2CHandle->pI2Cx->SR1 & (1<<I2C_SR1_SB);


	//1 HANDLE FOR INterrupt genrated by SB event
	//note SB flag is only application in master mode
	if(temp1 && temp3){

		// The interrupt is genrated because of sb event
		//the block will not be executed in slave mode becuase for slave sb is always zero
		//in this block lets executed the address phae
		if(pI2CHandle->TxRxState  ==I2C_BUSY_IN_TX){
			I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);
		}
		else if (pI2CHandle->TxRxState==I2C_BUSY_IN_RX){
			I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);

		}
	}
	temp3 =pI2CHandle->pI2Cx->SR1 & (1<<I2C_SR1_ADDR);
	//2 handle for interrupt genrated by addr event
	//note when master mode :adress is sent
	// when slave mode : address matched with own address
	if(temp1 && temp3){
		I2C_ClearADDRFlag(pI2CHandle);
		//ADDR flag is set
	}
	temp3 =pI2CHandle->pI2Cx->SR1 & (1<<I2C_SR1_BTF);
	//3 handle for interrupt genrated by BTF(byte transfer finished) event
	if(temp1 && temp3){
		if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX){
		// TXE MUST BE SET
		if(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE)){
			//BTF,TXE=1
			if(pI2CHandle->TxLen==0){
			//1.Genrate the stop condition
			if(pI2CHandle->Sr==I2C_DISABLE_SR){
				I2C_GenrateStopCondition(pI2CHandle->pI2Cx);
			}
			//2 reset all the member elements of the handle streucutre
			I2C_CloseSendData();


			I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_TX_CMPLT);
			}

		}

	}else if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX){

	}



		}
	temp3 =pI2CHandle->pI2Cx->SR1 & (1<<I2C_SR1_STOPF);
	//4 handle for interrupt genraated by stopf event
	//note stop detection flagg is applicale only slave mode for master this flag with
	if(temp1 && temp3){
		pI2CHandle->pI2Cx->CR1 |= 0x000;
		//notify the appication stop is detectted
		I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_STOP);
		}
	temp3 =pI2CHandle->pI2Cx->SR1 & (1<<I2C_SR1_TXE);
	//5 handle for interrupt genrated by txe event
	if(temp1 && temp2 && temp3){
		if(pI2CHandle->pI2Cx->SR2 & (1<<I2C_SR2_MSL)){
			//txe flag is set
			// We have to do the data transmissio
			if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX){
				if(pI2CHandle->TxLen >0){
					//1load the data into dr
					pI2CHandle->pI2Cx->DR=*(pI2CHandle->pTxBuffer);
					// 2 decrement the txlen
					pI2CHandle->TxLen--;
					//3 increment the buffer address
					pI2CHandle->pTxBuffer++;
			}else{
				//SLAVE
				if(pI2CHandle->pI2Cx->SR2 &(1<<I2C_SR2_TRA)){
					I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_DATA_REQ);
				}
			}

		}

		}
	temp3 =pI2CHandle->pI2Cx->SR1 & (1<<I2C_SR1_RXNE);

	//6 handle for interuupt genrated by rxne event
	if(temp1 && temp2 && temp3){
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX){
						if(pI2CHandle->RxSize ==1){

						}

						if(pI2CHandle->RxSize>1){

						}
							//1load the data into dr
							pI2CHandle->pI2Cx->DR=*(pI2CHandle->pTxBuffer);
							// 2 decrement the txlen
							pI2CHandle->TxLen--;
							//3 increment the buffer address
							pI2CHandle->pTxBuffer++;
					}

				}

				}else{
					//slave
					if(pI2CHandle->pI2Cx->SR2 &(1<<I2C_SR2_TRA)){
										I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_DATA_RCV);


				}

	}



void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle){
	uint32_t temp1,temp2;
	temp2 =(pI2CHandle->pI2Cx->CR2)&(1<<I2C_CR2_ITERREN);
	temp1=(pI2CHandle->pI2Cx->SR2)&(1<<I2C_SR1_BERR);
	if(temp1 && temp2){
		// this is bus error
		//IMPLEMENTR THE CODE TO CLEAR THE BUSS ERROR FLAG
		pI2CHandle->pI2Cx->SR1 &=~(1<<I2C_SR1_BERR);
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_BERR);
	}
		temp1=(pI2CHandle->pI2Cx->SR1)& (1<<I2C_SR1_ARLO);
		if(temp1 && temp2){
			// THIS is arbitration lost error
			//implement the code to cleae the arbitrationlost error flag
			pI2CHandle->pI2Cx->SR1 &=~(1<<I2C_SR1_ARLO);
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_ARLO);
		}
		temp1=(pI2CHandle->pI2Cx->SR1)& (1<<I2C_SR1_AF);
				if(temp1 && temp2){
					// THIS is arbitration lost error
					//implement the code to cleae the arbitrationlost error flag
					pI2CHandle->pI2Cx->SR1 &=~(1<<I2C_SR1_AF);
					I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_AF);
				}
	}
}



