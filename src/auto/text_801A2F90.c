// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x40];
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ u8 unk_0x278[0xCC];
    /* 0x344 */ void* unk_0x344[4];
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern u8 lbl_804A2BF4[]; /* vtable */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;

void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void fn_801EE434(void* arg0);
void fn_8022AF2C(void);
void fn_80458508(void* arg0, s32 arg1);
void* dtor_801F593C(void* self, s16 flag); /* base destructor */
void dtor_80084580(void* ptr);             /* operator delete */
