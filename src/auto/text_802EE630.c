// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* same class as in text_802004EC.c (constructor fn_802004EC) */
typedef struct UnkActor_802004EC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, destroyed by dtor_801F593C */
    /* 0x230 */ void* unk_0x230;
    /* 0x234 */ void* unk_0x234;
    /* 0x238 */ void* unk_0x238;
    /* 0x23C */ void* unk_0x23C;
    /* 0x240 */ void* unk_0x240;
    /* 0x244 */ void* unk_0x244;
    /* 0x248 */ void* unk_0x248;
} UnkActor_802004EC;

extern u8 lbl_804AA350[]; /* vtable */

