// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_803AF1B0 {
    /* 0x000 */ u8 pad_0x000[0x330];
    /* 0x330 */ s32 mBonus[8];      // bonus of each player
    /* 0x350 */ s32 mShownBonus[8]; // counts up to mBonus
    /* 0x370 */ u8 pad_0x370[0x390 - 0x370];
    /* 0x390 */ s32 mPoints[12];
    /* 0x3C0 */ s32 unk_0x3C0[17]; // sprite ids
    /* 0x404 */ u8 pad_0x404[0x438 - 0x404];
    /* 0x438 */ s32 mFinishedCount;
    /* 0x43C */ u8 pad_0x43C[0x440 - 0x43C];
    /* 0x440 */ s32 mTimer;
    /* 0x444 */ u8 pad_0x444[0x450 - 0x444];
    /* 0x450 */ s32 unk_0x450; // picks the bonus table
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 pad_0x458[0x4AC - 0x458];
    /* 0x4AC */ u8 unk_0x4AC[17]; // selected slots
    /* 0x4BD */ u8 pad_0x4BD[0x4C1 - 0x4BD];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 pad_0x4C2[0x4C8 - 0x4C2];
    /* 0x4C8 */ u8 mLastSelected; // 0xFF: none
} UnkStruct_803AF1B0;

#pragma cplusplus on
extern "C" {
extern void* lbl_8053AF80; /* sound manager */
/* bonus of each rank */
extern const s32 lbl_804763A4[4];
extern const s32 lbl_804763B4[3];
extern const s32 lbl_80543380[2];

void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803AF1B0(UnkStruct_803AF1B0* self);
}

/* Gives the best players without a rank yet the bonus of rank, returns how many there are */
static inline s32 rankBestPlayers(UnkStruct_803AF1B0* self, s32* isRanked, s32* points, s32 rank) {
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
                        self->mBonus[i] = lbl_804763A4[rank];
                        break;
                    case 1:
                        self->mBonus[i] = lbl_804763B4[rank];
                        break;
                    case 2:
                        self->mBonus[i] = lbl_80543380[rank];
                        break;
                }
            }
            tied++;
            isRanked[i] = TRUE;
        }
    }
    return tied;
}

/* Most points among the players without a rank yet */
static inline s32 getMaxPoints(UnkStruct_803AF1B0* self, s32* isRanked, s32* points) {
    s32 max = -1;

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (!isRanked[i] && max < points[i]) {
            max = points[i];
        }
    }
    return max;
}

/* Gives the players with max points the bonus of rank, returns how many there are */
static inline s32 setRankBonus(UnkStruct_803AF1B0* self, s32* isRanked, s32* points, s32 max, s32 rank) {
    s32 tied = 0;

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (!isRanked[i] && max == points[i]) {
            if (points[i] == 0) {
                self->mBonus[i] = 0;
            } else {
                switch (self->unk_0x450) {
                    case 0:
                        self->mBonus[i] = lbl_804763A4[rank];
                        break;
                    case 1:
                        self->mBonus[i] = lbl_804763B4[rank];
                        break;
                    case 2:
                        self->mBonus[i] = lbl_80543380[rank];
                        break;
                }
            }
            tied++;
            isRanked[i] = TRUE;
        }
    }
    return tied;
}

void fn_803AF1B0(UnkStruct_803AF1B0* self) {
    s32 finished = 0;
    s32 selected = 0;
    u8 hasPoints = FALSE;
    s32 best = 0;

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (self->mPoints[i] != 0) {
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
            points[i] = self->mPoints[i];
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
                                self->mBonus[i] = lbl_804763A4[rank];
                                break;
                            case 1:
                                self->mBonus[i] = lbl_804763B4[rank];
                                break;
                            case 2:
                                self->mBonus[i] = lbl_80543380[rank];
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
            self->mTimer = 60;
        }
        self->mFinishedCount = 0;
        self->mState = 14;
    } else {
        if (finished != self->mFinishedCount) {
            self->mFinishedCount = finished;
            fn_80458880(lbl_8053AF80, 0x10, -1);
        }
        fn_80458880(lbl_8053AF80, 0xE, -1);
    }
}
