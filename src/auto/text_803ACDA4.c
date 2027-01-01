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
