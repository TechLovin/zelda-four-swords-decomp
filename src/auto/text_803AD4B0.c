// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

/* same object as in text_803AC6FC.c */
struct UnkStruct_8053ADA0 {
    /* 0x000 */ u8 unk_0x000[0x3A0];
    /* 0x3A0 */ s32 mShownPenalties[8];
    /* 0x3C0 */ s32 unk_0x3C0[16]; // sprite ids
    /* 0x400 */ u8 unk_0x400[0x438 - 0x400];
    /* 0x438 */ s32 mFinishedCount;
    /* 0x43C */ u8 unk_0x43C[0x440 - 0x43C];
    /* 0x440 */ s32 mTimer;
    /* 0x444 */ u8 unk_0x444[0x454 - 0x444];
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 unk_0x458[0x4AC - 0x458];
    /* 0x4AC */ u8 mSelected[12];
    /* 0x4B8 */ u8 mVotes[9]; // player chosen by each player
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 unk_0x4C2[0x4C8 - 0x4C2];
    /* 0x4C8 */ u8 mLastSelected; // last used index of mSelected, 0xFF if there is none
    /* 0x4C9 */ u8 unk_0x4C9[0x4DB - 0x4C9];
    /* 0x4DB */ u8 mSelectedMask;
};

extern "C" {
extern void* lbl_8053AF80;

void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803AD4B0(UnkStruct_8053ADA0* self);
}

void fn_803AD4B0(UnkStruct_8053ADA0* self) {
    u8 counts[4];
    s32 penalties[4];
    s32 finished = 0;
    s32 selected = 0;
    s32 lowest = 0;

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        counts[i] = 0;
    }
    for (s32 i = 0; i < self->mPlayerCount; i++) {
        counts[self->mVotes[i]]++;
    }
    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (counts[i] == 3) {
            penalties[i] = -500;
        } else if (counts[i] == 2) {
            penalties[i] = -300;
        } else if (counts[i] == 1) {
            penalties[i] = -100;
        } else {
            penalties[i] = 0;
        }
    }

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (self->mShownPenalties[i] > penalties[i]) {
            self->mShownPenalties[i] -= 2;
        }
        if (self->mShownPenalties[i] <= penalties[i]) {
            self->mShownPenalties[i] = penalties[i];
            finished++;
        }
    }

    if (finished >= self->mPlayerCount) {
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            if (lowest > penalties[i]) {
                self->mLastSelected = 0;
                lowest = penalties[i];
                self->mSelected[self->mLastSelected] = i;
            } else if (lowest < 0 && lowest == penalties[i]) {
                self->mLastSelected++;
                self->mSelected[self->mLastSelected] = i;
            }
        }
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            if (self->mLastSelected != 0xFF && i == self->mSelected[selected]) {
                self->unk_0x3C0[i] = 0x3E;
                self->mSelectedMask |= (u8)(1 << i);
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
        self->mTimer = 150;
        self->mState = 0x18;
    } else {
        if (finished != self->mFinishedCount) {
            self->mFinishedCount = finished;
            fn_80458880(lbl_8053AF80, 0x10, -1);
        }
        fn_80458880(lbl_8053AF80, 0xE, -1);
    }
}
