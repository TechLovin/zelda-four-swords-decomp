// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct Actor801C2BF4 Actor801C2BF4;

typedef struct Actor801C2BF4Vtbl {
    u8 unk_0x00[0x84];
    void (*unk_0x84)(Actor801C2BF4* self);
} Actor801C2BF4Vtbl;

struct Actor801C2BF4 {
    /* 0x000 */ Actor801C2BF4Vtbl* vtbl;
    /* 0x004 */ u8 unk_0x004[0x10];
    /* 0x014 */ f32 unk_0x014;
    /* 0x018 */ u8 unk_0x018[0x24];
    /* 0x03C */ f32 mVelocityX;
    /* 0x040 */ f32 mVelocityY;
    /* 0x044 */ f32 mVelocityZ;
    /* 0x048 */ u8 unk_0x048[0x200];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x8];
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ u8 unk_0x258[0xE4];
    /* 0x33C */ s16 mAngle;
    /* 0x33E */ u8 unk_0x33E[0xF];
    /* 0x34D */ u8 unk_0x34D;
};

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053EE08;
extern const f32 lbl_8053EE0C;
extern const f32 lbl_8053EE10;
extern const f32 lbl_8053EFB8;
