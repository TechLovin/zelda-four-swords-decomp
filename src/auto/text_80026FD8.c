/* Functions from 0x80026FD8 to 0x80027548, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_80491870[];
void dtor_80084580(void* ptr);
void* fn_80026FD8(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80491870;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
