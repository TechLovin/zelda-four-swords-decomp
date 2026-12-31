// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void* lbl_804AA800[];
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* fn_802F4AEC(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_804AA800;
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
