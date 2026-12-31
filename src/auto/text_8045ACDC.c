// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkArg {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 value;
    /* 0x02 */ u8 unk_0x2[2];
} UnkArg; // size = 0x4

typedef struct UnkObject UnkObject;

typedef struct UnkObjectVtable {
    /* 0x00 */ u8 unk_0x0[0x4C];
    /* 0x4C */ u8 (*unk_0x4C)(UnkObject* self, UnkArg arg);
} UnkObjectVtable;

struct UnkObject {
    /* 0x00 */ UnkObjectVtable* vtable;
};
