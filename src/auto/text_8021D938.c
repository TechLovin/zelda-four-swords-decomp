// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkClass_8021D938 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f unk_0x00C;
    /* 0x018 */ u8 unk_0x018[0x218];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x7C];
    /* 0x2C8 */ f32 unk_0x2C8;
    /* 0x2CC */ f32 unk_0x2CC;
} UnkClass_8021D938;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x7];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x8];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FD58; /* 0.0f */
extern const f32 lbl_8053FD60; /* 0.05f */

u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void startFade(UnkStruct_8053AB10_30* fade, f32 speed) {
    if (fade->unk_0x284 == 0) {
        fade->unk_0x284 = 1;
        fade->unk_0x28C = speed;
    }
}

void fn_8021D938(UnkClass_8021D938* self) {
    if (self->unk_0x248 != 3) {
        if ((self->unk_0x230 & 0x2000) && !(self->unk_0x230 & 0x40000)) {
            startFade(lbl_8053AB10->unk_0x30, lbl_8053FD60);
        }
        if (!(self->unk_0x230 & 0x10000)) {
            Vec3f pos;

            Vec3f_set(&pos, self->unk_0x2C8, self->unk_0x2CC - self->unk_0x00C.z, lbl_8053FD58);
            fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
        }
    }
}
