// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8019DEB4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x244]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x14];
    /* 0x260 */ void* unk_0x260[2];
} UnkActor_8019DEB4;

extern u8 lbl_804A2AB0[]; /* vtable */
extern void* lbl_8053AAF8;
extern u8 lbl_8053ABB0;
extern void* lbl_8053AD70;

void fn_801EE434(void* arg0);
void fn_8022ADCC(void);
void fn_80134FC4(void* arg0, u8 arg1);
void fn_8037AE30(void* arg0);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);

