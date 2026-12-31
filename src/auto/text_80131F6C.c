// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern void dtor_80084580(void*);
void* fn_80131F6C(void* self, s16 flag) {
    if (self != NULL) {
        ((s32*)self)[0] = 0;
        ((s32*)self)[1] = 0;
        ((s32*)self)[2] = 0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
