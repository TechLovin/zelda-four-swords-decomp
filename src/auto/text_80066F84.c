// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef void (*Destructor)(void* self, s16 shouldDelete);

void fn_80066F84(void* array, void* dtor, u32 size, u32 count) {
    u8* p;

    for (p = (u8*)array + size * count; count > 0; count--) {
        p -= size;
        ((Destructor)dtor)(p, -1);
    }
}
