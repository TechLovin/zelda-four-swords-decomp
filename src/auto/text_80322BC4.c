// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* same object as in text_80322F44.c */
typedef struct UnkActor_80322BC4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x90 - 0x8];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 mPlayer;
    /* 0x240 */ u8 unk_0x240[0x294 - 0x240];
    /* 0x294 */ s32 unk_0x294; /* the chosen item */
    /* 0x298 */ s32 unk_0x298;
} UnkActor_80322BC4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541AD8;
extern const f32 lbl_80541AE8;
extern const f32 lbl_80541AEC; /* 1.0f */
extern const f32 lbl_80541B2C;
extern const f32 lbl_80541B48;
extern const f32 lbl_80541B4C;

u8 fn_80230188(s32 player);
s32 fn_80236228(s32 player);
s32 fn_80237774(s32 player);
s32 fn_8023DE58(s32 player); /* layer */
u8 fn_8023F264(s32 player);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541AEC;
}
