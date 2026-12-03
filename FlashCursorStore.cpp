/*
 * FlashCursorStore.cpp
 *
 * Created on: Nov 7, 2026
 *      Author: Jacob Hailemariam
 *
 *
*/
#include "LogConsts.hpp"
#include "FlashCursor.hpp"
#include "FlashCursorStore.hpp"
#include "mx66xx_qspi.hpp"

LogFlashCursorStore::LogFlashCursorStore() {   
}

FlashCursor LogFlashCursorStore::Load() {
    FlashCursor cursor;
    uint8_t buffer[sizeof(FlashCursor)];
    // Read the cursor data from the flash memory to be implemented
    
    //assuming the buffer is filled
    memcpy(&cursor, buffer, sizeof(FlashCursor));
    return cursor;
}
uint32_t computeChecksum(const FlashCursor& cursor) {
    
}


void LogFlashCursorStore::Save(const FlashCursor& cursor) {
    uint8_t buffer[sizeof(FlashCursor)];
    
    // Write the cursor data to the flash memory to be implemented
    uint32_t checksum = computeChecksum(cursor);
    cursor.setChecksum(checksum);
    memcpy(buffer, &cursor, sizeof(FlashCursor));
    // Write the buffer to the flash memory

}

void LogFlashCursorStore::Clear() {
    // Clear the cursor data in the flash memory to be implemented
}
