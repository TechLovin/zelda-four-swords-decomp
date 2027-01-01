// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene; // size unknown here

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 mFlags;
} UnkEffect; // size unknown here

typedef struct UnkEffectSlot {
    /* 0x00 */ UnkEffect* mEffect;
    /* 0x04 */ u8 mCallback[0x14];
} UnkEffectSlot; // size: 0x18

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x344 - 0x14];
    /* 0x0344 */ Vec3f mVelocity;
    /* 0x0350 */ u8 unk_0x0350[0x3B4 - 0x350];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x03E0[0x436 - 0x3E0];
    /* 0x0436 */ u8 unk_0x0436;
    /* 0x0437 */ u8 unk_0x0437[0x458 - 0x437];
    /* 0x0458 */ u8 unk_0x0458;
    /* 0x0459 */ u8 unk_0x0459[0x460 - 0x459];
    /* 0x0460 */ u8 unk_0x0460;
    /* 0x0461 */ u8 unk_0x0461[0x1274 - 0x461];
    /* 0x1274 */ UnkEffectSlot mEffects[2];
    /* 0x12A4 */ Vec3f mEffectPos;
    /* 0x12B0 */ u8 unk_0x12B0[0x12C0 - 0x12B0];
    /* 0x12C0 */ s32 unk_0x12C0; /* what fn_801F9484 returns */
} UnkPlayer; // size unknown here

extern const Vec3f lbl_8046BB48[4]; /* offset per direction */
extern const f32 lbl_80540288; /* 1.0f */
extern const f32 lbl_8054028C;
extern const f32 lbl_8054029C;
extern const f32 lbl_805402DC; /* -4.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_8024F0E8(UnkPlayer* self, u32 soundId);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
