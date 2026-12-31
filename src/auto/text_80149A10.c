// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80149A10 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x8C]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x704];
    /* 0x798 */ void* unk_0x798[10];
    /* 0x7C0 */ void* unk_0x7C0[2];
} UnkActor_80149A10;

extern u8 lbl_8049F6C8[]; /* vtable */
extern s32 lbl_80539F58;
extern s32 lbl_80539F5C;

void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);
