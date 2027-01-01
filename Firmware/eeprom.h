/* 
 * File:   eeprom.h
 * Author: personal
 *
 * Created on March 14, 2026, 11:48 AM
 */

#ifndef EEPROM_H
#define	EEPROM_H


#include<xc.h>

void write_internal_eeprom(unsigned char address, unsigned char data); 
unsigned char read_internal_eeprom(unsigned char address);

#endif	/* EEPROM_H */

