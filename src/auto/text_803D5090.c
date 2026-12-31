// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

// Memory card manager (lbl_8051C1A0); fn_803B9F40 is its thread's loop.
struct UnkStruct_8051C1A0 {
    /* 0x0000 */ u8 unk_0x0[0x1FCC];
    /* 0x1FCC */ s32 mCommand;
    /* 0x1FD0 */ s32 mStatus;
    /* 0x1FD4 */ u8 unk_0x1FD4[0x21];
    /* 0x1FF5 */ u8 unk_0x1FF5;
};

struct UnkStruct_802B1D98;
struct UnkSelectWindow;

class UnkClass_803D5090 {
public:
    typedef void (UnkClass_803D5090::*StateFunc)();

    /* 0x0000 */ u8 unk_0x0000[0x1B4];
    /* 0x01B4 */ u8 unk_0x01B4;
    /* 0x01B5 */ u8 unk_0x01B5[0x216C - 0x1B5];
    /* 0x216C */ u8 mState;
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F;
    /* 0x2170 */ u8 unk_0x2170;
    /* 0x2171 */ u8 unk_0x2171[0x2];
    /* 0x2173 */ u8 mWindowAlpha;
    /* 0x2174 */ u8 mWindowState;
    /* 0x2175 */ u8 unk_0x2175;
};

extern "C" {
extern UnkClass_803D5090::StateFunc lbl_804B0168[24];
extern UnkStruct_8051C1A0 lbl_8051C1A0;
extern UnkStruct_802B1D98* lbl_8053ACA8;
extern UnkClass_803D5090* lbl_8053ADB8; // the only instance
extern UnkSelectWindow* lbl_8053AEC0;

u8 fn_802B1DCC(UnkStruct_802B1D98* self);
void fn_803D4DB0(UnkClass_803D5090* self);
void fn_80431174(UnkSelectWindow* self, u8 arg1);
BOOL fn_80431740(UnkSelectWindow* self);
BOOL fn_804317AC(UnkSelectWindow* self);
}

extern "C" void fn_803D5090(UnkClass_803D5090* self) {
    if (self->mWindowState == 1) {
        fn_80431174(lbl_8053AEC0, self->unk_0x2170);
    }
    if (self->mState != 0 && self->mState != 2 && self->mState != 1 && self->mState != 3 &&
        (lbl_8051C1A0.unk_0x1FF5 == 0 || lbl_8051C1A0.unk_0x1FF5 == 1) && !fn_802B1DCC(lbl_8053ACA8) &&
        self->unk_0x216E == 0 && self->unk_0x01B4 == 0) {
        self->mState = 5;
        self->unk_0x2175 = 1;
    }
    if (self->mState < 24) {
        (lbl_8053ADB8->*lbl_804B0168[self->mState])();
    }
    fn_803D4DB0(self);
    lbl_8051C1A0.unk_0x1FF5 = 2;
    if (self->mWindowState == 2) {
        if (self->mWindowAlpha > 0x48) {
            self->mWindowAlpha = 0x50;
        } else {
            self->mWindowAlpha += 8;
        }
        if (fn_804317AC(lbl_8053AEC0)) {
            self->mWindowAlpha = 0x50;
            self->mWindowState = 1;
        }
    } else if (self->mWindowState == 3) {
        if (self->mWindowAlpha < 8) {
            self->mWindowAlpha = 0;
        } else {
            self->mWindowAlpha -= 8;
        }
        if (fn_80431740(lbl_8053AEC0)) {
            self->mWindowAlpha = 0;
            self->mWindowState = 0;
        }
    }
}

#pragma exceptions reset
#pragma cplusplus reset
