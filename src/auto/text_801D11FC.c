// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0x264];
    /* 0x264 */ f32 mVelX;
    /* 0x268 */ f32 mVelY;
    /* 0x26C */ u8 pad_0x26C[0x33C - 0x26C];
    /* 0x33C */ s16 mAngle; // 0x8000 is half a turn
} UnkActor;

extern f32 lbl_80534C00[]; // atan table

extern const f32 lbl_8053F018; /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053F01C; /* 1.0f / 32768.0f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053F018;
}

// Size of an angle, in half turns.
static inline f32 angleSize(s16 angle) {
    return lbl_8053F01C * fabsf(angle);
}

// Turns the actor by 8 degrees, to the side that is closer to where it is moving.
void fn_801D11FC(UnkActor* self) {
    s16 target = atan2Angle(self->mVelX, self->mVelY);
    s16 left = self->mAngle + 0x5B0;
    s16 right = self->mAngle - 0x5B0;
    f32 leftDistance = angleSize(target - left);
    f32 rightDistance = angleSize(target - right);

    if (leftDistance < rightDistance) {
        self->mAngle = left;
    } else {
        self->mAngle = right;
    }
}
