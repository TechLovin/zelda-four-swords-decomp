/* Functions from 0x800304C4 to 0x800307D0, found by decomp-toolkit. */
#include "common.h"
typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


extern u8 lbl_80491A50[];
extern u8 lbl_804919BC[];
void dtor_80084580(void* ptr);
HandlerTable* fn_80030514(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491A50;
        if (self != NULL) {
            self->vtable = lbl_804919BC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800307BC(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0xC) = arg1;
}

s32 fn_800307C4(void) {
    return 0x50455243;
}

