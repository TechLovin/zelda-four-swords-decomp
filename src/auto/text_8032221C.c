// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene {
    /* 0x000 */ u8 unk_0x0[0x170];
    /* 0x170 */ u8 unk_0x170;
    /* 0x171 */ u8 unk_0x171;
} UnkScene;

/* same object as in text_80322F44.c */
typedef struct UnkActor_8032221C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x274 - 0x48];
    /* 0x274 */ s32 unk_0x274; /* set on tile types 0x10-0x17 */
    /* 0x278 */ u8 unk_0x278[0x2A8 - 0x278];
    /* 0x2A8 */ s32 mIsFalling;
    /* 0x2AC */ u8 unk_0x2AC; /* reacted to the ground */
    /* 0x2AD */ u8 unk_0x2AD[0x2B8 - 0x2AD];
    /* 0x2B8 */ f32 mHoleX; /* center of the tile the actor falls into */
    /* 0x2BC */ f32 mHoleY;
} UnkActor_8032221C;

extern const f32 lbl_80541AD8; /* 0.1f */
extern const f32 lbl_80541ADC; /* 8.0f */
extern const f32 lbl_80541AE0; /* 0.0f */
extern const f32 lbl_80541AE4; /* 2.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_8032221C* actor, u32 soundId, s32 arg2);
void fn_801F3668(void* actor);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);
u8 fn_802DE9A0(void);
u8 fn_802DEB58(void);

/* the center of the tile at a position */
static inline void setHole(UnkActor_8032221C* self, f32 x, f32 y) {
    self->mHoleX = lbl_80541ADC + ((s32)x & 0xFFF0);
    self->mHoleY = lbl_80541ADC + ((s32)y & 0xFFF0);
}

static inline void startFalling(UnkActor_8032221C* self, const Vec3f* pos) {
    f32 x = pos->x;
    f32 y = pos->y;

    self->mHoleX = lbl_80541ADC + ((s32)x & 0xFFF0);
    self->mHoleY = lbl_80541ADC + ((s32)y & 0xFFF0);
    self->mIsFalling = 1;
    self->unk_0x2AC = 1;
    self->mPos.z = lbl_80541AE0;
    self->mVelocity.x = lbl_80541AE0;
    self->mVelocity.y = lbl_80541AE0;
    self->mVelocity.z = lbl_80541AE0;
}

BOOL fn_8032221C(UnkActor_8032221C* self, int layer, const Vec3f* pos) {
    u16 effectId2;
    u16 effectId;
    s32 type = fn_8022461C(pos, layer);

    fn_80226850(pos, layer);
    if (type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13 || type == 0x14 || type == 0x15 || type == 0x16 ||
        type == 0x17) {
        self->unk_0x274 = 1;
        return FALSE;
    }

    if (self->mIsFalling == 0 && type == 3) {
        if (self->mPos.z < lbl_80541AD8) {
            u16 x = pos->x;
            u16 y = pos->y;

            self->mHoleX = lbl_80541ADC + (x & ~0xF);
            self->mHoleY = lbl_80541ADC + (y & ~0xF);
            self->mIsFalling = 1;
            self->mPos.z = lbl_80541AE0;
            self->mVelocity.x = lbl_80541AE0;
            self->mVelocity.y = lbl_80541AE0;
            self->mVelocity.z = lbl_80541AE0;
        }
        return FALSE;
    }

    if (type == 0xE && self->unk_0x2AC == 0) {
        if (self->mPos.z < lbl_80541AD8) {
            if (fn_802DEB58()) {
                effectId = 0x45E;
                effectId2 = 0x45F;
            } else if (fn_802DE9A0()) {
                effectId = 0x2A9;
                effectId2 = 0x2AA;
                fn_801F0E34(self, 0x5005F, 0);
            } else {
                if (self->mPos.z < lbl_80541AD8) {
                    startFalling(self, pos);
                }
                return FALSE;
            }
            fn_8013CC50(self->mLayer, &self->mPos, effectId, -1, 1, NULL, NULL, 1, lbl_80541AE4);
            fn_8013CC50(self->mLayer, &self->mPos, effectId2, 0, 0, NULL, NULL, 1, lbl_80541AE4);
            self->unk_0x2AC = 1;
            fn_801F3668(self);
        }
        return FALSE;
    }

    if ((type == 0xD || type == 0x3B) && self->unk_0x2AC == 0) {
        if (self->mPos.z < lbl_80541AD8) {
            fn_8013CC50(self->mLayer, &self->mPos, 0x3D0, 0, 1, NULL, NULL, 1, lbl_80541AE4);
            fn_801F3668(self);
            self->unk_0x2AC = 1;
        }
        return FALSE;
    }

    if (type != 0 && type != 3 && type != 0xE && type != 0xD && type != 0x3B && type != 4 && type != 5 && type != 6 &&
        type != 7 && type != 2 && type != 0x50 && type != 0xC && type != 0x27 && type != 0x28 && type != 0x29 &&
        type != 0x2A && type != 0x2B && type != 0x2C && type != 0x2D && type != 0x2E && type != 0x2F && type != 0x20 &&
        type != 0x39 && type != 0x3A && type != 0x4C && type != 0x4D && type != 0x4E && type != 0x4F) {
        if (fn_80226850(pos, layer) == 0x3A || fn_80226850(pos, layer) == 0x3D) {
            self->unk_0x274 = 0;
            return FALSE;
        }
        if (type == 0x25) {
            if (self->unk_0x274 == 0 && fn_802D6A9C()->unk_0x171 == 0) {
                return TRUE;
            }
            return FALSE;
        }
        if (type == 0x26) {
            if (self->unk_0x274 == 0 && fn_802D6A9C()->unk_0x171 == 1) {
                return TRUE;
            }
            return FALSE;
        }
        if (self->unk_0x274 == 0 && (type != 0x22 || fn_802D6A9C()->unk_0x170 == 1)) {
            return TRUE;
        }
    }
    return FALSE;
}
