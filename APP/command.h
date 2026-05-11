#ifndef __COMMAND_H__
#define __COMMAND_H__

#include "main.h"
#include <string.h>

#define COMMAND_HEADER       0xAA
#define COMMAND_MIN_LENGTH   12

uint8_t Command_Write(uint8_t *data, uint8_t length);
uint8_t Command_GetCommand(uint8_t *command);

#endif