// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802E4D20 UnkActor_802E4D20;

typedef struct UnkVtable_802E4D20 {
    /* 0x00 */ u8 pad_0x0[0x54];
    /* 0x54 */ void (*unk_0x54)(UnkActor_802E4D20* self);
} UnkVtable_802E4D20;

struct UnkActor_802E4D20 {
    /* 0x00 */ UnkVtable_802E4D20* vtable;
};

extern void fn_801F35AC(UnkActor_802E4D20* self);

