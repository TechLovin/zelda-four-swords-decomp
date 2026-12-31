// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_801C0FEC {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
} UnkActor_801C0FEC;

typedef struct UnkStruct_804C7E70 {
    /* 0x00 */ u8 unk_0x00[0x50];
    /* 0x50 */ s32 mActorId;
} UnkStruct_804C7E70;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053ED90; /* 0.0f */
extern const f32 lbl_8053ED94; /* squared radius */
extern const f32 lbl_8053ED98; /* radius */
extern const f32 lbl_8053ED9C;
extern const f32 lbl_8053EDA0;
extern const f32 lbl_8053EDA4;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053ED90) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053EDA0 * guess * (lbl_8053EDA4 - x * (guess * guess));
    return x;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline void Vec2f_Set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}
