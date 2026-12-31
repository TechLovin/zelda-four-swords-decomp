// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801257A8 {
    /* 0x000 */ u8 unk_0x000[0x33C];
    /* 0x33C */ s32 unk_0x33C; /* state */
} UnkActor_801257A8;

extern const f32 lbl_8053CA6C;

f32 fn_80121DC8(UnkActor_801257A8* self, s32 player); /* distance to the player */
s32 fn_8012285C(UnkActor_801257A8* self);

