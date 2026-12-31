// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtbl {
    /* 0x00 */ u8 pad_0x0[0x24];
    /* 0x24 */ void (*unk_0x24)(UnkActor* self);
    /* 0x28 */ u8 pad_0x28[0x30 - 0x28];
    /* 0x30 */ void (*unk_0x30)(UnkActor* self, s32 arg1, s32 arg2);
    /* 0x34 */ u8 (*unk_0x34)(UnkActor* self);
} UnkActorVtbl;

struct UnkActor {
    /* 0x000 */ UnkActorVtbl* vtbl;
    /* 0x004 */ u8 pad_0x4[0x230 - 0x4];
    /* 0x230 */ s32 mTimer;
    /* 0x234 */ u8 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C;
    /* 0x23D */ u8 unk_0x23D;
    /* 0x23E */ u8 unk_0x23E;
    /* 0x240 */ u16 unk_0x240;
};

void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 arg1, u8 arg2, u8 arg3);
