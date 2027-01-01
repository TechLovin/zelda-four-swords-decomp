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

/* Class and method names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void func_0x08();
    /* 0x0C */ virtual void func_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x4];
    /* 0xB0 */ u8 mVisible;
};

struct UnkActor_803ADC0C {
    /* 0x000 */ u8 unk_0x000[0x94];
    /* 0x094 */ J2DPane* unk_0x094;
    /* 0x098 */ u8 unk_0x098[0xA0 - 0x98];
    /* 0x0A0 */ J2DPane* unk_0x0A0;
    /* 0x0A4 */ u8 unk_0x0A4[0x3C0 - 0xA4];
    /* 0x3C0 */ s32 unk_0x3C0[16]; // sprite ids
    /* 0x400 */ f32 unk_0x400;     // resting y of unk_0x094
    /* 0x404 */ u8 unk_0x404[0x410 - 0x404];
    /* 0x410 */ f32 unk_0x410;     // resting y of unk_0x0A0
    /* 0x414 */ u8 unk_0x414[0x440 - 0x414];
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
extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;
extern const f32 lbl_80543404; // -150.0f
extern const f32 lbl_80543408; // 12.0f

TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803ADC0C(UnkActor_803ADC0C* self);
}

static inline f32 J2DPane_getGlobalPosX(J2DPane* pane) {
    return fn_80095FB4(pane)->x0;
}
