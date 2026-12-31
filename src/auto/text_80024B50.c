/* Functions from 0x80024B50 to 0x80025368, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_804917A8[];
void dtor_80084580(void* ptr);
void* fn_80024B50(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804917A8;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_80491790[];
void* fn_80024B98(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80491790;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

