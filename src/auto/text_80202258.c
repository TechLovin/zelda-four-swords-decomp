// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80202258 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x230]; /* base class, built by fn_801F5AE0 */
    /* 0x234 */ s32 unk_0x234;
} UnkClass_80202258;

extern u8 lbl_804A1790[];

void* fn_801F5AE0(void* self);

