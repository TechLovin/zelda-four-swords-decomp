// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x11D];
    /* 0x11D */ u8 unk_0x11D;
} UnkActor;

typedef struct UnkStruct_804C7E70 {
    /* 0x0 */ u16 unk_0x0; // flags
    /* 0x2 */ u16 unk_0x2;
    /* 0x4 */ u8 unk_0x4[0x8];
    /* 0xC */ s32 unk_0xC;
} UnkStruct_804C7E70;

UnkStruct_804C7E70* fn_801C0D70(void); // returns the lbl_804C7E70 singleton
u8 fn_801C11F0(UnkStruct_804C7E70* self);
void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state

