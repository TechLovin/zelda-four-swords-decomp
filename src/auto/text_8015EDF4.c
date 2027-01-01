// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 mType;
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x114 - 0x9C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x230 - 0x11C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ f32 mScale;
    /* 0x264 */ JPABaseEmitter* mEmitters[4];
} UnkActor;

extern const f32 lbl_8053D59C; /* 1.0f */
extern const f32 lbl_8053D5A0; /* 0.33f */
extern const f32 lbl_8053D5EC; /* 0.0f */
extern const f32 lbl_8053D5F0; /* 0.5f */
extern const f32 lbl_8053D5F4; /* 3.0f */
extern const f32 lbl_8053D618; /* -3.0f */
extern const f32 lbl_8053D61C; /* -8.0f */
extern const f32 lbl_8053D620; /* 8.0f */

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8015DF7C(UnkActor* self);
void fn_8015EA2C(UnkActor* self);

void fn_8015EDF4(UnkActor* self) {
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->mEmitters[0] = NULL;
    self->mEmitters[1] = NULL;
    self->mEmitters[2] = NULL;
    self->mEmitters[3] = NULL;
    self->unk_0x254 = 0;
    self->mVelocity.x = lbl_8053D5EC;
    self->mVelocity.y = lbl_8053D5EC;
    self->mVelocity.z = lbl_8053D5EC;
    self->unk_0x118 = 4;
    self->unk_0x258 = (self->mParams >> 18) & 3;
    self->unk_0x25C = (self->mParams >> 20) & 1;

    if ((self->mParams & 0xFF00) == 0) {
        self->mType = self->mParams & 0xFF;
        self->mDirection = (self->mParams >> 16) & 3;
        if (self->mType == 4 || self->mType == 5) {
            self->mDirection = 3;
        } else {
            self->unk_0x114 = 4;
        }
        self->mScale = lbl_8053D5EC;
        if (self->mType >= 9) {
            self->mType = 0;
        }

        switch (self->mType) {
        case 4:
        case 5:
            if (self->mType == 5) {
                self->mScale = lbl_8053D59C;
            } else {
                self->mScale = lbl_8053D5A0;
            }
            self->mEmitters[3] = fn_8013CC50(self->mLayer, &self->mPos, 0x3E, 0, -1, NULL, NULL, 1, self->mScale);
            self->mEmitters[0] = fn_8013CC50(self->mLayer, &self->mPos, 0x3B, 0, -1, NULL, NULL, 1, self->mScale);
            self->mEmitters[1] = fn_8013CC50(self->mLayer, &self->mPos, 0x3C, 1, 1, NULL, NULL, 1, self->mScale);
            self->mEmitters[2] = fn_8013CC50(self->mLayer, &self->mPos, 0x3D, 1, 1, NULL, NULL, 1, self->mScale);
            self->unk_0x240 = 1;
            self->unk_0x234 = 8;
            self->mState = 0;
            break;
        case 0:
        case 6:
            self->mScale = lbl_8053D59C;
            self->unk_0x240 = 1;
            self->unk_0x234 = 8;
            self->mState = 0;
            break;
        case 1:
            self->mState = 1;
            break;
        case 2:
            self->mState = 2;
            break;
        case 3:
            self->mState = 3;
            break;
        }

        switch (self->mDirection) {
        case 0:
            self->mVelocity.x = lbl_8053D5F4;
            self->mVelocity.y = lbl_8053D5F0;
            self->mVelocity.z = lbl_8053D5EC;
            break;
        case 1:
            self->mVelocity.x = lbl_8053D618;
            self->mVelocity.y = lbl_8053D5F0;
            self->mVelocity.z = lbl_8053D5EC;
            break;
        case 2:
            self->mVelocity.x = lbl_8053D5EC;
            self->mVelocity.y = lbl_8053D5F4;
            self->mVelocity.z = lbl_8053D5EC;
            break;
        case 3:
            self->mVelocity.x = lbl_8053D5EC;
            self->mVelocity.y = lbl_8053D618;
            self->mVelocity.z = lbl_8053D5EC;
            break;
        }
    } else {
        self->unk_0x060 = lbl_8053D61C;
        self->unk_0x064 = lbl_8053D61C;
        self->unk_0x068 = lbl_8053D620;
        self->unk_0x06C = lbl_8053D620;
        self->mType = (self->mParams >> 8) & 0xFF;
        if (self->mType >= 9) {
            self->mType = 1;
        }
        self->unk_0x254 = 1;

        switch (self->mType) {
        case 1:
            self->mState = 6;
            break;
        case 2:
            self->mState = 7;
            break;
        case 3:
            self->mState = 8;
            break;
        }
    }

    self->unk_0x250 = 0;
    fn_8015EA2C(self);
    if (self->unk_0x240 == 0) {
        self->mScale = lbl_8053D5EC;
    }
    if (self->mState != 5 && self->mState != 4) {
        fn_8015DF7C(self);
    }
}
