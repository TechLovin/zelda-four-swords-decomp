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

typedef struct UnkVec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec;

typedef struct UnkStruct_801BD978 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ UnkVec unk_0x0C;
} UnkStruct_801BD978;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053EC8C;

void fn_80158B5C(void* arg0, s32 arg1, UnkVec* arg2, GXColor arg3, f32 arg4);

static inline void drawShadow(s32 arg0, UnkVec* arg1, f32 arg2) {
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0x80;
    fn_80158B5C(lbl_8053AB10->unk_0x2C, arg0, arg1, color, arg2);
}

void fn_801BD978(UnkStruct_801BD978* arg0) {
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0x80;
    fn_80158B5C(lbl_8053AB10->unk_0x2C, arg0->unk_0x04, &arg0->unk_0x0C, color, lbl_8053EC8C);
}
