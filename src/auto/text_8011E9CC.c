// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

class UnkActor_8011E9CC {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 unk_vt34();
    /* 0x38 */ virtual void unk_vt38();
    /* 0x3C */ virtual s32 unk_vt3C();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x230 - 0x8];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mInOrder; /* 1: the flags take turns, otherwise a random one */
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 mInterval;
    /* 0x240 */ s32 mNext;
    /* 0x244 */ s32 mFlags[4];
};

extern "C" {
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801F3668(UnkActor_8011E9CC* self);
s32 fn_8023DE58(s32 player); /* the player's layer */
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
}

static inline u8 isOnPlayerLayer(UnkActor_8011E9CC* self) {
    s32 i;

    if (self->mLayer == 0) {
        return TRUE;
    }
    for (i = 0; i < 4; i++) {
        if (self->mLayer == fn_8023DE58(i)) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma cplusplus reset
