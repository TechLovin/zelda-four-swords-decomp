// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_80217484 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkStruct_80217484;

typedef struct UnkStruct_8021BA30 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s16 unk_0x10;
} UnkStruct_8021BA30;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x110 - 0x48];
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ u8 unk_0x114[0x230 - 0x114];
    /* 0x230 */ s32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; // countdown
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2A8 - 0x25C];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC[0x338 - 0x2AC];
    /* 0x338 */ s32 unk_0x338; // target player, -1 if none
    /* 0x33C */ s16 mAngle;
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ s32 unk_0x344;
    /* 0x348 */ u8 unk_0x348;
    /* 0x349 */ u8 unk_0x349;
    /* 0x34A */ u8 unk_0x34A[0x350 - 0x34A];
    /* 0x350 */ s32 unk_0x350; // index into lbl_8046A238
    /* 0x354 */ u8 unk_0x354[0x368 - 0x354];
    /* 0x368 */ UnkStruct_80217484 unk_0x368;
    /* 0x374 */ UnkStruct_8021BA30 unk_0x374;
} UnkActor;

typedef struct UnkStruct_8046A238 {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkStruct_8046A238; // size 0x14

extern const UnkStruct_8046A238 lbl_8046A238[4];
extern const f32 lbl_8053F860; // 0.0f

s32 fn_801D0280(UnkActor* self, s32 idx); /* angle to the target */
void fn_80217484(UnkStruct_80217484* self);
void fn_8021BA30(UnkStruct_8021BA30* self, s16 arg1);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_80205E0C(UnkActor* self, s32 state) {
    if (state == 7) {
        switch (self->mState) {
            case 3:
            case 4:
                return;
        }
    }

    switch (self->mState) {
        case 1:
        case 2:
        case 3:
            self->unk_0x230 &= ~0x1000;
            break;
    }

    switch (state) {
        case 0:
            self->unk_0x340 = -1;
            self->unk_0x338 = -1;
            self->unk_0x258 = lbl_8053F860;
            self->unk_0x2A8 = 0;
            fn_80217484(&self->unk_0x368);
            break;
        case 2:
            self->unk_0x340 = -1;
            self->unk_0x348 = 30;
            self->unk_0x258 = lbl_8046A238[self->unk_0x350].unk_0x00;
            self->unk_0x2A8 = 0;
            self->unk_0x230 |= 0x1000;
            break;
        case 1:
            self->unk_0x349 = 30;
            self->unk_0x258 = lbl_8046A238[self->unk_0x350].unk_0x04;
            self->unk_0x230 |= 0x1000;
            break;
        case 3:
            self->unk_0x340 = -1;
            self->unk_0x338 = -1;
            self->unk_0x254 = lbl_8053F860;
            self->unk_0x258 = lbl_8053F860;
            Vec3f_set(&self->mVelocity, lbl_8053F860, lbl_8053F860, lbl_8053F860);
            self->unk_0x2A8 = 0;
            self->unk_0x230 |= 0x1000;
            break;
        case 4:
            self->unk_0x110 = -1;
            break;
        case 5:
            self->unk_0x340 = -1;
            self->unk_0x338 = -1;
            self->unk_0x2A8 = 0;
            break;
        case 6:
            self->unk_0x340 = -1;
            self->unk_0x348 = 30;
            self->unk_0x258 = lbl_8046A238[self->unk_0x350].unk_0x00;
            self->unk_0x2A8 = 0;
            self->mAngle = fn_801D0280(self, self->unk_0x338) - 0x8000;
            break;
        case 7:
            self->unk_0x340 = -1;
            self->unk_0x338 = -1;
            self->unk_0x254 = lbl_8053F860;
            self->unk_0x258 = lbl_8053F860;
            self->unk_0x2A8 = 0;
            break;
        case 8:
            self->unk_0x340 = -1;
            self->unk_0x338 = -1;
            self->unk_0x258 = lbl_8046A238[self->unk_0x350].unk_0x00;
            self->unk_0x2A8 = 0;
            fn_8021BA30(&self->unk_0x374, self->mAngle);
            break;
        case 9:
            if (self->mState != 8) {
                self->unk_0x340 = -1;
                self->unk_0x338 = -1;
                self->unk_0x258 = lbl_8046A238[self->unk_0x350].unk_0x00;
                self->unk_0x2A8 = 0;
                fn_8021BA30(&self->unk_0x374, self->mAngle);
            }
            break;
    }

    self->unk_0x24C = 0;
    self->mState = state;
}
