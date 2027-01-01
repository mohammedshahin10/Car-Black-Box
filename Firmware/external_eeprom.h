/* 
 * File:   external_eeprom.h
 * Author: personal
 *
 * Created on March 16, 2026, 2:36 PM
 */

#ifndef EXTERNAL_EEPROM_H
#define	EXTERNAL_EEPROM_H


#define SLAVE_READ		0xA1
#define SLAVE_WRITE		0xA0




void write_AT24C04(unsigned char address1,  unsigned char data);  //write_AT24C04
unsigned char read_AT24C04(unsigned char address1);  // read_AT24C04



#endif	/* EXTERNAL_EEPROM_H */

