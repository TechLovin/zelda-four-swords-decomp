// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xA4 - 0x28];
    /* 0xA4 */ Vec3f mPos;
    /* 0xB0 */ u8 unk_0xB0[0xF4 - 0xB0];
    /* 0xF4 */ u32 unk_0xF4; // flags
} UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ s32 mLifetime;
    /* 0x23C */ s32 mFrame;
    /* 0x240 */ s32 mPlayer;
    /* 0x244 */ s16 mAngle;
    /* 0x248 */ Vec3f mTarget; // velocity x, y and height
    /* 0x254 */ UnkEffect* mEffect1;
    /* 0x258 */ UnkEffect* mEffect2;
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80534C00[];         // atan table

extern const f32 lbl_8054217C;
extern const f32 lbl_80542180;
extern const f32 lbl_80542184;
extern const f32 lbl_80542188; // 32768.0f / 3.1415927f
extern const f32 lbl_8054218C;

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
void fn_801F3668(UnkActor* self);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
Vec3f* fn_8023E724(s32 player); // the player's position

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_80542188;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void setEffectPos(UnkEffect* effect, const Vec3f* pos) {
    if (effect != NULL) {
        effect->mPos.x = pos->x;
        effect->mPos.y = pos->y;
        effect->mPos.z = pos->z;
    }
}

static inline void stopEffect(UnkEffect* effect) {
    if (effect != NULL) {
        effect->unk_0xF4 |= 1;
        effect->unk_0x24 = 1;
    }
}
