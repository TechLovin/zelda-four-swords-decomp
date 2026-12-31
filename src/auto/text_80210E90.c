/* Functions from 0x80210E90 to 0x80211078, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x018[0x3C];
    /* 0x054 */ f32 mScaleX;
    /* 0x058 */ u8 pad_0x058[0x1F0];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 pad_0x24C[0x158];
    /* 0x3A4 */ f32 unk_0x3A4; // longest pull per call
} UnkActor;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053FAF8; /* 0.0f */
extern const f32 lbl_8053FAFC; /* 0.9f */
extern const f32 lbl_8053FB00; /* 16.0f */
extern const f32 lbl_8053FB04; /* 2.0f */
extern const f32 lbl_8053FB08; /* 32.0f */
extern const f32 lbl_8053FB0C; /* 0.5f */
extern const f32 lbl_8053FB10; /* 3.0f */

static inline f32 square(f32 x) {
    return x * x;
}

BOOL fn_80211000(UnkActor* self, const Vec3f* pos) {
    BOOL result = FALSE;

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
