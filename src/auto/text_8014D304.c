// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x0[0x54];
    /* 0x54 */ void (*unk_0x54)(UnkActor* self);
} UnkActorVtable;

struct UnkActor {
    /* 0x00 */ UnkActorVtable* vtable;
};
