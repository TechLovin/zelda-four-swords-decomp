// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80124B08 UnkActor_80124B08;

typedef struct UnkActorVtable_80124B08 {
    /* 0x00 */ u8 unk_0x0[0x6C];
    /* 0x6C */ void (*unk_0x6C)(UnkActor_80124B08* self, s32 value);
} UnkActorVtable_80124B08;

struct UnkActor_80124B08 {
    /* 0x000 */ UnkActorVtable_80124B08* vtable;
    /* 0x004 */ u8 unk_0x4[0x338];
    /* 0x33C */ s32 unk_0x33C;
};

u8 fn_80122834(UnkActor_80124B08* self);
