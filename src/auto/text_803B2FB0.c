// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: fn_803B2FB0 makes a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

#define UNK_ORDER_NONE 0xFF

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

/* Name follows JAudio2 (inferred) */
struct JAISoundID {
    /* 0x0 */ u32 mId;

    JAISoundID(u32 id) { mId = id; }
};

struct UnkSoundObject {
    /* 0x0 */ u8 unk_0x0[0x8];

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void startSound(const JAISoundID& id);
};

struct UnkSlots_8015F8FC;

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ UnkSlots_8015F8FC* unk_0x30;
};

struct UnkStruct_803B2FB0 {
    /* 0x000 */ u8 unk_0x000[0x174];
    /* 0x174 */ UnkSoundObject* mSoundObjects[4]; /* array sizes are guesses */
    /* 0x184 */ u8 unk_0x184[0x2F0 - 0x184];
    /* 0x2F0 */ Vec3f mPositions[4];
    /* 0x320 */ u8 unk_0x320[0x3C0 - 0x320];
    /* 0x3C0 */ s32 unk_0x3C0[4];
    /* 0x3D0 */ u8 unk_0x3D0[0x454 - 0x3D0];
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 unk_0x458[0x4B0 - 0x458];
    /* 0x4B0 */ u8 mFlags[4];
    /* 0x4B4 */ u8 mOrder[4]; /* players holding the button, oldest first */

    bool isHeld(s32 player) const { return (mFlags[player] >> 1) & 1; }

    u8 getHeldCount() const {
        u8 count = 0;
        for (s32 i = 0; i < mPlayerCount; i++) {
            if (mOrder[i] != UNK_ORDER_NONE) {
                count++;
            }
        }
        return count;
    }

    void removeFromOrder(u8 player) {
        for (s32 i = 0; i < mPlayerCount; i++) {
            if (mOrder[i] == player) {
                if (i < mPlayerCount - 1) {
                    for (s32 j = i; j < mPlayerCount - 1; j++) {
                        mOrder[j] = mOrder[j + 1];
                    }
                }
                mOrder[mPlayerCount - 1] = UNK_ORDER_NONE;
            }
        }
    }
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;

u8 fn_8015F8FC(UnkSlots_8015F8FC* self, s32 layer, const Vec3f* pos, s32 type);
u32 fn_80309D24(void* self, s32 port, u32 mask);
s32 fn_8030AAF4(s32 player);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

extern "C" void fn_803B2FB0(UnkStruct_803B2FB0* self) {
    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (fn_80309D24(lbl_8053AD30, fn_8030AAF4(i), 0x40) != 0) {
            if (!self->isHeld(i)) {
                u8 count = 0;
                for (s32 j = 0; j < self->mPlayerCount; j++) {
                    if (self->mOrder[j] != UNK_ORDER_NONE) {
                        count++;
                    }
                }
                self->mOrder[count] = i;
                fn_80458880(lbl_8053AF80, 0x1E, -1);
                self->mFlags[i] |= 2;
                if (self->unk_0x3C0[i] == 0xE7) {
                    self->mSoundObjects[i]->startSound(0x10008);
                }
            }
        } else if (self->isHeld(i)) {
            for (s32 j = 0; j < self->mPlayerCount; j++) {
                if (self->mOrder[j] == (u8)i) {
                    if (j < self->mPlayerCount - 1) {
                        for (s32 k = j; k < self->mPlayerCount - 1; k++) {
                            self->mOrder[k] = self->mOrder[k + 1];
                        }
                    }
                    self->mOrder[self->mPlayerCount - 1] = UNK_ORDER_NONE;
                }
            }
            self->mFlags[i] &= ~2;
        }
    }

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (self->mOrder[i] != UNK_ORDER_NONE) {
            fn_8015F8FC(lbl_8053AB10->unk_0x30, 0, &self->mPositions[self->mOrder[i]], 5);
        }
    }
}
