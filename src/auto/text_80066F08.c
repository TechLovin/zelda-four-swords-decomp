// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define ARRAY_HEADER_SIZE 16

typedef void (*Destructor)(void* object, s32 flag);

void fn_800845A4(void* ptr); /* operator delete[] */

void fn_80066F08(void* block, Destructor destructor) {
    if (block != NULL) {
        if (destructor != NULL) {
            u32 i;
            u32 objects;
            u32 objectSize;
            char* current;

            objectSize = *(u32*)((char*)block - ARRAY_HEADER_SIZE);
            objects = ((u32*)((char*)block - ARRAY_HEADER_SIZE))[1];
            current = (char*)block + objectSize * objects;

            for (i = 0; i < objects; i++) {
                current -= objectSize;
                destructor(current, -1);
            }
        }
        fn_800845A4((char*)block - ARRAY_HEADER_SIZE);
    }
}
