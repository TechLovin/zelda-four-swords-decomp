// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player, then one per connected controller
};

struct UnkSoundObject;

class UnkClass_803ED83C {
public:
    typedef void (UnkClass_803ED83C::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x7C];
    /* 0x07C */ UnkSoundObject* unk_0x07C[4];
    /* 0x08C */ u8 unk_0x08C[0x1BC - 0x8C];
    /* 0x1BC */ s32 unk_0x1BC;
    /* 0x1C0 */ u8 unk_0x1C0[0x1D0 - 0x1C0];
    /* 0x1D0 */ s32 mControllerCount;
    /* 0x1D4 */ s32 mState;
    /* 0x1D8 */ s32 unk_0x1D8; // the state run while mState is 15
    /* 0x1DC */ u8 unk_0x1DC[0x26E - 0x1DC];
    /* 0x26E */ u8 unk_0x26E;
};

extern "C" {
extern UnkClass_803ED83C::StateFunc lbl_804B08BC[];
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30;

u8 fn_8030A308(void* arg0, s32 arg1);
u8 fn_8030A3B0(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
void fn_80456154(UnkSoundObject* self);
}

static inline void setPlayerBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 |= (u8)(1 << player);
}

static inline void clearPlayerBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 &= ~(u8)(1 << player);
}

#pragma exceptions reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma exceptions on
extern "C" void fn_803ED83C(UnkClass_803ED83C* self) {
    s32 i;

    self->mControllerCount = 0;
    if (self->unk_0x1BC == 0) {
        if (fn_8030A3B0(lbl_8053AD30, fn_8030AAF4(0))) {
            setPlayerBit(lbl_8053AAF8, 4);
            self->mControllerCount++;
        } else {
            clearPlayerBit(lbl_8053AAF8, 4);
        }
        clearPlayerBit(lbl_8053AAF8, 5);
        clearPlayerBit(lbl_8053AAF8, 6);
        clearPlayerBit(lbl_8053AAF8, 7);
    } else {
        for (i = 0; i < 4; i++) {
            if (i <= self->unk_0x1BC) {
                if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
                    setPlayerBit(lbl_8053AAF8, i + 4);
                    self->mControllerCount++;
                } else {
                    clearPlayerBit(lbl_8053AAF8, i + 4);
                }
            } else {
                clearPlayerBit(lbl_8053AAF8, i + 4);
            }
        }
    }

    if (self->unk_0x26E == 0 || self->mState == 6) {
        if (self->mState != 15) {
            (self->*lbl_804B08BC[self->mState])();
        } else {
            (self->*lbl_804B08BC[self->unk_0x1D8])();
        }
        for (i = 0; i < 4; i++) {
            fn_80456154(self->unk_0x07C[i]);
        }
    }
}
#pragma exceptions reset
#pragma cplusplus reset
