// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* Same object as in text_803AF1B0.c */
typedef struct UnkStruct_803AE810 {
    /* 0x000 */ u8 pad_0x000[0x330];
    /* 0x330 */ s32 mBonus[4]; // bonus of each player
    /* 0x340 */ u8 pad_0x340[0x360 - 0x340];
    /* 0x360 */ s32 mShownBonus[4]; // counts up to mBonus
    /* 0x370 */ u8 pad_0x370[0x3C0 - 0x370];
    /* 0x3C0 */ s32 unk_0x3C0[17]; // sprite ids
    /* 0x404 */ u8 pad_0x404[0x438 - 0x404];
    /* 0x438 */ s32 mFinishedCount;
    /* 0x43C */ u8 pad_0x43C[0x450 - 0x43C];
    /* 0x450 */ s32 unk_0x450; // picks the bonus table
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 pad_0x458[0x4AC - 0x458];
    /* 0x4AC */ u8 unk_0x4AC[17]; // selected slots
    /* 0x4BD */ u8 pad_0x4BD[0x4C1 - 0x4BD];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 pad_0x4C2[0x4C8 - 0x4C2];
    /* 0x4C8 */ u8 mLastSelected; // 0xFF: none
} UnkStruct_803AE810;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 pad_0x000[0x160];
    /* 0x160 */ s32 unk_0x160[4]; // points of each player
} UnkStruct_80529DEC;

#pragma cplusplus on
extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053AF80; /* sound manager */
/* bonus of each rank */
extern const s32 lbl_804763C0[4];
extern const s32 lbl_804763D0[3];
extern const s32 lbl_80543388[2];

void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803AE810(UnkStruct_803AE810* self);
}

void fn_803AE810(UnkStruct_803AE810* self) {
    s32 finished = 0;
    s32 selected = 0;
    u8 hasPoints = FALSE;
    s32 best = 0;

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (lbl_80529DEC.unk_0x160[i] != 0) {
            hasPoints = TRUE;
            break;
        }
    }

    if (hasPoints) {
        s32 points[4];
        s32 isRanked[4];
        s32 rank = 0;

        for (s32 i = 0; i < self->mPlayerCount; i++) {
            isRanked[i] = FALSE;
            points[i] = lbl_80529DEC.unk_0x160[i];
        }

        while (TRUE) {
            s32 max = -1;
            for (s32 i = 0; i < self->mPlayerCount; i++) {
                if (!isRanked[i] && max < points[i]) {
                    max = points[i];
                }
            }

            s32 tied = 0;
            for (s32 i = 0; i < self->mPlayerCount; i++) {
                if (!isRanked[i] && max == points[i]) {
                    if (points[i] == 0) {
                        self->mBonus[i] = 0;
                    } else {
                        switch (self->unk_0x450) {
                            case 0:
                                self->mBonus[i] = lbl_804763C0[rank];
                                break;
                            case 1:
                                self->mBonus[i] = lbl_804763D0[rank];
                                break;
                            case 2:
                                self->mBonus[i] = lbl_80543388[rank];
                                break;
                        }
                    }
                    tied++;
                    isRanked[i] = TRUE;
                }
            }
            rank += tied;
            if (rank >= self->mPlayerCount) {
                break;
            }
        }
    } else {
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            self->mBonus[i] = 0;
        }
    }

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (self->mShownBonus[i] < self->mBonus[i]) {
            self->mShownBonus[i] += 2;
        }
        if (self->mShownBonus[i] >= self->mBonus[i]) {
            self->mShownBonus[i] = self->mBonus[i];
            finished++;
        }
    }

    if (finished >= self->mPlayerCount) {
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            if (best < self->mBonus[i]) {
                best = self->mBonus[i];
                self->mLastSelected = 0;
                self->unk_0x4AC[self->mLastSelected] = i;
            } else if (best > 0 && best == self->mBonus[i]) {
                self->mLastSelected++;
                self->unk_0x4AC[self->mLastSelected] = i;
            }
        }
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            if (self->mLastSelected != 0xFF && i == self->unk_0x4AC[selected]) {
                self->unk_0x3C0[i] = 0x3E;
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
        self->mFinishedCount = 0;
        self->mState = 17;
    } else {
        if (finished != self->mFinishedCount) {
            self->mFinishedCount = finished;
            fn_80458880(lbl_8053AF80, 0x10, -1);
        }
        fn_80458880(lbl_8053AF80, 0xE, -1);
    }
}
