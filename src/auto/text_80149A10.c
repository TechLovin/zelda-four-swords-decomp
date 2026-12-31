// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80149A10 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x8C]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x704];
    /* 0x798 */ void* unk_0x798[10];
    /* 0x7C0 */ void* unk_0x7C0[2];
} UnkActor_80149A10;

extern u8 lbl_8049F6C8[]; /* vtable */
extern s32 lbl_80539F58;
extern s32 lbl_80539F5C;

void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);

UnkActor_80149A10* fn_80149A10(UnkActor_80149A10* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_8049F6C8;
        for (i = 0; i < 10; i++) {
            fn_801EE434(self->unk_0x798[i]);
        }
        for (i = 0; i < 2; i++) {
            fn_801EE434(self->unk_0x7C0[i]);
        }
        if (self->unk_0x90 == 1) {
            lbl_80539F58 = -1;
        }
        if (self->unk_0x90 == 0) {
            lbl_80539F5C = -1;
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
