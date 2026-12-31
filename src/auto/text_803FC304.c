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

class UnkClass_803FC304 {
public:
    typedef void (UnkClass_803FC304::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x78];
    /* 0x078 */ UnkSoundObject* unk_0x078[4];
    /* 0x088 */ u8 unk_0x088[0x1AC - 0x88];
    /* 0x1AC */ s32 unk_0x1AC;
    /* 0x1B0 */ u8 unk_0x1B0[0x1C0 - 0x1B0];
    /* 0x1C0 */ s32 mControllerCount;
    /* 0x1C4 */ s32 mState;
    /* 0x1C8 */ s32 unk_0x1C8; // the state run while mState is 13
    /* 0x1CC */ u8 unk_0x1CC[0x25E - 0x1CC];
    /* 0x25E */ u8 unk_0x25E;
};

extern "C" {
extern UnkClass_803FC304::StateFunc lbl_804B0D14[];
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30;

u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
void fn_80456154(UnkSoundObject* self);
}

static inline void setPlayerBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 |= (u8)(1 << player);
}

static inline void clearPlayerBit(UnkStruct_8053AAF8* self, s32 player) {
    self->unk_0x82 &= ~(u8)(1 << player);
}

extern "C" void fn_803FC304(UnkClass_803FC304* self) {
    s32 i;

    self->mControllerCount = 0;
    for (i = 0; i < 4; i++) {
        if (i <= self->unk_0x1AC + 1) {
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

    if (self->unk_0x25E == 0 || self->mState == 4) {
        if (self->mState != 13) {
            (self->*lbl_804B0D14[self->mState])();
        } else {
            (self->*lbl_804B0D14[self->unk_0x1C8])();
        }
        for (i = 0; i < 4; i++) {
            fn_80456154(self->unk_0x078[i]);
        }
    }
}

#pragma exceptions reset
#pragma cplusplus reset
