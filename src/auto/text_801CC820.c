// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3_801CC820 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_801CC820;

typedef struct UnkActor_801CC820 {
    /* 0x000 */ u8 pad_0x000[0x3C];
    /* 0x03C */ Vec3_801CC820 mPos;
    /* 0x048 */ u8 pad_0x048[0x108 - 0x48];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x11C - 0x10C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 mType;
} UnkActor_801CC820;

extern const f32 lbl_8053EF7C; /* 0.0f */

s32 fn_8023B2B0(s32 playerIndex);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_801F3668(UnkActor_801CC820* actor);
