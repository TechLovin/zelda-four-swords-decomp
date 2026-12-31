// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTarget_8035E9A0 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ f32 unk_0x10;
    /* 0x014 */ u8 unk_0x014[0x21C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkTarget_8035E9A0;

typedef struct UnkActor_8035E9A0 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0xC];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
} UnkActor_8035E9A0;

extern const f32 lbl_805429B0;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

void fn_8035E9A0(UnkActor_8035E9A0* self) {
    UnkTarget_8035E9A0* target = fn_801F666C(fn_801F856C(), self->unk_0x90);

    if (target != NULL && target->unk_0x10 >= lbl_805429B0) {
        self->unk_0x248 = 0;
        self->unk_0x250 = 0x3D;
        if (target->unk_0x230 == 4 && target->unk_0x234 < 0xF0) {
            self->unk_0x250 = 0x3F;
        }
    }
    if (self->unk_0x238 != 0) {
        self->unk_0x248 = 0;
        self->unk_0x250 = 0x10;
        self->unk_0x230++;
    }
}
