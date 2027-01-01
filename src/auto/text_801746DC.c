// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* the parent of the 'SLR4' actor, see text_80175024.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x23C - 0x9C];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 mFrameTimer;
    /* 0x244 */ u8 unk_0x244[0x25C - 0x244];
    /* 0x25C */ s32 unk_0x25C; /* timer of unk_0x274 */
    /* 0x260 */ u8 unk_0x260[0x264 - 0x260];
    /* 0x264 */ s32 mFrameIndex;
    /* 0x268 */ u8 unk_0x268[0x274 - 0x268];
    /* 0x274 */ s32 unk_0x274; /* counts from 0 to 5 */
    /* 0x278 */ u8 unk_0x278[0x280 - 0x278];
    /* 0x280 */ s32 mFrame;
    /* 0x284 */ u8 unk_0x284[0x29C - 0x284];
    /* 0x29C */ s32 mState;
    /* 0x2A0 */ s32 mPrevState;
    /* 0x2A4 */ u8 mAnimDone;
} UnkActor;

/* effect offset per direction */
Vec2f lbl_804A08C0[4] = { { -20.0f, -44.0f }, { 20.0f, -46.0f }, { 4.0f, -42.0f }, { -8.0f, -10.0f } };

/* state 0: 4 frames per direction */
s32 lbl_804A08E0[16] = { 0, 1, 0, 2, 3, 4, 3, 5, 6, 7, 6, 8, 9, 10, 9, 11 };
s32 lbl_804A0920[4] = { 6, 9, 3, 0 }; /* not used here */
s32 lbl_804A0930[4] = { 8, 12, 8, 12 }; /* durations of state 0 */

/* state 1: 8 frames per direction */
s32 lbl_804A0940[32] = {
    12, 13, 14, 13, 12, 15, 16, 15, 17, 18, 19, 18, 17, 20, 21, 20,
    22, 23, 24, 23, 22, 25, 26, 25, 27, 28, 29, 28, 27, 30, 31, 30,
};
s32 lbl_804A09C0[8] = { 15, 5, 5, 3, 15, 5, 5, 3 }; /* not used here */

/* states 2 and 3: 6 frames per direction */
s32 lbl_804A09E0[24] = {
    33, 32, 33, 34, 35, 36, 38, 37, 38, 39, 40, 41, 43, 42, 43, 44, 45, 46, 49, 47, 48, 49, 50, 51,
};
s32 lbl_804A0A40[6] = { 3, 30, 2, 2, 2, 5 }; /* durations of states 2 and 3 */

extern const f32 lbl_8053DAB8;
extern const f32 lbl_8053DAC0;
extern const f32 lbl_8053DAC8;
extern const f32 lbl_8053DB10;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_801746DC(UnkActor* self) {
    if (self->mState != self->mPrevState) {
        self->mPrevState = self->mState;
        self->mAnimDone = 0;
        self->mFrameTimer = 0;
        self->mFrameIndex = 0;
        self->unk_0x274 = 0;
        self->unk_0x25C = 0;
        if (self->mState == 3) {
            self->mFrameIndex = 5;
        }
    }

    switch (self->mState) {
    case 0:
        if (self->mFrameTimer == 0) {
            self->mFrameTimer = lbl_804A0930[self->mFrameIndex];
            self->mFrame = lbl_804A08E0[(self->mDirection << 2) + self->mFrameIndex];
            self->mFrameIndex++;
            self->mFrameIndex &= 3;
        }
        break;
    case 9:
        break;
    case 1:
        if (self->mFrameTimer == 0) {
            /* the original takes the duration from the frame table, not from lbl_804A09C0 */
            self->mFrameTimer = lbl_804A0940[self->mFrameIndex];
            self->mFrame = lbl_804A0940[(self->mDirection << 3) + self->mFrameIndex];
            self->mFrameIndex++;
            self->mFrameIndex &= 7;
            if (self->mFrameIndex == 0) {
                self->mAnimDone = 1;
            }
        }
        break;
    case 2:
        if (self->mFrameTimer == 0) {
            if (self->mFrameIndex >= 6) {
                self->mAnimDone = 1;
                break;
            }
            self->mFrameTimer = lbl_804A0A40[self->mFrameIndex];
            if (self->mLayer >= 8 && self->unk_0x23C == 1) {
                self->mFrameTimer = lbl_8053DAC8 * self->mFrameTimer;
            }
            if (self->mFrameIndex == 1) {
                Vec3f pos;

                self->mFrameTimer += 10;
                pos.x = self->mPos.x;
                pos.y = self->mPos.y;
                pos.z = self->mPos.z;
                pos.x += lbl_804A08C0[self->mDirection].x;
                pos.y += lbl_804A08C0[self->mDirection].y;
                fn_8013CC50(self->mLayer, &pos, 0xCB, 0, 3, NULL, NULL, 1, lbl_8053DAC0);
                fn_8013CC50(self->mLayer, &pos, 0xCC, 0, 3, NULL, NULL, 1, lbl_8053DAC0);
            }
            self->mFrame = lbl_804A09E0[self->mDirection * 6 + self->mFrameIndex];
            self->mFrameIndex++;
            if (self->mFrameIndex == 6) {
                self->mFrameTimer += 15;
            }
            if (self->mFrameIndex == 4) {
                fn_801F0E34(self, 0x4008B, 0);
                switch (self->mDirection) {
                case 0:
                    Vec3f_set(&self->mVelocity, lbl_8053DB10, lbl_8053DAB8, lbl_8053DAB8);
                    break;
                case 1:
                    Vec3f_set(&self->mVelocity, -lbl_8053DB10, lbl_8053DAB8, lbl_8053DAB8);
                    break;
                case 2:
                    Vec3f_set(&self->mVelocity, lbl_8053DAB8, lbl_8053DB10, lbl_8053DAB8);
                    break;
                case 3:
                    Vec3f_set(&self->mVelocity, lbl_8053DAB8, -lbl_8053DB10, lbl_8053DAB8);
                    break;
                }
            }
        }
        if (self->unk_0x25C == 0) {
            self->unk_0x25C = 4;
            self->unk_0x274++;
            if (self->unk_0x274 > 5) {
                self->unk_0x274 = 0;
            }
        }
        break;
    case 3:
        if (self->mFrameTimer == 0) {
            if (self->mFrameIndex <= 0) {
                self->mAnimDone = 1;
                break;
            }
            self->mFrameTimer = lbl_804A0A40[self->mFrameIndex];
            self->mFrame = lbl_804A09E0[self->mDirection * 6 + self->mFrameIndex];
            self->mFrameIndex--;
        }
        if (self->unk_0x25C == 0) {
            self->unk_0x25C = (6 - self->mFrameIndex) * 2;
            self->unk_0x274++;
            if (self->unk_0x274 > 5) {
                self->unk_0x274 = 0;
            }
        }
        break;
    }
}
