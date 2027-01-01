// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4; /* player index */
    /* 0x0008 */ f32 unk_0x8[3]; /* position */
    /* 0x0014 */ u8 pad_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 unk_0x3B4; /* layer */
    /* 0x03B8 */ u8 pad_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x3DC; /* direction */
    /* 0x03E0 */ u8 pad_0x3E0[0x3FA - 0x3E0];
    /* 0x03FA */ u8 unk_0x3FA; /* animation timer */
    /* 0x03FB */ u8 unk_0x3FB; /* animation frame */
    /* 0x03FC */ u8 pad_0x3FC[0x11B0 - 0x3FC];
    /* 0x11B0 */ s32 unk_0x11B0; /* finished spins */
    /* 0x11B4 */ u8 pad_0x11B4[0x11C0 - 0x11B4];
    /* 0x11C0 */ s16 unk_0x11C0; /* angle */
} UnkPlayer;

extern void* lbl_8053AC98;

u8 fn_8023434C(s32 index);
s32 fn_802486A0(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_802765C0(UnkPlayer* player);
void fn_802A20F0(void* self, f32* pos, s32 arg2, s32 layer, s32 arg4, s32 arg5);
