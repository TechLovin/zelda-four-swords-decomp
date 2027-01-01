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

typedef struct UnkStruct_802B0CD8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ UnkVec unk_0x00C;
    /* 0x018 */ u8 unk_0x018[0x224];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x8];
    /* 0x248 */ u8 unk_0x248;
    /* 0x249 */ u8 unk_0x249[0x3];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
} UnkStruct_802B0CD8;

typedef struct UnkShadow {
    /* 0x0 */ u8 unk_0x0[0xD];
    /* 0xD */ u8 unk_0xD;
} UnkShadow;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ UnkShadow* unk_0x2C;
} UnkStruct_8053AB10;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131F5];
    /* 0x131F5 */ u8 unk_0x131F5;
} UnkScene;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805409B0;
extern const f32 lbl_805409B4;
extern const f32 lbl_805409B8;

/* The original is C++: the colors are JUTColor temporaries passed by value. */
#pragma cplusplus on

/* Class and member names follow JSystem (inferred) */
struct JUTColor {
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }
    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

extern "C" {
UnkScene* fn_802D6A9C(void);
void fn_80158B5C(UnkShadow* arg0, s32 arg1, UnkVec* arg2, JUTColor arg3, f32 arg4);
}

static inline void Vec3f_set(UnkVec* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void drawShadow(s32 layer, UnkVec* pos, u8 alpha, f32 size) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, layer, pos, JUTColor(0, 0, 0, alpha), size);
}

#pragma cplusplus reset
