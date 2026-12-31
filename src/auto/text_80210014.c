// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor_80210014 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ UnkBox unk_0x60;
    /* 0x070 */ UnkBox unk_0x70;
    /* 0x080 */ u8 unk_0x080[0x98 - 0x80];
    /* 0x098 */ s32 mDirection; /* 0-3 */
    /* 0x09C */ u8 unk_0x09C[0x11C - 0x9C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x248 - 0x11D];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x2AC - 0x250];
    /* 0x2AC */ s32 mFlagIndex;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ UnkEffect* mEffect;
} UnkActor_80210014;

extern const f32 lbl_8053FAA4; /* 0.0f */
extern const f32 lbl_8053FAA8;
extern const f32 lbl_8053FAAC;

s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_80210990(UnkActor_80210014* self, s32 direction, UnkBox* box);
u8 fn_80210A6C(UnkActor_80210014* self);
f32 fn_80210AF8(s32 index); /* y offset */
f32 fn_80210B34(s32 index); /* x offset */
void* fn_80341CB0(s32 layer, const Vec3f* pos);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
void fn_801F3668(UnkActor_80210014* self);
u8 fn_8013CB44(UnkEffect* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
void fn_801F0E34(UnkActor_80210014* actor, u32 soundId, s32 arg2);

static inline void UnkBox_copy(UnkBox* self, const UnkBox* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkActor_setState(UnkActor_80210014* self, s32 state) {
    self->mStateTimer = 0;
    self->mState = state;
}

void fn_80210014(UnkActor_80210014* self) {
    Vec3f pos;
    s32 flag;

    switch (self->mState) {
    case 0:
        if (self->mStateTimer >= 60) {
            UnkActor_setState(self, 1);
        }
        break;
    case 1:
        if (lbl_8053FAA8 != self->mScale.x) {
            fn_801CD950(&self->mScale.x, lbl_8053FAA8, lbl_8053FAAC);
            self->mScale.y = self->mScale.x;
            self->mScale.z = self->mScale.x;
            fn_80210990(self, self->mDirection, &self->unk_0x60);
            UnkBox_copy(&self->unk_0x70, &self->unk_0x60);
        } else {
            UnkActor_setState(self, 2);
        }
        break;
    case 2:
        if (fn_80210A6C(self)) {
            fn_80341CB0(self->mLayer, &self->mPos);
            flag = self->mFlagIndex;
            if (flag != 0) {
                fn_802D8050(fn_802D6A9C(), flag, 1, 0xFF);
            }
            fn_801F3668(self);
        }
        break;
    }

    if (self->unk_0x11C != 0) {
        Vec3f_set(&pos, self->mPos.x + self->mScale.x * fn_80210B34(self->mDirection),
                  self->mPos.y + self->mScale.y * fn_80210AF8(self->mDirection), lbl_8053FAA4);
        fn_8013CB44(self->mEffect, &pos, 0, 2, 1);
        fn_801F0E34(self, 0x50026, 0);
    }
}
