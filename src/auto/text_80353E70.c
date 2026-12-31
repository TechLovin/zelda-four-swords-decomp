// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80353E70 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ u8 unk_0x230[4]; // member object destroyed by dtor_801EB8CC, size unknown
} UnkObject_80353E70;

extern u8 lbl_804ACCC0[]; /* vtable */

void dtor_80084580(void* ptr);
void* dtor_801EB8CC(void* self, s16 shouldDelete);
void* dtor_801F593C(void* self, s16 shouldDelete);

UnkObject_80353E70* fn_80353E70(UnkObject_80353E70* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804ACCC0;
        dtor_801EB8CC(self->unk_0x230, -1);
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
