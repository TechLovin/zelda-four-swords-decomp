// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec2f {
    Vec2f() {}
    Vec2f(const Vec2f& other) {
        x = other.x;
        y = other.y;
    }

    Vec2f& operator+=(const Vec2f& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    Vec2f& operator-=(const Vec2f& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* same object as in text_8021DC44.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x24];
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x230 - 0x30];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x2B4 - 0x250];
    /* 0x2B4 */ s32 mPlayerIndex; /* negative = none */
    /* 0x2B8 */ u8 unk_0x2B8[0x2BC - 0x2B8];
    /* 0x2BC */ f32 mRadius;
    /* 0x2C0 */ Vec2f mTargetPos; /* circles around mCenter */
    /* 0x2C8 */ Vec2f mCenter;
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         /* __float_epsilon */
extern const f32 lbl_8053FD58;     /* 0.0f */
extern const f32 lbl_8053FD5C;     /* 1.0f */
extern const f32 lbl_8053FDA0;     /* 18.0f */
extern const f32 lbl_8053FDA4;     /* 32.0f */
extern const f32 lbl_8053FDA8;     /* 0.5f */
extern const f32 lbl_8053FDAC;     /* 3.0f */
extern const f32 lbl_8053FDB0;     /* 0.3f */
extern const f32 lbl_8053FDB4;     /* 4.0f */
extern const f32 lbl_8053FDB8;     /* 0.001f */
extern const f32 lbl_8053FDBC;     /* 1570.0f */

extern "C" {
bool fn_801CD754(Vec2f* pos, const Vec2f* target, f32 ratio, f32 minStep, f32 maxStep);
BOOL fn_801CD8E4(f32* value, f32 target, f32 ratio, f32 threshold);
Vec2f* fn_8023E724(s32 player); /* the player's position */
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void scale(Vec2f& v, f32 factor) {
    v.x *= factor;
    v.y *= factor;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    x = 0.5f * guess * (3.0f - x * (guess * guess));
    return x;
}

static inline f32 sqrtf(f32 x) {
    f32 guess;

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (0.5f * guess * (3.0f - x * (guess * guess)));
}

/* moves value so that it reaches target in the given number of frames */
static inline void approach(f32* value, f32 target, f32 frames) {
    if (frames < lbl_80539D44[0]) {
        *value = target;
    } else {
        *value += 1.0f / frames * (target - *value);
    }
}

static inline s16 clampShort(s16 value, s16 min, s16 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }
    return value;
}

/* angle per frame on a circle: slower the further away, never more than turn */
static inline s16 getTurnSpeed(f32 distance, f32 radius, s16 turn) {
    if (distance > 0.001f) {
        s16 speed = 1.0f / distance * (turn * radius);

        if (speed > turn) {
            speed = turn;
        } else if (speed < 0x200) {
            speed = 0x200;
        }
        turn = speed;
    }
    return turn;
}

static inline void rotate(f32* outX, f32* outY, f32 x, f32 y, s16 angle) {
    f32 sin = sinShort(angle);
    f32 cos = cosShort(angle);
    f32 rotatedX = x * cos - y * sin;
    f32 rotatedY = x * sin + y * cos;

    *outX = rotatedX;
    *outY = rotatedY;
}

/* angle per frame on the circle: slower the further away, never more than turn; state 7 turns the other way */
static inline s16 calcTurnSpeed(UnkActor* self, f32 distance, s16 turn) {
    if (distance > 0.001f) {
        s16 speed = 1.0f / distance * (turn * self->mRadius);

        if (speed > turn) {
            speed = turn;
        } else if (speed < 0x200) {
            speed = 0x200;
        }
        turn = speed;
    }
    if (self->mState == 7) {
        turn = -turn;
    }
    return turn;
}

static inline u8 isFollowingPlayer(UnkActor* self) {
    u8 result = FALSE;

    if (self->mPlayerIndex >= 0 && (self->mFlags & 0x30000)) {
        result = TRUE;
    }
    return result;
}

extern "C" void fn_8021E4F8(UnkActor* self) {
    switch (self->mState) {
        case 4:
            approach(&self->mRadius, 18.0f, 120 - self->mTimer);
            break;
        case 7:
            approach(&self->mRadius, 1.0f, 120 - self->mTimer);
            break;
    }

    Vec2f dir = Vec2f(self->mTargetPos) -= self->mCenter;
    f32 length = lengthSquared(dir.x, dir.y);

    if (!(length <= 32.0f * lbl_80539D44[0])) {
        length = invSqrt(length);
        scale(dir, length);
    }
    scale(dir, self->mRadius);

    Vec2f center;
    s32 player = self->mPlayerIndex;
    if (isFollowingPlayer(self)) {
        const Vec2f* playerPos = fn_8023E724(player);
        center.x = playerPos->x;
        center.y = playerPos->y;
    } else {
        center.x = self->unk_0x24.x;
        center.y = self->unk_0x24.y;
    }
    fn_801CD8E4(&self->mCenter.x, center.x, 1.0f, 0.0f);
    fn_801CD8E4(&self->mCenter.y, center.y, 1.0f, 0.0f);

    Vec2f pos = Vec2f(self->mCenter) += dir;
    if (self->mState == 7 && isFollowingPlayer(self)) {
        fn_801CD754(&self->mTargetPos, &pos, 0.3f, 1.0f, 4.0f);
    } else {
        self->mTargetPos.x = pos.x;
        self->mTargetPos.y = pos.y;
    }

    const Vec2f& offset = Vec2f(self->mTargetPos) -= self->mCenter;
    f32 offsetY = offset.y;
    f32 distance = lengthSquared(offset.y, offset.x);
    distance = sqrtf(distance);

    s16 turn = getTurnSpeed(distance, self->mRadius, 0x622);
    if (self->mState == 7) {
        turn = -turn;
    }

    Vec2f rotated;
    rotated.x = offset.x * cosShort(-turn) - offsetY * sinShort(-turn);
    rotated.y = offset.x * sinShort(-turn) + offsetY * cosShort(-turn);
    Vec2f newPos = Vec2f(self->mCenter) += rotated;
    self->mTargetPos.x = newPos.x;
    self->mTargetPos.y = newPos.y;
}
