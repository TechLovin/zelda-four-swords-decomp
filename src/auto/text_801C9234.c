// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec2f mPos;
    /* 0x014 */ u8 unk_0x014[0x3C - 0x14];
    /* 0x03C */ Vec2f mVelocity;
    /* 0x044 */ u8 unk_0x044[0x264 - 0x44];
    /* 0x264 */ Vec2f unk_0x264; /* direction */
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_8053EEE0;     /* 1.0f / 32768.0f */
extern const f32 lbl_8053EEFC;     /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void fn_801C9420(UnkActor* self, Vec2f* offset);

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053EEFC;
}

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 cosShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline void Vec2f_rotate(Vec2f* vec, s16 angle) {
    f32 cos = cosShort(angle);
    f32 sin = sinShort(angle);
    f32 x = vec->x * cos - vec->y * sin;
    f32 y = vec->x * sin + vec->y * cos;

    vec->x = x;
    vec->y = y;
}

static inline void Vec2f_set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

void fn_801C9234(UnkActor* self, Vec2f* out) {
    f32 rightX;
    f32 rightY;
    f32 leftX;
    f32 leftY;
    f32 x = self->unk_0x264.x;
    f32 y = self->unk_0x264.y;
    s16 angle = atan2Angle(self->mVelocity.x, self->mVelocity.y);
    f32 leftDistance;
    f32 rightDistance;
    Vec2f offset;

    rightX = x * cosShort(0xC000) - y * sinShort(0xC000);
    rightY = x * sinShort(0xC000) + y * cosShort(0xC000);
    leftX = x * cosShort(0x4000) - y * sinShort(0x4000);
    leftY = x * sinShort(0x4000) + y * cosShort(0x4000);

    leftDistance = fabsf((s16)(angle - atan2Angle(leftX, leftY)));
    rightDistance = fabsf((s16)(angle - atan2Angle(rightX, rightY)));
    if (rightDistance * (1.0f / 32768.0f) < leftDistance * (1.0f / 32768.0f)) {
        offset.x = rightX;
        offset.y = rightY;
    } else {
        offset.x = leftX;
        offset.y = leftY;
    }
    fn_801C9420(self, &offset);
    Vec2f_set(out, self->mPos.x + offset.x, self->mPos.y + offset.y);
}
