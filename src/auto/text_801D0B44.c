// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x1A0 - 0x8];
    /* 0x1A0 */ s32 mType; // four character code
} UnkActor;

u8 fn_801CCFE4(s32 player);
u8 fn_801F320C(const UnkActor* self, s32 player);
s32 fn_8022CAF8(s32 player);
u8 fn_8022F514(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */

