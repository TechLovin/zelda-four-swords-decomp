// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80120FC0 {
    /* 0x000 */ u8 unk_0x000[0x33C];
    /* 0x33C */ s32 unk_0x33C; /* state */
} UnkActor_80120FC0;

extern const f32 lbl_8053C9A8;

f32 fn_80121DC8(UnkActor_80120FC0* self, s32 player); /* distance to the player */
s32 fn_8012285C(UnkActor_80120FC0* self);
