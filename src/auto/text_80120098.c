// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject UnkObject;

typedef struct UnkObjectVtable {
    u8 unk_0x0[0x6C];
    void (*unk_0x6C)(UnkObject* self, s32 arg1);
} UnkObjectVtable;

struct UnkObject {
    UnkObjectVtable* vtable;
};
