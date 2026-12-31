// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80207A60 UnkActor_80207A60;

typedef struct UnkActorVtable_80207A60 {
    /* 0x00 */ u8 unk_0x0[0xA4];
    /* 0xA4 */ void (*unk_0xA4)(UnkActor_80207A60* self);
} UnkActorVtable_80207A60;

struct UnkActor_80207A60 {
    /* 0x000 */ UnkActorVtable_80207A60* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4];
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2A9 */ u8 unk_0x2A9;
    /* 0x2AA */ u8 unk_0x2AA; /* countdown */
};
