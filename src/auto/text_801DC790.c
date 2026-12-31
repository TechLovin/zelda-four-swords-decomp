// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject UnkObject;

typedef struct UnkObjectVtable {
    /* 0x00 */ u8 unk_0x0[0x94];
    /* 0x94 */ void (*unk_0x94)(UnkObject* self);
} UnkObjectVtable;

struct UnkObject {
    /* 0x000 */ UnkObjectVtable* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C];
    /* 0x230 */ u32 unk_0x230;
};

void fn_801CE2BC(UnkObject* self);
