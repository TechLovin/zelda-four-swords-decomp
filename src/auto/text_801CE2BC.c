// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801CE2BC UnkActor_801CE2BC;

typedef struct UnkActorVtable_801CE2BC {
    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ void (*unk_0x90)(UnkActor_801CE2BC* self);
    /* 0x94 */ void (*unk_0x94)(UnkActor_801CE2BC* self);
} UnkActorVtable_801CE2BC;

struct UnkActor_801CE2BC {
    /* 0x000 */ UnkActorVtable_801CE2BC* vtable;
    /* 0x004 */ u8 unk_0x004[0x24C - 0x4];
    /* 0x24C */ s32 unk_0x24C;
};
