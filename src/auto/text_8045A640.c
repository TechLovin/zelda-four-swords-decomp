// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Second base: clears the global instance pointer when it is destroyed. */
typedef struct GlobalInstanceBase {
    /* 0x0 */ void* vtable;
} GlobalInstanceBase;

typedef struct UnkObj_8045A640 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ GlobalInstanceBase instance;
    /* 0x8 */ void* vtable2;
} UnkObj_8045A640;

extern u8 lbl_804B2098[];
extern u8 lbl_80495470[];
extern GlobalInstanceBase* lbl_8053A28C;

void* fn_80026FD8(void* self, s16 flag);
void* fn_80026248(void* self, s16 flag);
void dtor_80084580(void* ptr);

UnkObj_8045A640* fn_8045A640(UnkObj_8045A640* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_804B2098;
        self->instance.vtable = lbl_804B2098 + 0x24;
        self->vtable2 = lbl_804B2098 + 0x34;
        fn_80026FD8(&self->vtable2, 0);
        if (&self->instance != NULL) {
            self->instance.vtable = lbl_80495470;
            if (&self->instance != NULL) {
                if (lbl_8053A28C == &self->instance) {
                    lbl_8053A28C = NULL;
                }
            }
        }
        fn_80026248(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
