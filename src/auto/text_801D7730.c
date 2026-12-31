// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor_801D7730 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_801D7730;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void dtor_80084580(void* ptr); /* operator delete */
