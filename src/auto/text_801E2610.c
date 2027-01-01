// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x94 - 0x18];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x194 - 0x96];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x2BC - 0x250];
    /* 0x2BC */ s32 mChildId;
    /* 0x2C0 */ s32 unk_0x2C0;
} UnkActor;

extern u8 lbl_8053AC30;

void fn_801CB688(s32 layer, const Vec3f* pos, s32 arg2, s32 arg3);
void fn_801E1594(UnkActor* self, s32 state);
u8 fn_801E1CF8(UnkActor* self);
u8 fn_801E1D7C(UnkActor* self);
u8 fn_801E1DE8(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);
u8 fn_80235310(s32 player);
u8 fn_80235448(s32 player);
void fn_802379E4(s32 player, const Vec3f* pos);
s32 fn_8023B6CC(s32 player);

static inline BOOL isFlag(const UnkActor* self, u32 flag) {
    return self->mFlags & flag;
}

static inline void releaseChild(UnkActor* self) {
    self->mFlags &= ~0x100000;
    if (!(self->mFlags & 0x80000) && self->mChildId >= 0) {
        UnkActor* child;

        fn_801F0E34(self, 0x5001A, 0);
        child = fn_801F666C(fn_801F856C(), self->mChildId);
        if (child != NULL) {
            child->unk_0x094 = 0;
            child->unk_0x194 = 0;
        }
        self->mChildId = -1;
        self->unk_0x2C0 = 0;
        self->mFlags &= ~0x8000;
    }
}

s32 fn_801E2610(UnkActor* self) {
    s32 result = FALSE;
    s32 player = fn_801F285C(self, NULL, NULL, 1, -1);

    if (player >= 0) {
        if (fn_801E1CF8(self) && (fn_80235448(player) || fn_80235310(player))) {
            fn_801CB688(self->mLayer, &self->mPos, 0, 0);
            if (self->mState == 12 && self->mStateTimer >= 6 && !fn_801E1DE8(self)) {
                fn_801E1594(self, 13);
            } else if (fn_801E1CF8(self) && !(self->mFlags & 0x10000)) {
                self->mFlags |= 0x10000;
                fn_801F0E34(self, 0x4003D, 0);
                if (++lbl_8053AC30 >= 5) {
                    lbl_8053AC30 = 0;
                }
                releaseChild(self);
            }
            result = TRUE;
        } else if (fn_801E1D7C(self)) {
            s32 i;

            for (i = 0; i < 4; i++) {
                if (i == fn_801F285C(self, NULL, NULL, 1, i)) {
                    fn_8023B6CC(i);
                    fn_802379E4(i, &self->mPos);
                }
            }
            if (self->mState == 12 && self->mStateTimer >= 6 && !fn_801E1DE8(self)) {
                fn_801E1594(self, 13);
            }
            result = TRUE;
        }
    }
    return result;
}
