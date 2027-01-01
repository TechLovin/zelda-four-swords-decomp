// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x23C];
    /* 0x23C */ u8 unk_0x23C; // highest controller index read by the menus
};

class UnkClass_803E9034 {
public:
    typedef void (UnkClass_803E9034::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x1B8];
    /* 0x1B8 */ s32 mCursor;
    /* 0x1BC */ s32 unk_0x1BC;
    /* 0x1C0 */ u8 unk_0x1C0[0x1D0 - 0x1C0];
    /* 0x1D0 */ s32 mControllerCount;
    /* 0x1D4 */ u8 unk_0x1D4[0x1DC - 0x1D4];
    /* 0x1DC */ s32 unk_0x1DC;
    /* 0x1E0 */ s32 unk_0x1E0;
    /* 0x1E4 */ u8 unk_0x1E4[0x220 - 0x1E4];
    /* 0x220 */ s32 unk_0x220;
    /* 0x224 */ u8 unk_0x224[0x254 - 0x224];
    /* 0x254 */ s16 unk_0x254;
    /* 0x256 */ u8 unk_0x256[0x26C - 0x256];
    /* 0x26C */ u8 unk_0x26C;
};

extern "C" {
extern UnkClass_803E9034::StateFunc lbl_804B0754[];
extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;

u32 fn_80309A9C(void* self, u32 mask, s32 playerCount);
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
void fn_803E3320(UnkClass_803E9034* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

extern "C" void fn_803E9034(UnkClass_803E9034* self) {
    s32 lastPlayer;

    if (self->unk_0x254 != 0) {
        self->unk_0x254++;
        if (self->unk_0x254 > 10) {
            self->unk_0x254 = 0;
        }
    }
    self->unk_0x220++;
    if (self->unk_0x220 >= 30) {
        self->unk_0x220 = 0;
    }

    lastPlayer = self->unk_0x1BC;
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
        self->mCursor++;
        if (self->mCursor >= 3) {
            self->mCursor = 0;
        }
        self->unk_0x254 = 1;
        self->unk_0x1E0 = 30;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    } else if (fn_80309A9C(lbl_8053AD30, 8, lbl_80529DEC.unk_0x23C + 1)) {
        self->mCursor--;
        if (self->mCursor < 0) {
            self->mCursor = 2;
        }
        self->unk_0x254 = 1;
        self->unk_0x1E0 = 30;
        fn_80458880(lbl_8053AF80, 0x26, -1);
    }

    self->unk_0x1E0++;
    if (self->unk_0x1E0 >= 60) {
        self->unk_0x1E0 = 0;
    }
}

#pragma exceptions reset
#pragma cplusplus reset
