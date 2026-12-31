// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkTarget_8025825C {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ f32 mPosX;
    /* 0x10 */ f32 mPosY;
    /* 0x14 */ u8 unk_0x14[0x28];
    /* 0x3C */ Vec3f unk_0x3C;
    /* 0x48 */ u8 unk_0x48[0x18];
    /* 0x60 */ UnkRect mRect;
} UnkTarget_8025825C;

typedef struct UnkActor_8025825C {
    /* 0x000 */ u8 unk_0x0[0x590];
    /* 0x590 */ UnkRect mTargetRect;
    /* 0x5A0 */ u8 unk_0x5A0[0x598];
    /* 0xB38 */ s32 mTargetId;
    /* 0xB3C */ u8 unk_0xB3C[0x2C];
    /* 0xB68 */ u8 unk_0xB68; /* target's vector at 0x3C is not zero */
    /* 0xB69 */ u8 unk_0xB69[0x3];
    /* 0xB6C */ s32 unk_0xB6C;
} UnkActor_8025825C;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_805400D8;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

static inline f32 Vec3f_LengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}
