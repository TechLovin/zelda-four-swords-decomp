// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_803477DC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C; // 0: the actor is removed
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 mHoleX; // center of the tile the actor falls into
    /* 0x238 */ f32 mHoleY;
    /* 0x23C */ u8 unk_0x23C[0x24C - 0x23C];
    /* 0x24C */ s32 unk_0x24C;
} UnkActor_803477DC;

extern const f32 lbl_80542438; // 0.0f
extern const f32 lbl_8054243C; // 1.0f
extern const f32 lbl_8054245C; // 8.0f

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_803477DC* actor, u32 soundId, s32 arg2);
BOOL fn_801F15BC(void* self, s32 layer, const Vec3f* pos);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_802DE9A0(void);
u8 fn_802DEB58(void);

static inline void startFalling(UnkActor_803477DC* self) {
    self->mHoleX = lbl_8054245C + ((u16)self->mPos.x & ~0xF);
    self->mHoleY = lbl_8054245C + ((u16)self->mPos.y & ~0xF);
    self->unk_0x24C = 0x400;
    self->mState = 3;
    self->mVelocity.x = lbl_80542438;
    self->mVelocity.y = lbl_80542438;
    self->mVelocity.z = lbl_80542438;
}

BOOL fn_803477DC(UnkActor_803477DC* self, s32 layer, const Vec3f* pos) {
    s32 type = fn_8022461C(pos, layer);

    if (type == 0x4C || type == 0x4D || type == 0x4E || type == 0x4F) {
        return FALSE;
    }

    if (type == 3) {
        if (self->mPos.z <= lbl_80542438) {
            f32 tileX;
            f32 tileY;

            tileX = (s32)self->mPos.x & 0xFFF0;
            self->mHoleX = lbl_8054245C + tileX;
            tileY = (s32)self->mPos.y & 0xFFF0;
            self->mHoleY = lbl_8054245C + tileY;
            self->unk_0x24C = 0x400;
            self->mState = 3;
            self->mVelocity.x = lbl_80542438;
            self->mVelocity.y = lbl_80542438;
            self->mVelocity.z = lbl_80542438;
        }
        return FALSE;
    }

    if (type == 0xD || type == 0x3A) {
        if (self->mPos.z <= lbl_80542438) {
            fn_8013CC50(self->mLayer, &self->mPos, 0x3D0, 0, 1, NULL, NULL, 1, lbl_8054243C);
            fn_801F0E34(self, 0x30022, 0);
            self->unk_0x11C = 0;
        }
        return FALSE;
    }

    if (type == 0xE) {
        if (self->mPos.z <= lbl_80542438) {
            if (fn_802DE9A0()) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x2A9, -1, 1, NULL, NULL, 1, lbl_8054243C);
                fn_8013CC50(self->mLayer, &self->mPos, 0x2AA, -1, 0, NULL, NULL, 1, lbl_8054243C);
                fn_801F0E34(self, 0x5005F, 0);
                self->unk_0x11C = 0;
            } else if (fn_802DEB58()) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x45E, -1, 1, NULL, NULL, 1, lbl_8054243C);
                fn_8013CC50(self->mLayer, &self->mPos, 0x45F, 0, 0, NULL, NULL, 1, lbl_8054243C);
                fn_801F0E34(self, 0x5003F, 0);
            } else {
                startFalling(self);
            }
        }
        return FALSE;
    }

    if (type == 0x39) {
        return FALSE;
    }
    return fn_801F15BC(self, layer, pos);
}
