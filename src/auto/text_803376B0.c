// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

// Sprite indices of an enemy type.
typedef struct UnkSpriteTables_80471BB8 {
    /* 0x0 */ s32 (*unk_0x0)[4]; // frame durations
    /* 0x4 */ s32 (*unk_0x4)[4]; // frame durations while mMoveType is 5
    /* 0x8 */ s32 (*unk_0x8)[4];
    /* 0xC */ s32 (*unk_0xC)[4];
} UnkSpriteTables_80471BB8;

/* same actor as fn_80338570 */
typedef struct UnkActor_803376B0 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mMoveType;
    /* 0x234 */ s32 unk_0x234; // frames left of the current sprite
    /* 0x238 */ s32 unk_0x238; // current sprite of the animation
    /* 0x23C */ u8 unk_0x23C[0x248 - 0x23C];
    /* 0x248 */ s32 mDirection;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 mType;
} UnkActor_803376B0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const UnkSpriteTables_80471BB8 lbl_80471BB8[];
extern const f32 lbl_80542058;
extern const f32 lbl_8054205C; /* 1.0f */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8054205C;
}

