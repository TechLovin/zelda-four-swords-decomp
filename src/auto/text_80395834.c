// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void resize(f32 width, f32 height);
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);

    u8 getAlpha() const { return mAlpha; }

    /* 0x04 */ u8 unk_0x04[0xB2 - 0x04];
    /* 0xB2 */ u8 mAlpha;
};

/* table of s16 settings (delays, durations, offsets) read by many menu files */
struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x286];
    /* 0x286 */ s16 unk_0x286; /* delay, then the durations of the four scale steps */
    /* 0x288 */ s16 unk_0x288;
    /* 0x28A */ s16 unk_0x28A;
    /* 0x28C */ s16 unk_0x28C;
    /* 0x28E */ s16 unk_0x28E;
    /* 0x290 */ u8 unk_0x290[0x310 - 0x290];
}; // size 0x310

struct UnkStruct_80395834 {
    /* 0x000 */ u8 unk_0x000[0xF8];
    /* 0x0F8 */ f32 mPosX;
    /* 0x0FC */ f32 mPosY;
    /* 0x100 */ f32 mWidth;
    /* 0x104 */ f32 mHeight;
    /* 0x108 */ u8 unk_0x108[0x194 - 0x108];
    /* 0x194 */ s16 mTimer;
    /* 0x196 */ u8 unk_0x196[0x1A3 - 0x196];
    /* 0x1A3 */ u8 mAlpha;
};

extern "C" {
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_80475D78[5]; /* horizontal scales: 1.0f, 1.3f, 0.8f, 1.2f, 1.0f */
extern const f32 lbl_80475D8C[5]; /* vertical scales: 1.0f, 0.3f, 1.1f, 0.8f, 1.0f */
extern const f32 lbl_805431E4;    /* 0.5f */
extern const f32 lbl_8054321C;    /* 1.0f */
extern const f32 lbl_80543230;    /* 10.0f */
}

static inline f32 calcRatio(int time, int duration) {
    return ((f32)time * (f32)time) / ((f32)duration * (f32)duration);
}
#pragma cplusplus reset
