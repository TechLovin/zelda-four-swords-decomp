// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

typedef struct UnkActor_801003F4 {
    /* 0x000 */ u8 unk_0x000[0x250];
    /* 0x250 */ s32 mScores[4]; /* per player */
    /* 0x260 */ u8 unk_0x260[0x4];
    /* 0x264 */ s32 mOrder[4]; /* player indices, lowest score first */
    /* 0x274 */ s32 mRanks[4]; /* rank of each entry of mOrder, equal scores share one */
} UnkActor_801003F4;

typedef struct PlayerFlags {
    /* 0x0 */ u8 mFlags[4];
} PlayerFlags;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern PlayerFlags lbl_80543F18; /* all zero */

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
void* fn_802D6A9C(void);
void fn_802D7844(void* self, u8 value, s32 index);

void fn_801003F4(UnkActor_801003F4* self) {
    s32 rank = 0;
    PlayerFlags used = lbl_80543F18;
    s32 count = fn_80138A30(lbl_8053AAF8);
    s32 i;

    for (i = 0; i < count; i++) {
        if (self->mScores[i] == 0) {
            fn_802D7844(fn_802D6A9C(), 1, i);
        } else {
            fn_802D7844(fn_802D6A9C(), 0, i);
        }
    }

    while (rank != count) {
        s32 lowest = 1000000;
        s32 index = -1;
        s32 j;

        for (j = 0; j < count; j++) {
            if (lowest > self->mScores[j] && !used.mFlags[j]) {
                lowest = self->mScores[j];
                index = j;
            }
        }
        self->mOrder[rank] = index;
        used.mFlags[index] = TRUE;
        rank++;
    }

    self->mRanks[0] = 0;
    if (self->mScores[self->mOrder[0]] == self->mScores[self->mOrder[1]]) {
        self->mRanks[1] = 0;
    } else {
        self->mRanks[1] = 1;
    }
    if (count == 2) {
        return;
    }
    if (self->mScores[self->mOrder[1]] == self->mScores[self->mOrder[2]]) {
        self->mRanks[2] = self->mRanks[1];
    } else {
        self->mRanks[2] = 2;
    }
    if (count == 3) {
        return;
    }
    if (self->mScores[self->mOrder[2]] == self->mScores[self->mOrder[3]]) {
        self->mRanks[3] = self->mRanks[2];
    } else {
        self->mRanks[3] = 3;
    }
}
