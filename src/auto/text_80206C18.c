// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x80];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x90[0x1A0];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x30];
    /* 0x264 */ Vec3f unk_0x264;
} UnkActor;

extern const u8 lbl_8053EFC0;
extern const f32 lbl_8053F8AC;

u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_8020609C(UnkActor* self);

u8 fn_80206C18(UnkActor* self) {
    u8 result = 0;

    if (!fn_8020609C(self) && !(self->unk_0x230 & 0x1000) && self->unk_0x88 - self->unk_0x80 > lbl_8053F8AC &&
        self->unk_0x8C - self->unk_0x84 > lbl_8053F8AC) {
        result = fn_801F2618(self, &self->unk_0x264, lbl_8053EFC0);
    }
    return result;
}
