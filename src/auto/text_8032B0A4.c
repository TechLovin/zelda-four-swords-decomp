// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_8032B0A4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x94 - 0x48];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x24C - 0x23C];
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x268 - 0x250];
    /* 0x268 */ s32 unk_0x268;
} UnkActor_8032B0A4;

extern const f32 lbl_80541D88; /* 0.0f */
extern const f32 lbl_80541D90;
extern const f32 lbl_80541D98;
extern const f32 lbl_80541D9C;
extern const f32 lbl_80541DA0;
extern const f32 lbl_80541DA4;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_8032B0A4* actor, u32 soundId, s32 arg2);
u16 fn_8022461C(const Vec3f* pos, s32 layer);
u8 fn_802DE9A0(void);
u8 fn_802DEB58(void);

BOOL fn_8032B0A4(UnkActor_8032B0A4* self) {
    s32 type;
    u16 effectId;
    u16 effectId2;

    if (self->unk_0x094 == 0x23 || self->unk_0x094 == 0x24) {
        return FALSE;
    }
    if (self->mPos.z > lbl_80541D98) {
        return FALSE;
    }

    type = fn_8022461C(&self->mPos, self->mLayer);
    if (type == 3) {
        self->mTimer = 0x3FF;
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80541D88;
        self->mState = 5;
        return TRUE;
    } else if (type == 14) {
        self->mTimer = 0x3FF;
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80541D88;
        self->unk_0x238 = lbl_80541D88;
        if (self->mState != 5) {
            self->mState = 5;
            if (fn_802DE9A0() == TRUE) {
                effectId = 0x2A9;
                effectId2 = 0x2AA;
                fn_801F0E34(self, 0x50040, 0);
            } else if (fn_802DEB58() == TRUE) {
                effectId = 0x45E;
                effectId2 = 0x45F;
                fn_801F0E34(self, 0x5003F, 0);
            } else {
                return TRUE;
            }
            if (self->unk_0x268 < 4) {
                fn_8013CC50(self->mLayer, &self->mPos, effectId, -1, 1, NULL, NULL, 1, lbl_80541D9C);
                fn_8013CC50(self->mLayer, &self->mPos, effectId2, 0, 0, NULL, NULL, 1, lbl_80541D9C);
            } else if (self->unk_0x268 < 8) {
                fn_8013CC50(self->mLayer, &self->mPos, effectId, -1, 1, NULL, NULL, 1, lbl_80541D90);
                fn_8013CC50(self->mLayer, &self->mPos, effectId2, 0, 0, NULL, NULL, 1, lbl_80541D90);
            } else {
                fn_8013CC50(self->mLayer, &self->mPos, effectId, -1, 1, NULL, NULL, 1, lbl_80541DA0);
                fn_8013CC50(self->mLayer, &self->mPos, effectId2, 0, 0, NULL, NULL, 1, lbl_80541DA0);
            }
        }
        return TRUE;
    } else if (type == 13) {
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80541D88;
        self->mVelocity.z = lbl_80541DA4;
        self->unk_0x238 = lbl_80541D90;
        if (self->mState != 6) {
            self->mTimer = 30;
            if (self->unk_0x268 < 4) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x3D0, 0, 1, NULL, NULL, 1, lbl_80541D9C);
            } else if (self->unk_0x268 < 8) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x3D0, 0, 1, NULL, NULL, 1, lbl_80541D90);
            } else {
                fn_8013CC50(self->mLayer, &self->mPos, 0x3D0, 0, 1, NULL, NULL, 1, lbl_80541DA0);
            }
            fn_801F0E34(self, 0x30022, 0);
        }
        self->mState = 6;
        return TRUE;
    }
    return FALSE;
}
