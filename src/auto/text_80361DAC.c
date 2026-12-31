// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
};

struct JPABaseEmitter;

class UnkClass_80361DAC {
public:
    typedef void (UnkClass_80361DAC::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x21C];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x14];
    /* 0x24C */ s8 mLayer;
    /* 0x24D */ s8 mPriority;
    /* 0x24E */ u8 unk_0x24E[0x2A];
    /* 0x278 */ s32 mState;
    /* 0x27C */ u8 unk_0x27C[0x4];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x2C];
    /* 0x2B0 */ u8 unk_0x2B0;
    /* 0x2B1 */ u8 unk_0x2B1[0x3];
    /* 0x2B4 */ JPABaseEmitter* mEmitter1;
    /* 0x2B8 */ JPABaseEmitter* mEmitter2;
};

extern "C" {
extern UnkClass_80361DAC::StateFunc lbl_804ADA50[];
u8 fn_8035F3C0(UnkClass_80361DAC* self);
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
}

extern "C" void fn_80361DAC(UnkClass_80361DAC* self) {
    if (self->unk_0x280 != 0) {
        self->unk_0x280--;
    }
    if (self->unk_0x234 != 0) {
        self->unk_0x234--;
    }
    while (fn_8035F3C0(self)) {
    }
    (self->*lbl_804ADA50[self->mState])();
    if (!self->unk_0x2B0) {
        if (self->mEmitter1 != NULL) {
            fn_8013CB44(self->mEmitter1, &self->mPos, -2, -2, 1);
        }
        if (self->mEmitter2 != NULL) {
            fn_8013CB44(self->mEmitter2, &self->mPos, -2, -2, 1);
        }
    } else {
        if (self->mEmitter1 != NULL) {
            fn_8013CB44(self->mEmitter1, &self->mPos, self->mLayer, self->mPriority, 1);
        }
        if (self->mEmitter2 != NULL) {
            fn_8013CB44(self->mEmitter2, &self->mPos, self->mLayer, self->mPriority, 1);
        }
    }
}

#pragma exceptions reset
#pragma cplusplus reset
