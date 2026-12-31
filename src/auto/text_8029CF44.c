// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8029CF44 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x8C];
    /* 0x090 */ u32 unk_0x090; /* low 2 bits: player index */
    /* 0x094 */ u8 unk_0x094[0x1A8];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
} UnkClass_8029CF44;

typedef struct UnkStruct_80134FE0 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x15];
    /* 0x94 */ u8 unk_0x94;
    /* 0x95 */ u8 unk_0x95;
} UnkStruct_80134FE0;

extern u8 lbl_804A7BE8[]; /* vtable */
extern UnkStruct_80134FE0* lbl_8053AAF8;

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete);
void fn_80134FE0(UnkStruct_80134FE0* self, u8 arg1);
void fn_8022CA6C(s32 index, s32 arg1, u8 arg2);
void fn_8022CDD4(s32 index);
