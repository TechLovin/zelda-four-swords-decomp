// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

/* Same object as in text_801F6058.c */
typedef struct UnkStruct_801F6068 {
    /* 0x0000 */ u8 unk_0x0[0x3020];
    /* 0x3020 */ s32 mScores[4];  /* highest first */
    /* 0x3030 */ s32 mPlayers[4]; /* the player each score belongs to */
} UnkStruct_801F6068;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_80236228(s32 player);

void fn_801F6068(UnkStruct_801F6068* self) {
    s32 count = 0;
    s32 i;
    s32 j;
    s32 bestIndex;
    s32 rank;
    s32 best;

    for (i = 0; i < 4; i++) {
        if (lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) {
            self->mScores[i] = fn_80236228(i);
            self->mPlayers[i] = i;
            count++;
        } else {
            self->mScores[i] = -9999;
            self->mPlayers[i] = 3;
        }
    }

    for (rank = 0; rank < count - 1; rank++) {
        best = self->mScores[rank];
        bestIndex = rank;

        for (j = rank + 1; j < count; j++) {
            if (best < self->mScores[j]) {
                s32 player;

                self->mScores[bestIndex] = self->mScores[j];
                self->mScores[j] = best;
                best = self->mScores[bestIndex];
                player = self->mPlayers[j];
                self->mPlayers[j] = self->mPlayers[bestIndex];
                self->mPlayers[bestIndex] = player;
                bestIndex = j;
            }
        }
    }

    if (count < 4) {
        s32 score = self->mScores[count - 1];
        s32 player = self->mPlayers[count - 1];

        for (i = count; i < 4; i++) {
            self->mScores[i] = score;
            self->mPlayers[i] = player;
        }
    }
}
