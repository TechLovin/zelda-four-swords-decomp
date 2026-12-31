// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void* lbl_804AF6E4[];
void* dtor_800788C0(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* fn_803986A0(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_804AF6E4;
        dtor_800788C0(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
