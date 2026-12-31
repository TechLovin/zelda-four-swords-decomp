// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_8035EB18 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f pos;
    /* 0x018 */ u8 unk_0x18[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234; /* timer */
} UnkActor_8035EB18;

extern const f32 lbl_805429B4; /* 48.0f */
extern const f32 lbl_805429B8;

void fn_801F0E34(void* actor, u32 soundId, s32 arg2);

void fn_8035EB18(UnkActor_8035EB18* self) {
    if (self->unk_0x234 == 0) {
        self->pos.x += lbl_805429B4;
        self->pos.y -= lbl_805429B8;
        self->unk_0x234 = 0x10E;
        self->unk_0x230++;
    } else if (self->unk_0x234 == 10) {
        fn_801F0E34(self, 0x30088, 0);
    }
}
