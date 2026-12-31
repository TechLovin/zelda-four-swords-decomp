/* Functions from 0x8003C794 to 0x8003D264, found by decomp-toolkit. */
#include "common.h"

void fn_8003C794(s32 *arg0) {
    *arg0 = 0;
}

s32 fn_8003C7EC(void **arg0) {
    return M2C_FIELD(*arg0, s32 *, 4);
}

extern void* lbl_804954C8[];
void* fn_80026FD8(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* fn_8003C878(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_804954C8;
        fn_80026FD8(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_8003CBC0(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x50);
}

extern void* lbl_80495518[];
void* fn_80027654(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* fn_8003D200(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_80495518;
        fn_80027654(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8003D260(void) {

}
