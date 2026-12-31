// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* the actor this one circles around */
typedef struct UnkOwner_800F953C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x2A8 - 0x234];
    /* 0x2A8 */ f32 mRadius;
    /* 0x2AC */ u8 mCount; /* children placed so far */
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u16 mAngle;
    /* 0x2B0 */ u8 unk_0x2B0[0x2];
    /* 0x2B2 */ u16 mAngleOdd;
    /* 0x2B4 */ u16 mAngleEven;
} UnkOwner_800F953C;

typedef struct UnkActor_800F953C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xB0 - 0x18];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x1A8 - 0xB4];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x240 - 0x1A9];
    /* 0x240 */ UnkOwner_800F953C* mOwner;
    /* 0x244 */ u8 unk_0x244[0x5];
    /* 0x249 */ u8 unk_0x249;
} UnkActor_800F953C;

typedef struct UnkStruct_8049C3B8 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s16 unk_0x10;
    /* 0x12 */ s16 unk_0x12;
    /* 0x14 */ u8 unk_0x14[0x14];
} UnkStruct_8049C3B8;

extern UnkStruct_8049C3B8 lbl_8049C3B8;
extern f32 lbl_8049C634[]; /* radius of each ring */
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053BFC0;
extern const f32 lbl_8053BFD0;
extern const f32 lbl_8053BFD4;
extern const f32 lbl_8053BFF8;
extern const f32 lbl_8053BFFC;
extern const f32 lbl_8053C000;
extern const f32 lbl_8053C004;
extern const f32 lbl_8053C00C;
extern const f32 lbl_8053C024;
extern const f32 lbl_8053C028;

s32 fn_801F285C(UnkActor_800F953C* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
u8 fn_801F2B7C(UnkActor_800F953C* self, s32 arg1, s32 arg2, s32 arg3);
s32 fn_801F3D94(UnkActor_800F953C* self, s32 arg1);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline f32 JMASSin(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 JMASCos(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

/* place of the next child on the rings around the owner */
static inline void getRingPos(UnkOwner_800F953C* owner, Vec3f* out) {
    Vec3f pos;
    s32 ring;
    s32 step;
    u16 offset;
    u16 angle;
    f32 radius;
    f32 x;
    f32 y;
    f32 z;
    u8 count = owner->mCount;

    if (count < 8) {
        ring = 0;
        step = 0x2000;
    } else if (count < 16) {
        ring = 1;
        step = 0x2000;
    } else if (count < 21) {
        ring = 2;
        step = 0x3332;
    } else if (count < 24) {
        ring = 3;
        step = 0x5554;
    } else if (count < 26) {
        ring = 4;
        step = 0x8000;
    } else {
        ring = 5;
        step = 0x2000;
    }
    offset = count * step + ring * 0x1000;
    angle = owner->mAngle + offset;
    radius = lbl_8049C634[ring];
    x = owner->mRadius * (radius * JMASSin(angle)) + owner->mPos.x;
    y = owner->mRadius * (radius * JMASCos(angle)) + owner->mPos.y;
    z = (f32)(ring * 13) + (lbl_8053BFFC + owner->mPos.z);
    Vec3f_set(&pos, x, y, z);
    owner->mCount++;
    Vec3f_copy(out, &pos);
}

/* place of the next child on the two arms of the owner */
static inline void getArmPos(UnkOwner_800F953C* owner, Vec3f* out) {
    Vec3f pos;
    f32 dist;
    s16 angle;
    u8 count = owner->mCount;

    if (count & 1) {
        angle = owner->mAngleOdd;
        dist = lbl_8053BFF8 + (f32)(((count >> 1) + 1) * 20);
    } else {
        angle = owner->mAngleEven;
        dist = (f32)(((count >> 1) + 1) * -20) - lbl_8053BFF8;
    }
    pos.x = dist * lbl_8052EBC0[(u16)angle >> 5].sin + owner->mPos.x;
    pos.y = dist * lbl_8052EBC0[(u16)angle >> 5].cos + owner->mPos.y;
    pos.z = lbl_8053BFFC + owner->mPos.z;
    owner->mCount++;
    Vec3f_copy(out, &pos);
}

static inline f32 getArmSpeed(u8 count) {
    return (lbl_8053C024 * lbl_8049C3B8.unk_0x10 + lbl_8053C000) -
           (lbl_8053C024 * lbl_8049C3B8.unk_0x12 + lbl_8053C004) * (f32)((count >> 1) + 1);
}

static inline void approach(f32* value, f32 target, f32 rate) {
    *value += lbl_8053BFD0 * (f32)(s32)(lbl_8053BFD4 * (target - *value)) * rate;
}

void fn_800F953C(UnkActor_800F953C* self) {
    f32 target[3];
    f32 speed;
    UnkOwner_800F953C* owner;

    self->unk_0x0B0 = 0x80004;
    self->unk_0x1A8 = 1;
    owner = self->mOwner;
    if (owner->mState == 3) {
        Vec3f pos;

        getRingPos(owner, &pos);
        target[0] = pos.x;
        target[1] = pos.y;
        target[2] = pos.z;
        speed = lbl_8053BFC0;
        self->unk_0x249 = 1;
    } else if (owner->mState == 4) {
        Vec3f pos;
        u8 count = owner->mCount;

        getArmPos(owner, &pos);
        target[0] = pos.x;
        target[1] = pos.y;
        target[2] = pos.z;
        speed = getArmSpeed(count);
        self->unk_0x249 = 1;
    } else if (owner->mState == 1) {
        Vec3f pos;

        getRingPos(owner, &pos);
        target[0] = pos.x;
        target[1] = pos.y;
        target[2] = pos.z;
        speed = lbl_8053C028;
        self->unk_0x249 = 1;
    } else {
        Vec3f pos;

        getRingPos(owner, &pos);
        target[0] = pos.x;
        target[1] = pos.y;
        target[2] = pos.z;
        speed = lbl_8053C00C;
        self->unk_0x249 = 0;
    }

    if (fn_801F3D94(self, 1) == 0) {
        s32 player = fn_801F285C(self, NULL, NULL, 1, -1);

        if (player >= 0) {
            Vec2f center;

            center.x = self->mPos.x;
            center.y = self->mPos.y;
            fn_80238548(player, 0, &center, 0x10);
        }
        approach(&self->mPos.x, target[0], speed);
        approach(&self->mPos.y, target[1], speed);
        approach(&self->mPos.z, target[2], speed);
        fn_801F2B7C(self, 2, -1, 1);
    }
}
