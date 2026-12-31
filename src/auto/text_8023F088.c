// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkPlayer UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
    /* 0x14 */ Vec3f unk_0x14[4];
    /* 0x44 */ s32 unk_0x44[4];
    /* 0x54 */ s32 unk_0x54[4];
    /* 0x64 */ u8 unk_0x64[4];
} UnkPlayerManager;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkPlayerManager* lbl_8053AC90;
extern const f32 lbl_8054001C; /* 1.0f */
extern const f32 lbl_8054002C;

void fn_80252F80(UnkPlayer* player, const Vec3f* pos, s32 arg2, s32 arg3, u8 arg4);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8054001C;
}

/* Vec3f with x and y as a paired single */
typedef struct Vec3fPair {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} Vec3fPair;

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    ((Vec3fPair*)dst)->xy = ((const Vec3fPair*)src)->xy;
    dst->z = src->z;
}

void fn_8023F088(void) {
    if (lbl_8053AC90 != NULL) {
        int i;
        int j;

        for (i = 0; i < 4; i++) {
            Vec3f temp;
            int other = lbl_8054002C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);

            if (other >= 4) {
                other = 3;
            }
            Vec3f_copy(&temp, &lbl_8053AC90->unk_0x14[i]);
            Vec3f_copy(&lbl_8053AC90->unk_0x14[i], &lbl_8053AC90->unk_0x14[other]);
            Vec3f_copy(&lbl_8053AC90->unk_0x14[other], &temp);
        }
        for (j = 0; j < 4; j++) {
            fn_80252F80(lbl_8053AC90->unk_0x4[j], &lbl_8053AC90->unk_0x14[j], lbl_8053AC90->unk_0x44[j],
                        lbl_8053AC90->unk_0x54[j], lbl_8053AC90->unk_0x64[j]);
        }
    }
}
