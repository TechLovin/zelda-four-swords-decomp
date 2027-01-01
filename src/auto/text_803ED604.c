// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct UnkStruct_8030ABFC;

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x23C];
    /* 0x23C */ u8 unk_0x23C; // the input functions take it plus one as the player count
};

/* Same class as UnkClass_803EDA2C (text_803EDA2C.c) */
class UnkClass_803ED604 {
public:
    typedef void (UnkClass_803ED604::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x1B8];
    /* 0x1B8 */ s32 mCursor; // 1 or 2 here
    /* 0x1BC */ s32 unk_0x1BC;
    /* 0x1C0 */ u8 unk_0x1C0[0x1D0 - 0x1C0];
    /* 0x1D0 */ s32 mControllerCount;
    /* 0x1D4 */ s32 mState;
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ s32 unk_0x1DC; // index of the function run when the fade-out ends
    /* 0x1E0 */ s32 mBlinkTimer;
    /* 0x1E4 */ u8 unk_0x1E4[0x220 - 0x1E4];
    /* 0x220 */ s32 mAnimTimer;
    /* 0x224 */ u8 unk_0x224[0x254 - 0x224];
    /* 0x254 */ s16 mCursorTimer;
    /* 0x256 */ u8 unk_0x256[0x26C - 0x256];
    /* 0x26C */ u8 unk_0x26C;
};

extern "C" {
extern UnkClass_803ED604::StateFunc lbl_804B0754[];
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8030ABFC* lbl_8053AD30;
extern void* lbl_8053AF80;

u32 fn_80309A9C(UnkStruct_8030ABFC* self, u32 mask, s32 playerCount);
u32 fn_80309C4C(UnkStruct_8030ABFC* self, u32 mask, s32 playerCount);
void fn_803E3320(UnkClass_803ED604* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

extern "C" void fn_803ED604(UnkClass_803ED604* self) {
    if (self->mCursorTimer != 0) {
        self->mCursorTimer++;
        if (self->mCursorTimer > 10) {
            self->mCursorTimer = 0;
        }
    }

    self->mAnimTimer++;
    if (self->mAnimTimer >= 30) {
        self->mAnimTimer = 0;
    }

    s32 lastPlayer = self->unk_0x1BC;
    if (self->mControllerCount != lastPlayer + 1 && lastPlayer > 0) {
        self->unk_0x26C = 0xFF;
        (self->*lbl_804B0754[5])();
    } else if (fn_80309C4C(lbl_8053AD30, 0x1100, lbl_80529DEC.unk_0x23C + 1)) {
        if (self->mCursor < 3) {
            self->unk_0x1DC = 15;
            fn_803E3320(self);
        }
        fn_80458880(lbl_8053AF80, 0xB, -1);
    } else if (fn_80309C4C(lbl_8053AD30, 0x200, lbl_80529DEC.unk_0x23C + 1)) {
        self->unk_0x1DC = 2;
        (self->*lbl_804B0754[11])();
        fn_80458880(lbl_8053AF80, 0xC, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 4, lbl_80529DEC.unk_0x23C + 1)) {
        if (self->mCursor == 1) {
            self->mCursor = 2;
        } else {
            self->mCursor = 1;
        }
        self->mCursorTimer = 1;
        self->mBlinkTimer = 30;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 8, lbl_80529DEC.unk_0x23C + 1)) {
        if (self->mCursor == 1) {
            self->mCursor = 2;
        } else {
            self->mCursor = 1;
        }
        self->mCursorTimer = 1;
        self->mBlinkTimer = 30;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    }

    self->mBlinkTimer++;
    if (self->mBlinkTimer >= 60) {
        self->mBlinkTimer = 0;
    }
}

#pragma exceptions reset
#pragma cplusplus reset
