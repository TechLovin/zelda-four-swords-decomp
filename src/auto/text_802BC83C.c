// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802BC83C UnkStruct_802BC83C;

typedef struct UnkVtable_802BC83C {
    /* 0x00 */ u8 unk_0x00[0x54];
    /* 0x54 */ void (*unk_0x54)(UnkStruct_802BC83C* self);
} UnkVtable_802BC83C;

struct UnkStruct_802BC83C {
    /* 0x000 */ UnkVtable_802BC83C* vtable;
    /* 0x004 */ u8 unk_0x004[0x118];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x14F];
    /* 0x26C */ s32 unk_0x26C;
};

void* fn_802D6A9C(void);
void fn_802D73CC(void* self, s32 index, u8 value);
