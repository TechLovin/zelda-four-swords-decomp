// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void resize(f32 width, f32 height);
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);

    /* 0x04 */ u8 unk_0x04[0xB2 - 0x4];
    /* 0xB2 */ u8 mAlpha;
};

/* table of s16 settings (delays, durations, offsets) read by many menu files */
struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x286];
    /* 0x286 */ s16 unk_0x286; /* frames before the pane is stretched */
    /* 0x288 */ s16 unk_0x288; /* frames of each step */
    /* 0x28A */ s16 unk_0x28A;
    /* 0x28C */ s16 unk_0x28C;
    /* 0x28E */ s16 unk_0x28E;
};

struct UnkStruct_80395480 {
    /* 0x000 */ u8 unk_0x000[0x108];
    /* 0x108 */ f32 mPosX;
    /* 0x10C */ f32 mPosY;
    /* 0x110 */ f32 mWidth;
    /* 0x114 */ f32 mHeight;
    /* 0x118 */ u8 unk_0x118[0x194 - 0x118];
    /* 0x194 */ s16 mTimer;
    /* 0x196 */ u8 unk_0x196[0x1A4 - 0x196];
    /* 0x1A4 */ u8 mAlpha;
};

extern "C" {
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_80475DA0[5]; /* x scales: 1.0f, 1.3f, 0.8f, 1.2f, 1.0f */
extern const f32 lbl_80475DB4[5]; /* y scales */
extern const f32 lbl_805431E4;    /* 0.5f */
extern const f32 lbl_8054321C;    /* 1.0f */
extern const f32 lbl_80543230;    /* 10.0f */
}

static inline f32 getSquaredRatio(s32 frame, s32 duration) {
    f32 time = frame;
    f32 total = duration;

    return (time * time) / (total * total);
}

static inline f32 lerp(f32 start, f32 end, f32 ratio) {
    return ratio * (end - start) + start;
}
#pragma cplusplus reset
