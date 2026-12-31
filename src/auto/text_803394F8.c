// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x260]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x264 */ void* unk_0x264;
    /* 0x268 */ void* unk_0x268;
    /* 0x26C */ void* unk_0x26C[4];
} UnkActor;

extern u8 lbl_804AC0A8[]; /* vtable */

void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self); /* operator delete */

