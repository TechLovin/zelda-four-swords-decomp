// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

/* screen fade, same object as in text_80119468.c */
typedef struct UnkStruct_80119468 {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 mDuration;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 mAlpha;
    /* 0x18 */ f32 mAlphaStep;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
} UnkStruct_80119468;

extern const f32 lbl_8053C798; /* 0.0f */
extern const f32 lbl_8053C7A0; /* 1.0f */
extern const f32 lbl_8053C7B0; /* 255.0f */
extern const f32 lbl_8053C7B4;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
