// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkActor_8020C6E8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; // countdown
    /* 0x254 */ u8 unk_0x254[0x258 - 0x254];
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2A8 - 0x25C];
    /* 0x2A8 */ s32 mTargetPlayer; // -1 if none
    /* 0x2AC */ u8 mTargetTimer;
} UnkActor_8020C6E8;

extern f32 lbl_80539D40[]; /* __float_max */
extern const f32 lbl_8053F9F4;
extern const f32 lbl_8053F9F8;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
f32 fn_801D0DA0(UnkActor_8020C6E8* self, s32 player, const Vec3f* pos); /* squared distance */
u8 fn_8022D75C(s32 player);
u8 fn_8022F478(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
u8 fn_8023F264(s32 player);

static inline BOOL isPlayerOnLayer(s32 player, s32 layer) {
    return fn_8023DE58(player) == layer;
}

void fn_8020C6E8(UnkActor_8020C6E8* self) {
    s32 i;
    s32 nearest = -1;

    if (self->unk_0x230 & 0x2000) {
        f32 minDistance = lbl_80539D40[0];

        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && !fn_8022D75C(i) && !fn_8022F478(i)) {
                s32 layer = self->mLayer;
                s32 playerLayer = fn_8023DE58(i);

                if (playerLayer == layer) {
                    f32 distance = fn_801D0DA0(self, i, &self->mPos);

                    if (distance < minDistance) {
                        minDistance = distance;
                        nearest = i;
                    }
                }
            }
        }
    }

    if (self->mState == 2) {
        if (nearest < 0) {
            self->unk_0x250 = fn_801CD664(61) + 40;
            self->unk_0x258 = lbl_8053F9F4;
            self->mTargetPlayer = -1;
            self->mTargetTimer = 0;
            self->unk_0x24C = 0;
            self->mState = 0;
        } else if (self->mTargetTimer == 0) {
            if (self->mTargetPlayer != nearest) {
                self->mTargetPlayer = nearest;
                self->mTargetTimer = 90;
            }
        } else {
            self->mTargetTimer--;
        }
    } else if (nearest >= 0) {
        self->mTargetPlayer = nearest;
        self->mTargetTimer = 90;
        self->unk_0x258 = lbl_8053F9F8;
        self->unk_0x24C = 0;
        self->mState = 2;
    } else {
        self->mTargetTimer = 0;
    }
}
