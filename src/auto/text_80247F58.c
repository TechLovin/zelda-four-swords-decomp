// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0xD34 - 0x14];
    /* 0x0D34 */ u8 unk_0xD34;
    /* 0x0D35 */ u8 unk_0xD35[0xD60 - 0xD35];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

u8 fn_80236B50(s32 index);
u8 fn_80239D38(void);
u8 fn_80251BFC(UnkPlayer* player, s32 arg1);
u8 fn_80272160(UnkPlayer* player, s32 arg1, const Vec3f* pos, s32 arg3);
