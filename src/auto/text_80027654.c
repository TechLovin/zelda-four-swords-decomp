/* Functions from 0x80027654 to 0x8002769C, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_80491880[];
void dtor_80084580(void* ptr);
void* fn_80027654(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80491880;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
