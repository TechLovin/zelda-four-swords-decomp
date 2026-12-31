// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x3C];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x48[0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ u8 unk_0x80[0x14];
    /* 0x094 */ u16 mDirection; /* quarter turns */
    /* 0x096 */ u8 unk_0x96[0x1B2];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
} UnkActor; // real size unknown

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053F9B8;
extern const f32 lbl_8053F9BC;
extern const f32 lbl_8053F9C0;
extern const f32 lbl_8053F9C4;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 cosShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void Vec3f_setPolar(Vec3f* vec, f32 length, s16 angle, f32 z) {
    f32 cos = cosShort(angle);
    f32 sin = sinShort(angle);
    Vec3f_set(vec, sin * length, cos * length, z);
}

void fn_8020B434(UnkActor* self) {
    if (self->mState == 1) {
        s16 angle;
        f32 cos;

        fn_801F0E34(self, 0x400D8, 0);
        self->unk_0x60 = lbl_8053F9B8;
        self->unk_0x64 = lbl_8053F9B8;
        self->unk_0x68 = lbl_8053F9BC;
        self->unk_0x6C = lbl_8053F9BC;
        self->unk_0x70 = self->unk_0x60;
        self->unk_0x74 = self->unk_0x64;
        self->unk_0x78 = self->unk_0x68;
        self->unk_0x7C = self->unk_0x6C;
        angle = ((self->mDirection & 3) << 14) - 0x6000;
        cos = cosShort(angle);
        Vec3f_set(&self->mVelocity, lbl_8053F9C0 * sinShort(angle), lbl_8053F9C0 * cos, lbl_8053F9C4);
        self->mTimer = 0;
        self->mState = 2;
    }
}
