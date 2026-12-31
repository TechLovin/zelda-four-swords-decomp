// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void* lbl_8049F184[];
void* fn_800EB208(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* fn_8013F6F8(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_8049F184;
        fn_800EB208(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
