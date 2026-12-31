/* Functions from 0x8003D488 to 0x8003ED08, found by decomp-toolkit. */
#include "common.h"
typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;


extern void* fn_8002898C(GlobalObject* object, s16 flag);
extern void dtor_80084580(void* ptr);
void* fn_8003D488(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_8002898C(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

void* fn_8003D530(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_8002898C(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

void* fn_8003D584(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_8002898C(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

s32 fn_8003E804(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x524);
}

s32 fn_8003E80C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x4F0) = arg1;
    return 1;
}

s32 fn_8003E9FC(void) {
    return 0;
}

extern void* lbl_80495594[];
void* fn_80026FD8(void* self, s16 flag);
void* fn_8003EBD4(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_80495594;
        fn_80026FD8(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

