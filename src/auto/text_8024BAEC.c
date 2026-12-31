// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define TRAIL_LENGTH 49

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f unk_0x8; /* position */
    /* 0x0014 */ u8 unk_0x14[0x38 - 0x14];
    /* 0x0038 */ Vec3f unk_0x38[TRAIL_LENGTH]; /* trail of positions */
    /* 0x0284 */ u8 unk_0x284[TRAIL_LENGTH]; /* whether each trail position has z > 0 */
    /* 0x02B5 */ u8 unk_0x2B5[0x454 - 0x2B5];
    /* 0x0454 */ u8 unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0x1216 - 0x455];
    /* 0x1216 */ u8 unk_0x1216;
} UnkPlayer;

extern const f32 lbl_80540034; /* 0.0f */

void fn_8024B2E0(UnkPlayer* player);
