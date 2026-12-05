/*
 * FlashLogger.cpp
 *
 *  Created on: Oct 24, 2026
 *      Author: josh wall
 */

/*
TODO:
- finish recovery function, eliminate recursion.
- define init()
- implement flashcursorstore functions
- implement crc32?
*/

#include "FlashLogger.hpp"

namespace
{
    int recoveryTries = 0;
}

LoggingStatus FlashLogger::init()
{
    // validate cursor, ram buffer, and flash state
    // if no issues
    initialized = true;
    loggingEnabled = true;
    return LoggingStatus::FLASH_LOGGER_READY;
}

LoggingStatus FlashLogger::appendBytes(const uint8_t *bytes, uint8_t chunkSize)
{
    if (!initialized || flashFaulted)
    {
        return LoggingStatus::FLASH_NOT_READY;
    }

    remainingBytes = RAM_LOG_SIZE - ramHead;

    if (!loggingEnabled)
    {
        if (cursor.isFlashFull())
        {
            return LoggingStatus::FLASH_FULL;
        }
        return LoggingStatus::LOGGING_DISABLED;
    }

    if (chunkSize > remainingBytes)
    {
        LoggingStatus result = flushBuffer();
        if (result != LoggingStatus::FLUSH_SUCCESS)
        {
            return result;
        }
    }

    memcpy(ramBuffer + ramHead, bytes, chunkSize);
    ramHead += chunkSize;

    return LoggingStatus::LOG_SUCCESS;
}

LoggingStatus FlashLogger::flushBuffer()
{
    uint16_t sector = cursor.getCursorSectorAddress();
    uint8_t index = cursor.getCursorSectorIndex();

    remainingBytes = RAM_LOG_SIZE - ramHead;

    if (index == 0)
    {
        MX66xxQSPI_EraseSector(sector);
    }

    memset(ramBuffer + ramHead, 0xFF, remainingBytes);

    MX66xxQSPI_WriteSector(ramBuffer, sector, index * RAM_LOG_SIZE, RAM_LOG_SIZE);
    MX66xxQSPI_ReadSector(readbackBuffer, sector, index * RAM_LOG_SIZE, RAM_LOG_SIZE);

    if (memcmp(ramBuffer, readbackBuffer, RAM_LOG_SIZE) != 0)
    {
        SOAR_PRINT("Flush failed at flash position: (%u, %u).\n", (unsigned int)sector, (unsigned int)index);
        LoggingStatus recoveryStatus = recoverFromFault();

        if (recoveryStatus == LoggingStatus::FAULT_UNRECOVERED)
        {
            return LoggingStatus::FLUSH_ERR;
        }
    }

    SOAR_PRINT("Flush succeeded at flash position: (%u, %u).\n", (unsigned int)sector, (unsigned int)index);

    if (!cursor.advanceCursor())
    {
        stopLogging();
        return LoggingStatus::FLASH_FULL;
    }

    ramHead = 0;
    return LoggingStatus::FLUSH_SUCCESS;
}

void FlashLogger::stopLogging()
{
    if (!loggingEnabled)
    {
        return;
    }

    flushBuffer();
    loggingEnabled = false;
    storeCursor();
}

LoggingStatus FlashLogger::recoverFromFault()
{
    if (recoveryTries++ == 3)
    {
        return LoggingStatus::FAULT_UNRECOVERED;
    }

    for (int i = 0; i < MAX_READBACK_ATTEMPTS; i++)
    {
        MX66xxQSPI_ReadSector(readbackBuffer, sector, index * RAM_LOG_SIZE, RAM_LOG_SIZE);

        if (memcmp(ramBuffer, readbackBuffer, RAM_LOG_SIZE) == 0)
        {
            return LoggingStatus::FAULT_RECOVERED;
        }
    }

    if (!cursor.advanceCursor())
    {
        stopLogging();
        return LoggingStatus::FLASH_FULL;
    }

    if (flushBuffer() == LoggingStatus::FLUSH_SUCCESS)
    {
        recoveryTries = 0;
        return LoggingStatus::FAULT_RECOVERED;
    }
}

bool FlashLogger::loadCursor()
{
    // FlashCursorStore function
}

bool FlashLogger::storeCursor()
{
    // FlashCursorStore function
}
