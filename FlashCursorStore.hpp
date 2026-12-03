/*
 * FlashCursorStore.hpp
 *
 *  Created on: Nov 7, 2026
 *      Author: Jacob Hailemariam
 */


 /*
 this file in short---->

 //1 Load() function


//2 Save(cursor) function

//3 Clear() function
 
 
 */

#ifndef FLASHLOGGINGMODULE_INC_FLASHCURSORSTORE_HPP_
#define FLASHLOGGINGMODULE_INC_FLASHCURSORSTORE_HPP_

#include <cstdint>           // gives us uint32_t (exactly 32 bits on every compiler)

#include "FlashCursor.hpp"
#include "LogConsts.hpp"



class FlashCursorStore {
public:
    FlashCursorStore();
    ~FlashCursorStore();
    
    FlashCursor Load();
    void Save(const FlashCursor& cursor);
    void Clear();

private:
    
};

#endif // FLASHLOGGINGMODULE_INC_FLASHCURSORSTORE_HPP_





