// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

class J2DPane;
extern "C" TBox2* fn_80095FB4(J2DPane* self); // J2DPane::getGlbBounds

/* Class and method names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void func_0x08();
    /* 0x0C */ virtual void func_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);

    f32 getGlbX() { return fn_80095FB4(this)->x0; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x4];
    /* 0xB0 */ u8 mVisible;
};

struct UnkActor_803AE308 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ J2DPane* unk_0x090;
    /* 0x094 */ J2DPane* unk_0x094;
    /* 0x098 */ u8 unk_0x098[0x3C0 - 0x98];
    /* 0x3C0 */ s32 unk_0x3C0[15]; // sprite ids
    /* 0x3FC */ f32 unk_0x3FC;     // resting y of unk_0x090
    /* 0x400 */ f32 unk_0x400;     // resting y of unk_0x094
    /* 0x404 */ u8 unk_0x404[0x440 - 0x404];
    /* 0x440 */ s32 mTimer;
    /* 0x444 */ u8 unk_0x444[0x454 - 0x444];
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 unk_0x458[0x4C1 - 0x458];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 unk_0x4C2[0x4C4 - 0x4C2];
    /* 0x4C4 */ u8 mFrame;
    /* 0x4C5 */ u8 unk_0x4C5;
    /* 0x4C6 */ u8 unk_0x4C6;
};

extern "C" {
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;
extern const f32 lbl_80543404; // -150.0f
extern const f32 lbl_80543408; // 12.0f

u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

