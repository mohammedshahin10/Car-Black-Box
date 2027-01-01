/* 
 * File:   uart.h
 * Author: personal
 *
 * Created on March 17, 2026, 2:30 PM
 */

#ifndef UART_H
#define	UART_H


void init_uart();

void uart_putchar(unsigned char ch);

unsigned char uart_getchar(void);

void uart_puts(unsigned char *data);

#endif	/* UART_H */

