// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x0[0xB7];
    /* 0xB7 */ u8 unk_0xB7;
} UnkBF0;

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ Vec3f unk_0x14;
    /* 0x0020 */ u8 unk_0x20[0x368 - 0x20];
    /* 0x0368 */ Vec3f unk_0x368; /* sliding velocity */
    /* 0x0374 */ u8 unk_0x374[0x38C - 0x374];
    /* 0x038C */ f32 unk_0x38C; /* x speed factor of this frame */
    /* 0x0390 */ f32 unk_0x390; /* y speed factor of this frame */
    /* 0x0394 */ u8 unk_0x394[0xBF0 - 0x394];
    /* 0x0BF0 */ UnkBF0* unk_0xBF0;
} UnkPlayer;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8054035C; /* 32.0f */
extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_80540378; /* 1.5f */
extern const f32 lbl_8054037C; /* 0.5f */
extern const f32 lbl_80540380; /* 3.0f */
extern const f32 lbl_805403A4; /* 0.05f */
extern const f32 lbl_805403A8;

f32 fn_80047090(const Vec3f* vec);           /* PSVECMag */
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
f32 fn_8022C76C(s32 index);                  /* y input */
f32 fn_8022C82C(s32 index);                  /* x input */
u8 fn_80240B5C(UnkPlayer* player);
u8 fn_802413E8(UnkPlayer* player);
u32 fn_80246B10(UnkPlayer* player, u32 mask);
u8 fn_8024BBB0(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 soundId);
u8 fn_80250D30(UnkPlayer* player);
u8 fn_80270A8C(UnkPlayer* player);

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 Vec3f_lengthSq(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_80540360) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8054037C * guess * (lbl_80540380 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 lengthSq = Vec3f_lengthSq(self);

    if (!(lengthSq <= lbl_8054035C * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(lengthSq));
    }
}
