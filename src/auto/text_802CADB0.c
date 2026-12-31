// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct UnkGame {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x82 - 0x7F];
    /* 0x82 */ u8 unk_0x82; // bit per player
} UnkGame;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x11F];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x234 - 0x120];
    /* 0x234 */ s32 unk_0x234[4];
    /* 0x244 */ s32 unk_0x244[4];
    /* 0x254 */ s32 unk_0x254[4];
    /* 0x264 */ s32 unk_0x264[4];
    /* 0x274 */ u8 unk_0x274[4];
    /* 0x278 */ u8 unk_0x278;
    /* 0x279 */ u8 unk_0x279[0x27C - 0x279];
    /* 0x27C */ s32 unk_0x27C[4];
    /* 0x28C */ s32 unk_0x28C[4];
} UnkActor;

extern UnkGame* lbl_8053AAF8;

s32 fn_80237774(s32 player);
u8 fn_802DE814(void);
u8 fn_802DEBA0(void);
u8 fn_802DEBF8(void);
