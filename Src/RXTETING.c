/*
 * RXTETING.C
 *
 *  Created on: Dec 24, 2025
 *      Author: shubh
 */

#include<stdio.h>
#include<string.h>
#include"stm32f446xx.h"
#include "stm32f446xx_i2c_driver.h"
#include "stm32f446_gpio_driver.h"
extern void initialise_monitor_handles();
#define SLAVE_ADDR 0x68

void delay(void){
	for(uint32_t i=0;i<500000/2;i++);
}

I2C_Handle_t I2C1Handle;
uint8_t rcv_buf[32];

#define SLAVE_ADDR 0x68

//SOME DATA

uint8_t somedata[]="we aree india";



//slave adress to be defined by chaptgpt



void I2C1_Inits(void){
	I2C1Handle.pI2Cx=I2C1;
	I2C1Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
	I2C1Handle.I2C_Config.I2C_DeviceAddress = 0x61;
	I2C1Handle.I2C_Config.I2C_FMDutyCycle=I2C_FM_DUTY_2;
	I2C1Handle.I2C_Config.I2C_SCLSpeed=I2C_SCL_SPEED_SM;
	I2C_Init(&I2C1Handle);
}

// In ../Src/006spi.c

// ... (after including headers and defining structures)



// Declare the handle globally so other functions can access the configuration

//SPI_Handle_t SPI2handle; // <--- FIX: This resolves the 'SPI2handle' undeclared error

// (If you want it restricted to this file, use 'static SPI_Handle_t SPI2handle;')

//pb6->scl,pb9->sda

void GPIO_ButtonInit(void){

GPIO_Handle_t GPIOBtn;

GPIOBtn.pGPIOx =GPIOA;

GPIOBtn.GPIO_PinConfig.GPIO_PinNumber =GPIO_PIN_NO_0;

GPIOBtn.GPIO_PinConfig.GPIO_PinMode =GPIO_MODE_IN;

GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed =GPIO_SPEED_FAST;

GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl =GPIO_NO_PUPD;



GPIO_Init(&GPIOBtn);

GPIO_Handle_t GpioLed;

//this is led gpio configuration

GpioLed.pGPIOx=GPIOD;

GpioLed.GPIO_PinConfig.GPIO_PinNumber =GPIO_PIN_NO_0;

GpioLed.GPIO_PinConfig.GPIO_PinMode =GPIO_MODE_IN;

GpioLed.GPIO_PinConfig.GPIO_PinSpeed =GPIO_SPEED_FAST;

GpioLed.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_OD;

GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl =GPIO_NO_PUPD;



GPIO_PeriClockControl(GPIOA,ENABLE);

GPIO_Init(&GpioLed);



}

void I2C1_GPIOInits(void)

{

GPIO_Handle_t I2CPins;

I2CPins.pGPIOx= GPIOB;

I2CPins.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_ALTFN;

I2CPins.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_OD;

I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU;

I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode =4;

I2CPins.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_FAST;



// scl:

I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;

GPIO_Init(&I2CPins);

//sda

I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_9;

GPIO_Init(&I2CPins);

}

int main(void){
    uint8_t commandcode;
    uint8_t len;

    initialse_monitor_handles();

    // Fix: Added 'n' to the escape sequence
    printf("application is running \n");

    // I2C pins inits
    I2C1_GPIOInits();

    // I2C peripheral configuration
    I2C1_Inits();

    // Enable I2C clock
    I2C_PeripheralControl(I2C1, ENABLE);

    // ACK bit is made enable
    I2C_ManageAcking(I2C1, I2C_ACK_ENABLE);

    // Ensure 'somedata' and 'I2C1Handle' are defined globally or above this
    I2C_MasterSendData(&I2C1Handle, somedata, strlen((char*)somedata), SLAVE_ADDR);

    while(1){
        while(! GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0));
        delay(); // Ensure delay() is defined elsewhere

        commandcode = 0x51;
        I2C_MasterSendData(&I2C1Handle, &commandcode, 1, SLAVE_ADDR);
        I2C_MasterReceiveData(&I2C1Handle, &len, 1, SLAVE_ADDR);

        commandcode = 0x52;
        I2C_MasterSendData(&I2C1Handle, &commandcode, 1, SLAVE_ADDR);

        // Ensure rcv_buf is defined and large enough
        I2C_MasterReceiveData(&I2C1Handle, rcv_buf, len, SLAVE_ADDR);

        rcv_buf[len] = '\0'; // Fix: Array index should be [len], not [len+1]
        printf("data :%s\n", rcv_buf);
    }
    return 0;
}



