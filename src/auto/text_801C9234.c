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
    Vec2f right;
    Vec2f left;
    Vec2f offset;
    f32 leftDistance;
    f32 rightDistance;
    s16 angle;

    left.x = self->unk_0x264.x;
    left.y = self->unk_0x264.y;
    right.x = left.x;
    right.y = left.y;
    angle = atan2Angle(self->mVelocity.x, self->mVelocity.y);
    Vec2f_rotate(&left, 0x4000);
    Vec2f_rotate(&right, 0xC000);

    leftDistance = fabsf((s16)(angle - atan2Angle(left.x, left.y)));
    rightDistance = fabsf((s16)(angle - atan2Angle(right.x, right.y)));
    if (lbl_8053EEE0 * rightDistance < lbl_8053EEE0 * leftDistance) {
        offset.x = right.x;
        offset.y = right.y;
    } else {
        offset.x = left.x;
        offset.y = left.y;
    }
    fn_801C9420(self, &offset);
    Vec2f_set(out, self->mPos.x + offset.x, self->mPos.y + offset.y);
}
