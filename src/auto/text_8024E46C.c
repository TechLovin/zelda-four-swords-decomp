// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 unk_0x3B4;
} UnkPlayer;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540030; /* 1.0f */
extern const f32 lbl_80540080; /* 5.0f */

void fn_8024E694(UnkPlayer* player, s32 arg1, u8 arg2);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80540030;
}

void fn_8024E46C(UnkPlayer* player) {
    if (player->unk_0x3B4 < 8) {
        fn_8024E694(player, (s32)(lbl_80540080 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 5, 0);
    } else {
        fn_8024E694(player, 5, 0);
    }
}
