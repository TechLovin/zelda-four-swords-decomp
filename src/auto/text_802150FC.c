// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void* lbl_804A64A8[];
void* fn_800EF320(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* dtor_802150FC(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_804A64A8;
        fn_800EF320(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
