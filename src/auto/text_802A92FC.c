// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtbl {
    /* 0x00 */ u8 unk_0x0[0x34];
    /* 0x34 */ u8 (*unk_0x34)(UnkActor* self);
} UnkActorVtbl;

struct UnkActor {
    /* 0x000 */ UnkActorVtbl* vtbl;
    /* 0x004 */ u8 unk_0x4[0x90 - 0x4];
    /* 0x090 */ u32 params;
    /* 0x094 */ u8 unk_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 type;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
};
