// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkClass_8011FC84 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x240]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x244 */ void* unk_0x244[3];
    /* 0x250 */ void* unk_0x250;
    /* 0x254 */ void* unk_0x254;
} UnkClass_8011FC84;

extern void* lbl_8049DEE8[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);
