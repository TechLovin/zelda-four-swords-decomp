// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

/* same object as in text_801BFD08.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C; /* frames spent in the state */
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ u8 anim[0x2A8 - 0x270]; /* AnimPlayer */
    /* 0x2A8 */ s32 unk_0x2A8;          /* target player, -1: none */
    /* 0x2AC */ u8 unk_0x2AC[0x2B2 - 0x2AC];
    /* 0x2B2 */ s16 mAngle;
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B8 */ Vec2f mTargetPos;
    /* 0x2C0 */ Vec2f unk_0x2C0;
    /* 0x2C8 */ Vec2f unk_0x2C8; /* extra velocity, fades out in state 5 */
} UnkActor;

extern const f32 lbl_8053ED34; /* 0.0f */
extern const f32 lbl_8053ED68; /* 4.5f */

s32 fn_801CD664(s32 max);                 /* random integer in [0, max) */
s32 fn_801D0280(UnkActor* self, s32 idx); /* angle to the target */
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
Vec2f* fn_8023E724(s32 player); /* the player's position */

void fn_801C0438(UnkActor* self, s32 state) {
    Vec2f* playerPos;

    switch (state) {
        case 0:
            self->unk_0x250 = fn_801CD664(55) + 6;
            self->unk_0x2A8 = -1;
            fn_801D22DC((AnimPlayer*)self->anim, 0, 0, 0);
            break;
        case 1:
            fn_801D22A0((AnimPlayer*)self->anim, 1, 2);
            if (self->mState != 6) {
                fn_801F0E34(self, 0x400AA, 0);
            }
            break;
        case 2:
            if (self->mFlags & 0x4000) {
                self->unk_0x250 = fn_801CD664(421) + 180;
            } else {
                self->unk_0x250 = fn_801CD664(181) + 120;
            }
            fn_801D22A0((AnimPlayer*)self->anim, 1, 2);
            self->mTargetPos.x = self->mPos.x;
            self->mTargetPos.y = self->mPos.y;
            if (self->unk_0x2A8 >= 0) {
                playerPos = fn_8023E724(self->unk_0x2A8);
                self->unk_0x2C0.x = playerPos->x;
                self->unk_0x2C0.y = playerPos->y;
            } else {
                self->unk_0x2C0.x = self->unk_0x24.x;
                self->unk_0x2C0.y = self->unk_0x24.y;
            }
            break;
        case 3:
            fn_801D22A0((AnimPlayer*)self->anim, 1, 2);
            self->unk_0x258 = lbl_8053ED34;
            self->mSpeed = lbl_8053ED34;
            break;
        case 4:
            fn_801D22A0((AnimPlayer*)self->anim, 1, 2);
            self->unk_0x258 = lbl_8053ED68;
            self->mAngle = fn_801D0280(self, self->unk_0x2A8);
            break;
        case 5:
            fn_801D22A0((AnimPlayer*)self->anim, 1, 2);
            self->mTargetPos.x = self->mPos.x;
            self->mTargetPos.y = self->mPos.y;
            playerPos = fn_8023E724(self->unk_0x2A8);
            self->unk_0x2C0.x = playerPos->x;
            self->unk_0x2C0.y = playerPos->y;
            self->unk_0x2C8.x = self->mVelocity.x;
            self->unk_0x2C8.y = self->mVelocity.y;
            break;
        case 6:
            self->unk_0x2A8 = -1;
            fn_801D22A0((AnimPlayer*)self->anim, 1, 2);
            break;
    }
    self->unk_0x24C = 0;
    self->mState = state;
}
