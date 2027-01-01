// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_8053AB10;

typedef struct UnkActor_802BB1F8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x198 - 0x9C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x260 - 0x19C];
    /* 0x260 */ s32 mPlayer;
    /* 0x264 */ s32 mState;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
} UnkActor_802BB1F8;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540B50; /* 8.0f */
extern const f32 lbl_80540B64;
extern const f32 lbl_80540B78;
extern const f32 lbl_80540B7C;

void fn_80158B5C(void* arg0, s32 arg1, Vec3f* arg2, GXColor arg3, f32 arg4);
u8 fn_8022CCAC(s32 index);
u8 fn_80230188(s32 index);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

static inline void drawShadow(s32 layer, Vec3f* pos, GXColor color, f32 size) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, layer, pos, color, size);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
