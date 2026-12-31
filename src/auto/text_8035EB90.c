// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f pos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x248 - 0x238];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254[3]; /* x positions */
    /* 0x260 */ f32 unk_0x260;    /* y position */
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
} UnkActor;

extern const f32 lbl_805429B8;
extern const f32 lbl_805429BC; /* 0.0f */

void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void fn_8035EB90(UnkActor* self) {
    if (self->unk_0x234 == 0) {
        s32 i;

        self->pos.y += lbl_805429B8;
        fn_80230498(0, &self->pos, self->unk_0x250 + self->unk_0x248, 0xFF, -0x80, -0x80, 1);
        self->unk_0x260 = self->pos.y;
        for (i = 0; i < 3; i++) {
            Vec3f pos;

            pos.x = self->unk_0x254[i];
            pos.y = self->unk_0x260;
            pos.z = lbl_805429BC;
            fn_80230498(i + 1, &pos, self->unk_0x264 + self->unk_0x268, 0xFF, -0x80, -0x80, 1);
        }
        self->unk_0x264 = -1;
        self->unk_0x234 = 380;
        self->unk_0x230++;
    }
}
