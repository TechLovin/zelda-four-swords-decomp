// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802E5724 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, destroyed by dtor_801F593C */
    /* 0x230 */ void* unk_0x230[16];
    /* 0x270 */ void* unk_0x270[16];
    /* 0x2B0 */ void* unk_0x2B0[16];
} UnkActor_802E5724;

extern u8 lbl_804A9D28[]; /* vtable */

void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void dtor_80084580(void* ptr); /* operator delete */

