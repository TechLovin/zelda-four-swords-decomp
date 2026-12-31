// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams; /* reduced to the player index once parsed */
    /* 0x094 */ s16 unk_0x094;
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x108 - 0x9C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ u8 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u8 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
} UnkActor;

extern s32 lbl_804C6330[]; /* indexed by fn_8022F340(player) */
extern const f32 lbl_8053D7C8;
extern const f32 lbl_8053D7D8;
extern const f32 lbl_8053D7DC;
extern const f32 lbl_8053D7EC;
extern const f32 lbl_8053D7F0;
extern const f32 lbl_8053D7F4;

u8 fn_8022B160(void);
s32 fn_8022F340(s32 index);
