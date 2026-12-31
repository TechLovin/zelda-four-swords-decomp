// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: the colors are JUTColor temporaries passed by value. */
#pragma cplusplus on

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

/* Class and member names follow JSystem (inferred) */
struct JUTColor : public GXColor {
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }
    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

struct UnkVec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkStruct_8015DE10 {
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
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053D590;
extern const f32 lbl_8053D594;
extern const f32 lbl_8053D598;

void fn_80158B5C(void* arg0, s32 arg1, UnkVec* arg2, JUTColor arg3, f32 arg4);
}

static inline void drawShadow(s32 arg0, UnkVec* arg1, JUTColor arg2, f32 arg3) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, arg0, arg1, arg2, arg3);
}

static inline void drawStateShadow(UnkStruct_8015DE10* arg0) {
    if (arg0->unk_0x094 == 4 || arg0->unk_0x094 == 5) {
        f32 size = lbl_8053D594;

        if (arg0->unk_0x094 == 5) {
            size = lbl_8053D598;
        }
        drawShadow(arg0->unk_0x004, &arg0->unk_0x00C, JUTColor(0, 0, 0, 0x80), size);
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8015DE10(UnkStruct_8015DE10* arg0) {
    if (arg0->unk_0x254 == 0 && arg0->unk_0x094 != 4 && arg0->unk_0x094 != 5) {
        drawShadow(arg0->unk_0x004, &arg0->unk_0x00C, JUTColor(0, 0, 0, 0x80), lbl_8053D590);
    }

    if (arg0->unk_0x240 != 0 && (arg0->unk_0x094 == 4 || arg0->unk_0x094 == 5)) {
        f32 size = lbl_8053D594;

        if (arg0->unk_0x094 == 5) {
            size = lbl_8053D598;
        }
        drawShadow(arg0->unk_0x004, &arg0->unk_0x00C, JUTColor(0, 0, 0, 0x80), size);
    }
}
#pragma cplusplus reset
