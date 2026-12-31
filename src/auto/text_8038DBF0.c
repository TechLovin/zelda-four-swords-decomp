// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 lbl_804AF32C[];
void dtor_80084580(void* ptr);
void* fn_8038DBF0(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804AF32C;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
