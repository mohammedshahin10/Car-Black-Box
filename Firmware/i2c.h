/* 
 * File:   i2c.h
 * Author: personal
 *
 * Created on March 14, 2026, 11:59 AM
 */

#ifndef I2C_H
#define	I2C_H


void init_i2c(void);
void i2c_start(void);
void i2c_rep_start(void);
void i2c_stop(void);
void i2c_write(unsigned char data);
unsigned char i2c_read(void);

#endif	/* I2C_H */

