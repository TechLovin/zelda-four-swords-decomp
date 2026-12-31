/* Functions from 0x8007ED18 to 0x8007FAD0, found by decomp-toolkit. */
#include "common.h"
typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;


extern void* fn_80086EDC(GlobalObject* object, s16 flag);
extern void dtor_80084580(void* ptr);
void* fn_8007ED18(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_80086EDC(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

extern void* lbl_80499028[];
extern void* lbl_80499090[];
void* fn_80086A9C(void* self, s16 shouldDelete);
void* fn_8007F2B4(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_80499090;
        if (self != NULL) {
            *self = lbl_80499028;
            fn_80086A9C(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

