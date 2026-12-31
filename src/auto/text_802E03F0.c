// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x88];
    /* 0x090 */ u32 unk_0x90; /* layer flags to set or clear */
    /* 0x094 */ u8 unk_0x94[0x19C];
    /* 0x230 */ s32 unk_0x230; /* switch bit */
} UnkActor;

s32 fn_802373EC(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
void* fn_802D6A9C(void);
void fn_802D7790(void* self, s32 index, s32 flags);
void fn_802D77BC(void* self, s32 index, s32 flags);
u8 fn_802D800C(void* self, s32 bit);

