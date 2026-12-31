// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_801BDB2C {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801BDB2C;

typedef struct UnkObject_801BDB2C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_801BDB2C unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x10];
    /* 0x2A8 */ void* mEmitters[2];
} UnkObject_801BDB2C;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4038[]; /* vtable */
extern u8 lbl_804A4808[]; /* base class vtable */
void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
