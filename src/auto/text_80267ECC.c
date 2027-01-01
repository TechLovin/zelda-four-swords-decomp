// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x3C4];
    /* 0x3C4 */ u16 unk_0x3C4;
    /* 0x3C6 */ u8 unk_0x3C6[0x3DC - 0x3C6];
    /* 0x3DC */ s32 unk_0x3DC;
    /* 0x3E0 */ u8 unk_0x3E0[0x3FB - 0x3E0];
    /* 0x3FB */ u8 unk_0x3FB;
    /* 0x3FC */ u8 unk_0x3FC[0x45C - 0x3FC];
    /* 0x45C */ s32 unk_0x45C;
} UnkActor;

s32 fn_80240888(UnkActor* self);
s32 fn_802486A0(UnkActor* self);
s32 fn_80248778(UnkActor* self);

#pragma exceptions on

