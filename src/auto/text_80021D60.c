/* Functions from 0x80021D60 to 0x80021DA8, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_804916A0[];
void dtor_80084580(void* ptr);
void* fn_80021D60(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804916A0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
