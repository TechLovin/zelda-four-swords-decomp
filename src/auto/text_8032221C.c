// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

static inline void startFalling(UnkActor_8032221C* self, const Vec3f* pos) {
    self->mHoleX = lbl_80541ADC + ((u16)pos->x & ~0xF);
    self->mHoleY = lbl_80541ADC + ((u16)pos->y & ~0xF);
    self->mIsFalling = 1;
    self->unk_0x2AC = 1;
    self->mPos.z = lbl_80541AE0;
    self->mVelocity.x = lbl_80541AE0;
    self->mVelocity.y = lbl_80541AE0;
    self->mVelocity.z = lbl_80541AE0;
}
