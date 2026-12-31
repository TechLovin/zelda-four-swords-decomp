// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80352574 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x234 - 0x4];
    /* 0x234 */ void* unk_0x234;
    /* 0x238 */ void* unk_0x238;
} UnkStruct_80352574;

extern u8 lbl_804ACB98[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

