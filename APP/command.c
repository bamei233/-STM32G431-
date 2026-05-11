#include "command.h"

#define BUFFER_SIZE 128

static uint8_t buffer[BUFFER_SIZE];
static uint8_t readIndex = 0;
static uint8_t writeIndex = 0;

static void Command_AddReadIndex(uint8_t length)
{
    readIndex += length;
    readIndex %= BUFFER_SIZE;
}

static uint8_t Command_Read(uint8_t i)
{
    uint8_t index = i % BUFFER_SIZE;
    return buffer[index];
}

static uint8_t Command_GetLength(void)
{
    return (writeIndex + BUFFER_SIZE - readIndex) % BUFFER_SIZE;
}

static uint8_t Command_GetRemain(void)
{
    return BUFFER_SIZE - Command_GetLength();
}

uint8_t Command_Write(uint8_t *data, uint8_t length)
{
    if (Command_GetRemain() < length)
    {
        return 0;
    }
    if (writeIndex + length < BUFFER_SIZE)
    {
        memcpy(buffer + writeIndex, data, length);
        writeIndex += length;
    }
    else
    {
        uint8_t firstLength = BUFFER_SIZE - writeIndex;
        memcpy(buffer + writeIndex, data, firstLength);
        memcpy(buffer, data + firstLength, length - firstLength);
        writeIndex = length - firstLength;
    }
    return length;
}

uint8_t Command_GetCommand(uint8_t *command)
{
    while (1)
    {
        if (Command_GetLength() < COMMAND_MIN_LENGTH)
        {
            return 0;
        }
        if (Command_Read(readIndex) != COMMAND_HEADER)
        {
            Command_AddReadIndex(1);
            continue;
        }
        uint8_t length = Command_Read(readIndex + 1);
        if (Command_GetLength() < length)
        {
            return 0;
        }
        uint8_t sum = 0;
        for (uint8_t i = 0; i < length - 1; i++)
        {
            sum += Command_Read(readIndex + i);
        }
        if (sum != Command_Read(readIndex + length - 1))
        {
            Command_AddReadIndex(1);
            continue;
        }
        for (uint8_t i = 0; i < length; i++)
        {
            command[i] = Command_Read(readIndex + i);
        }
        Command_AddReadIndex(length);
        return length;
    }
}