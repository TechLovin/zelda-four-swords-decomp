// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x268 - 0x234];
    /* 0x268 */ UnkEffect* mEffect;
} UnkActor;

extern const f32 lbl_80541A20;
extern const f32 lbl_80541A24;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

BOOL fn_8031EA3C(UnkActor* self, s32 layer, UnkPos* pos) {
    s32 type = fn_8022461C(pos, layer);

    if (type == 12 || type == 3 || type == 14) {
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80541A20;
        self->mState = 2;
        return FALSE;
    }
    if (type == 13) {
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80541A20;
        if (self->mEffect == NULL) {
            self->mEffect = fn_8013CC50(self->mLayer, &self->mPos, 0x3D0, 0, 0, NULL, NULL, 1, lbl_80541A24);
            fn_801F0E34(self, 0x30022, 0);
        }
        self->mState = 3;
        return FALSE;
    }
    return type != 0;
}
