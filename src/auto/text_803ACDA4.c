// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

/* same object as in text_803AD4B0.c */
struct UnkStruct_8053ADA0 {
    /* 0x000 */ u8 unk_0x000[0x3B0];
    /* 0x3B0 */ s32 mShownBonuses[4];
    /* 0x3C0 */ s32 unk_0x3C0[16]; // sprite ids
    /* 0x400 */ u8 unk_0x400[0x438 - 0x400];
    /* 0x438 */ s32 mFinishedCount;
    /* 0x43C */ u8 unk_0x43C[0x440 - 0x43C];
    /* 0x440 */ s32 mTimer;
    /* 0x444 */ u8 unk_0x444[0x454 - 0x444];
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 unk_0x458[0x4AC - 0x458];
    /* 0x4AC */ u8 mSelected[16];
    /* 0x4BC */ u8 mVotes[5]; // player chosen by each player
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 unk_0x4C2[0x4C8 - 0x4C2];
    /* 0x4C8 */ u8 mLastSelected; // last used index of mSelected, 0xFF if there is none
    /* 0x4C9 */ u8 unk_0x4C9[0x4DB - 0x4C9];
    /* 0x4DB */ u8 mSelectedMask; // bits 4-7: players with the highest bonus
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x64];
    /* 0x64 */ s32 unk_0x64; // player chosen by the vote
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;
extern const f32 lbl_805433D4; // 1.0f
extern const f32 lbl_8054341C;

void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803ACDA4(UnkStruct_8053ADA0* self);
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_805433D4;
}

void fn_803ACDA4(UnkStruct_8053ADA0* self) {
    u8 counts[4];
    s32 bonuses[4];
    s32 finished = 0;
    s32 selected = 0;
    s32 highest = 0;

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        counts[i] = 0;
    }
    for (s32 i = 0; i < self->mPlayerCount; i++) {
        counts[self->mVotes[i]]++;
    }
    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (counts[i] == 3) {
            bonuses[i] = 500;
        } else if (counts[i] == 2) {
            bonuses[i] = 300;
        } else if (counts[i] == 1) {
            bonuses[i] = 100;
        } else {
            bonuses[i] = 0;
        }
    }

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (self->mShownBonuses[i] < bonuses[i]) {
            self->mShownBonuses[i] += 2;
        }
        if (self->mShownBonuses[i] >= bonuses[i]) {
            self->mShownBonuses[i] = bonuses[i];
            finished++;
        }
    }

    if (finished >= self->mPlayerCount) {
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            if (highest < bonuses[i]) {
                self->mLastSelected = 0;
                highest = bonuses[i];
                self->mSelected[self->mLastSelected] = i;
            } else if (highest > 0 && highest == bonuses[i]) {
                self->mLastSelected++;
                self->mSelected[self->mLastSelected] = i;
            }
        }
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            if (self->mLastSelected != 0xFF && i == self->mSelected[selected]) {
                self->unk_0x3C0[i] = 0x3E;
                self->mSelectedMask |= (u8)(1 << (i + 4));
                if (self->mLastSelected > selected) {
                    selected++;
                }
            }
        }
        if (self->mLastSelected != 0xFF) {
            fn_80458880(lbl_8053AF80, 0xF, -1);
            fn_80458880(lbl_8053AF80, 0x2A, -1);
        } else {
            fn_80458880(lbl_8053AF80, 0x2D, -1);
        }
        if (self->mPlayerCount == 3) {
            if (self->mLastSelected == 0) {
                lbl_80529DEC.unk_0x64 = self->mSelected[0];
            } else {
                s32 player = lbl_8054341C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
                if (player >= 3) {
                    player = 2;
                }
                lbl_80529DEC.unk_0x64 = player;
            }
        }
        self->mFinishedCount = 0;
        self->mTimer = 150;
        self->mState = 0x1B;
    } else {
        if (finished != self->mFinishedCount) {
            self->mFinishedCount = finished;
            fn_80458880(lbl_8053AF80, 0x10, -1);
        }
        fn_80458880(lbl_8053AF80, 0xE, -1);
    }
}
