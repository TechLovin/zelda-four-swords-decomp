// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_8010BF7C {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_8010BF7C;

typedef struct UnkObject_8010BF7C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x240];
    /* 0x244 */ UnkMember_8010BF7C unk_0x244;
    /* 0x26C */ u8 unk_0x26C[0x10];
    /* 0x27C */ void* unk_0x27C;
} UnkObject_8010BF7C;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_8049CFC8[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

