/*
 * stm32f446xx_rcc_driver.c
 *
 *  Created on: Jan 5, 2026
 *      Author: shubh
 */


#include "stm32f446xx.h"


uint16_t AHB_PreScaler[8]={2,4,8,16,64,128,256,512};
uint16_t APB1_PreScalar[4]={2,4,8,16};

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


uint32_t RCC_GetPCLK2Value(void){

}
