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

typedef struct UnkStruct_8015DE10 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ UnkVec unk_0x00C;
    /* 0x018 */ u8 unk_0x018[0x7C];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x1AA];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x10];
    /* 0x254 */ s32 unk_0x254;
} UnkStruct_8015DE10;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053D590;
extern const f32 lbl_8053D594;
extern const f32 lbl_8053D598;

void fn_80158B5C(void* arg0, s32 arg1, UnkVec* arg2, GXColor arg3, f32 arg4);

static inline void drawBlackShadow(s32 arg0, UnkVec* arg1, f32 arg2) {
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0x80;
    fn_80158B5C(lbl_8053AB10->unk_0x2C, arg0, arg1, color, arg2);
}

static inline void drawShadow(s32 arg0, UnkVec* arg1, GXColor arg2, f32 arg3) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, arg0, arg1, arg2, arg3);
}

void fn_8015DE10(UnkStruct_8015DE10* arg0) {
    if (arg0->unk_0x254 == 0 && arg0->unk_0x094 != 4 && arg0->unk_0x094 != 5) {
        GXColor color;

        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0x80;
        drawShadow(arg0->unk_0x004, &arg0->unk_0x00C, color, lbl_8053D590);
    }

    if (arg0->unk_0x240 != 0 && (arg0->unk_0x094 == 4 || arg0->unk_0x094 == 5)) {
        GXColor color;
        f32 size = lbl_8053D594;

        if (arg0->unk_0x094 == 5) {
            size = lbl_8053D598;
        }
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0x80;
        drawShadow(arg0->unk_0x004, &arg0->unk_0x00C, color, size);
    }
}
