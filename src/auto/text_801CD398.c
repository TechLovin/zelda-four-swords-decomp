// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053EF60; /* 1.0f */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053EF60;
}

/* random index from 0 to 3 other than exclude; same code as fn_801CD580 */
static inline s32 getRandomIndexExcept(s32 exclude) {
    s32 candidates[3];
    s32* candidate = candidates;
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < 4; i++) {
        if (i != exclude) {
            *candidate++ = i;
            count++;
        }
    }
    return candidates[(s32)(count * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8))];
}

s32 fn_801CD398(s32 exclude0, s32 exclude1) {
    s32 i;
    s32 count;

    if (exclude0 == exclude1) {
        s32 candidates[3];
        s32* candidate = candidates;

        count = 0;
        for (i = 0; i < 4; i++) {
            if (i != exclude0) {
                *candidate++ = i;
                count++;
            }
        }
        return candidates[(s32)(count * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8))];
    } else {
        s32 candidates[2];
        s32* candidate = candidates;

        count = 0;
        for (i = 0; i < 4; i++) {
            if (i != exclude0 && i != exclude1) {
                *candidate++ = i;
                count++;
            }
        }
        return candidates[(s32)(count * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8))];
    }
}
