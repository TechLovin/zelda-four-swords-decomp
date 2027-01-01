// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

extern "C" {
extern f32 lbl_80539D44[];     /* __float_epsilon */
extern const f32 lbl_8053FAF8; /* 0.0f */
extern const f32 lbl_8053FAFC; /* 0.9f */
extern const f32 lbl_8053FB00; /* 16.0f */
extern const f32 lbl_8053FB08; /* 32.0f */
extern const f32 lbl_8053FB14;
}

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
        return *this;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    f32 squared() const { return x * x + y * y + z * z; }
    bool isZero() const { return squared() <= lbl_8053FB08 * lbl_80539D44[0]; }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum += b;
    return sum;
}

static inline f32 square(f32 x) {
    return x * x;
}

/* The path follower of text_800FDEA0.c */
struct UnkRail {
    /* 0x00 */ u8 unk_0x00[0xC8];
};

/* Built by fn_80212800 */
struct UnkClass_80212800 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x54 - 0x48];
    /* 0x054 */ f32 mScaleX;
    /* 0x058 */ u8 unk_0x058[0x230 - 0x58];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x2BC - 0x24C];
    /* 0x2BC */ u8 mHasRail;
    /* 0x2BD */ u8 unk_0x2BD[0x2C0 - 0x2BD];
    /* 0x2C0 */ UnkRail mRail;
    /* 0x388 */ s32 unk_0x388;
    /* 0x38C */ s32 mChildId;
    /* 0x390 */ u8 unk_0x390[0x3AC - 0x390];
    /* 0x3AC */ s32 mPlayer;      /* the player it follows, -1 if none */
    /* 0x3B0 */ u8 mPlayerTimer;  /* frames until it may follow another one */
};

/* The actor carried along, only its position is known */
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
};

extern "C" {
s32 fn_800FDEA0(UnkRail* self, Vec3f* pos, Vec3f* velocity, s32* layer, s16* angle, s32 maxTurn, f32 speed);
void fn_801D00B4(UnkClass_80212800* self, s32 player, f32 maxSpeed, Vec2f* out);
s32 fn_801D05F8(UnkClass_80212800* self, Vec3f* pos, f32 range); /* player in range, -1 if none */
u8 fn_801D0B44(UnkClass_80212800* self, s32 player);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);         /* actor manager */
Vec3f* fn_8023E724(s32 player); /* the player's position */
}

/* same code as fn_80211000 */
static inline u8 isInside(UnkClass_80212800* self, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->z <= lbl_8053FAF8 && self->unk_0x248 != 0) {
        f32 radius = lbl_8053FAFC * (lbl_8053FB00 * self->mScaleX);
        f32 dx = pos->x - self->mPos.x;
        f32 dy = pos->y - self->mPos.y;

        if (square(dx) + square(dy) <= square(radius)) {
            result = TRUE;
        }
    }
    return result;
}

static inline u8 isAnyPlayerInside(UnkClass_80212800* self) {
    u8 result = FALSE;

    for (s32 i = 0; i < 4; i++) {
        if (fn_801D0B44(self, i) && isInside(self, fn_8023E724(i))) {
            result = TRUE;
            break;
        }
    }
    return result;
}
#pragma cplusplus reset

