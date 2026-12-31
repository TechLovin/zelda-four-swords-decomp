// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8034A3E8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x23C];
    /* 0x240 */ s32 mIds[14];
} UnkActor_8034A3E8;

extern u8 lbl_804AC810[]; /* vtable */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_801F3668(void* actor);
void* dtor_801F593C(void* self, s16 flag); /* base class destructor */
void dtor_80084580(void* ptr);
