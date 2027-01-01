/*
 * File:   UART.c
 * Author: personal
 *
 * Created on February 18, 2026, 12:46 PM
 */


#include <xc.h>
#include "uart.h"


void init_uart()
{
    TRISC6 = 0;
    
    TRISC7 = 1;
    
    //TXSTA control register
    
    TXEN = 1; // transmit enable bit
    
    SYNC = 0; //asynchronous
    
    TX9 = 0; // parity excluded
    
    SENDB = 0;// disable break character
       
    BRGH = 1; // high speed
    
    //RCSTA control register  
   
    SPEN = 1;// serial port enabled
    
    RX9 = 0; // select 8-bit reception
    
    CREN = 1; // enables receiver
    
    //BAUDCON control register
    
    ABDOVF = 0; // Baud rate measurement disabled or completed
    
    BRG16 = 0;  // 8-bit baud rate
    
    WUE = 0;  // disable wakeup enable
    
    ABDEN = 0; // auto baud rate detect disable  
    
    SPBRG = 129; // setting the baud  rate as 9600
    
    TXIF = 0;
    
    RCIF = 0;
}

void uart_putchar(unsigned char ch)
{
    while(!TXIF);   // check if TXREG is empty or not 
    // waiting until TXIF is empty
    
    TXREG = ch;
}

unsigned char uart_getchar(void)
{
    while(!RCIF);  // wait until the data is loaded
    
    return RCREG; // after loading the data is in RCREG and sending it
}

void uart_puts(unsigned char *data)
{
    while(*data != '\0')
    {
        uart_putchar(*data);
        data++;
    }
}


