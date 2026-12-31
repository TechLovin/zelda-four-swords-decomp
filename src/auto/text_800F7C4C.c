// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_800F7C4C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x238 - 0x4];
    /* 0x238 */ s32 unk_0x238; /* player index */
} UnkStruct_800F7C4C;

extern u8 lbl_8049C578[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete);
u8 fn_8022DCD8(s32 player);
u8 fn_8022DD74(s32 player);

UnkStruct_800F7C4C* fn_800F7C4C(UnkStruct_800F7C4C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C578;
        if (fn_8022DCD8(self->unk_0x238)) {
            fn_8022DD74(self->unk_0x238);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
