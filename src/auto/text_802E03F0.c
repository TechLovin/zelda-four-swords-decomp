// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x88];
    /* 0x090 */ u32 unk_0x90; /* layer flags to set or clear */
    /* 0x094 */ u8 unk_0x94[0x19C];
    /* 0x230 */ s32 unk_0x230; /* switch bit */
} UnkActor;

#pragma cplusplus on

extern "C" {
s32 fn_802373EC(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
void* fn_802D6A9C(void);
void fn_802D7790(void* self, s32 index, s32 flags);
void fn_802D77BC(void* self, s32 index, s32 flags);
bool fn_802D800C(void* self, s32 bit);
void fn_802E03F0(UnkActor* self);
}

static inline void UnkActor_updateLayerFlags(UnkActor* self, s32 bit, s32 mask) {
    if (bit != 0) {
        if (fn_802D800C(fn_802D6A9C(), bit)) {
            fn_802D77BC(fn_802D6A9C(), self->mLayer, self->unk_0x90 & mask);
        } else {
            fn_802D7790(fn_802D6A9C(), self->mLayer, mask);
        }
    }
}

static inline bool UnkActor_isPlayerOnLayer(UnkActor* self) {
    bool found = false;

    for (s32 i = 0; i < 4; i++) {
        if (self->mLayer == fn_8023DE58(i) && fn_802373EC(i) == 2) {
            found = true;
            break;
        }
    }
    return found;
}

void fn_802E03F0(UnkActor* self) {
    if (self->unk_0x90 & 2) {
        bool found = false;

        for (s32 i = 0; i < 4; i++) {
            if (self->mLayer == fn_8023DE58(i) && fn_802373EC(i) == 2) {
                found = true;
                break;
            }
        }
        if (fn_802D800C(fn_802D6A9C(), self->unk_0x230) || found) {
            fn_802D7790(fn_802D6A9C(), self->mLayer, 2);
        } else {
            fn_802D77BC(fn_802D6A9C(), self->mLayer, 2);
        }
    }
    if (self->unk_0x90 & 0xC) {
        s32 bit = self->unk_0x230;

        if (bit != 0) {
            if (fn_802D800C(fn_802D6A9C(), bit)) {
                fn_802D77BC(fn_802D6A9C(), self->mLayer, self->unk_0x90 & 0xC);
            } else {
                fn_802D7790(fn_802D6A9C(), self->mLayer, 0xC);
            }
        }
    }
    if (self->unk_0x90 & 0x3000) {
        s32 bit = self->unk_0x230;

        if (bit != 0) {
            if (fn_802D800C(fn_802D6A9C(), bit)) {
                fn_802D77BC(fn_802D6A9C(), self->mLayer, self->unk_0x90 & 0x3000);
            } else {
                fn_802D7790(fn_802D6A9C(), self->mLayer, 0x3000);
            }
        }
    }
}
