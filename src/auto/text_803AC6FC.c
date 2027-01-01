// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on

struct Vec3f {
    Vec3f(f32 x, f32 y, f32 z) {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct TBox2 {
    f32 getWidth() const { return x1 - x0; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

struct J2DPane {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ TBox2 mBounds;
    /* 0x30 */ TBox2 mGlobalBounds;
};

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
};

/* same object as in text_803A9830.c and text_803ADC0C.c */
struct UnkStruct_8053ADA0 {
    /* 0x000 */ u8 unk_0x000[0x158];
    /* 0x158 */ J2DPane* unk_0x158[4];
    /* 0x168 */ u8 unk_0x168[0x1A8 - 0x168];
    /* 0x1A8 */ JPABaseEmitter* unk_0x1A8[4]; // one per player, while its score counts up
    /* 0x1B8 */ u8 unk_0x1B8[0x320 - 0x1B8];
    /* 0x320 */ s32 mShownScores[4];
    /* 0x330 */ u8 unk_0x330[0x3C0 - 0x330];
    /* 0x3C0 */ s32 unk_0x3C0[16]; // sprite ids
    /* 0x400 */ u8 unk_0x400[0x438 - 0x400];
    /* 0x438 */ s32 mFinishedCount;
    /* 0x43C */ u8 unk_0x43C[0x454 - 0x43C];
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 unk_0x458[0x4AC - 0x458];
    /* 0x4AC */ u8 mWinners[4];
    /* 0x4B0 */ u8 unk_0x4B0[0x4C1 - 0x4B0];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 unk_0x4C2[0x4C8 - 0x4C2];
    /* 0x4C8 */ u8 mLastWinner; // last used index of mWinners, 0xFF if there is none
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x150];
    /* 0x150 */ s32 unk_0x150[4]; // score of each player
    /* 0x160 */ u8 unk_0x160[0x354 - 0x160];
}; // size 0x354

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053AF80;
extern const f32 lbl_805433C8; // 0.0f
extern const f32 lbl_805433D4; // 1.0f
extern const f32 lbl_805433E8; // 0.5f

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803AC6FC(UnkStruct_8053ADA0* self);
}

void fn_803AC6FC(UnkStruct_8053ADA0* self) {
    s32 finished = 0;
    s32 best = -999999;
    s32 winner = 0;

    for (s32 i = 0; i < self->mPlayerCount; i++) {
        if (self->mShownScores[i] < lbl_80529DEC.unk_0x150[i]) {
            if (self->unk_0x1A8[i] == 0) {
                J2DPane* pane = self->unk_0x158[i];
                f32 width = pane->mBounds.getWidth();
                Vec3f pos(width * lbl_805433E8 + pane->mGlobalBounds.x0, lbl_805433C8, lbl_805433C8);
                self->unk_0x1A8[i] = fn_8013CC50(0, &pos, 0x3DD, 0, 0, 0, 0, 1, lbl_805433D4);
            }
            self->mShownScores[i] += 2;
            if (self->mShownScores[i] >= lbl_80529DEC.unk_0x150[i]) {
                JPABaseEmitter* emitter = self->unk_0x1A8[i];
                if (emitter != 0) {
                    emitter->mFlags |= 1;
                    emitter->unk_0x24 = 1;
                    self->unk_0x1A8[i] = 0;
                }
                self->mShownScores[i] = lbl_80529DEC.unk_0x150[i];
                finished++;
            }
        } else if (self->mShownScores[i] > lbl_80529DEC.unk_0x150[i]) {
            self->mShownScores[i] -= 2;
            if (self->mShownScores[i] <= lbl_80529DEC.unk_0x150[i]) {
                self->mShownScores[i] = lbl_80529DEC.unk_0x150[i];
                finished++;
            }
        } else {
            finished++;
        }
    }

    if (finished >= self->mPlayerCount) {
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            s32 score = lbl_80529DEC.unk_0x150[i];
            if (best < score) {
                self->mLastWinner = 0;
                best = score;
                self->mWinners[self->mLastWinner] = i;
            } else if (best == score) {
                self->mLastWinner++;
                self->mWinners[self->mLastWinner] = i;
            }
        }
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            if (self->mLastWinner != 0xFF && i == self->mWinners[winner]) {
                self->unk_0x3C0[i] = 0x3E;
                if (self->mLastWinner > winner) {
                    winner++;
                }
            }
        }
        if (self->mLastWinner != 0xFF) {
            fn_80458880(lbl_8053AF80, 0xF, -1);
            fn_80458880(lbl_8053AF80, 0x2A, -1);
        } else {
            fn_80458880(lbl_8053AF80, 0x2D, -1);
        }
        self->mFinishedCount = 0;
        self->mState = 0x1E;
    } else {
        if (finished != self->mFinishedCount) {
            self->mFinishedCount = finished;
            fn_80458880(lbl_8053AF80, 0x10, -1);
        }
        fn_80458880(lbl_8053AF80, 0xE, -1);
    }
}
