/* Functions from 0x80030828 to 0x80030960, found by decomp-toolkit. */
#include "common.h"

/* Same struct as in text_800309B8.c */
typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 unk_0x10;
} JASSoundParams; // size 0x14

/* Looks like JAudio's JASInstRand: varies a parameter of a note at random */
typedef struct JASInstRand {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 mTarget;
    /* 0x08 */ f32 mBase;
    /* 0x0C */ f32 mRange;
} JASInstRand;

typedef struct Random {
    /* 0x0 */ u32 mSeed;
} Random;

extern void fn_80093338(Random* self, u32 seed);

extern f32 lbl_80539D44[]; // __float_epsilon
extern s8 lbl_8053A358;    // lbl_8053A35C is initialised
extern Random lbl_8053A35C;
extern const f32 lbl_8053B1C0; // 2.0f
extern const f32 lbl_8053B1C4; // 1.0f
extern const f64 lbl_8053B1C8; // 0.5

static inline u32 Random_next(Random* self) {
    return self->mSeed = self->mSeed * 0x19660D + 0x3C6EF35F;
}

/* [0, 1) */
static inline f32 Random_getUnsignedFloat(Random* self) {
    union {
        u32 u;
        f32 f;
    } bits;

    bits.u = (Random_next(self) >> 9) | 0x3F800000;
    return bits.f - lbl_8053B1C4;
}

/* (-1, 1) */
static inline f32 Random_getFloat(Random* self) {
    f32 value = lbl_8053B1C0 * Random_getUnsignedFloat(self);
    return value - lbl_8053B1C4 * (lbl_8053B1C4 - lbl_80539D44[0]);
}

void fn_80030828(JASInstRand* self, s32 key, s32 velocity, JASSoundParams* params) {
    f32 value;

    if (!lbl_8053A358) {
        fn_80093338(&lbl_8053A35C, 0);
        lbl_8053A358 = 1;
    }

    value = Random_getFloat(&lbl_8053A35C) * self->mRange;
    value += self->mBase;

    switch (self->mTarget) {
        case 0:
            params->mVolume *= value;
            break;
        case 1:
            params->mPitch *= value;
            break;
        case 2:
            params->mPan += value - lbl_8053B1C8;
            break;
        case 3:
            params->unk_0x04 += value;
            break;
        case 4:
            params->unk_0x10 += value;
            break;
    }
}
