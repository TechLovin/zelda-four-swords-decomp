// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8033CA4C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x254 - 0x4];
    /* 0x254 */ void* unk_0x254;
    /* 0x258 */ void* unk_0x258;
} UnkStruct_8033CA4C;

extern u8 lbl_804AC250[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

