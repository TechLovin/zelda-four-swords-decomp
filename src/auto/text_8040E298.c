// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild {
    /* 0x00 */ u8 pad_0x00[0x26];
    /* 0x26 */ s16 unk_0x26;
} UnkChild;

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ void* unk_0x004;
    /* 0x008 */ u8 pad_0x008[0x278 - 0x8];
    /* 0x278 */ UnkChild* unk_0x278[15];
    /* 0x2B4 */ u8 pad_0x2B4[0x340 - 0x2B4];
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ u8 pad_0x344[0x350 - 0x344];
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ u8 pad_0x354[0x42C - 0x354];
    /* 0x42C */ s16 unk_0x42C;
    /* 0x42E */ u8 pad_0x42E[0x658 - 0x42E];
    /* 0x658 */ u8 unk_0x658;
    /* 0x659 */ u8 pad_0x659[0x65D - 0x659];
    /* 0x65D */ u8 unk_0x65D;
    /* 0x65E */ u8 pad_0x65E[0x664 - 0x65E];
    /* 0x664 */ u8 unk_0x664;
} UnkActor;

extern void* lbl_8053AF80;

u8 fn_80404270(UnkActor* self, s32 arg1);
void fn_804446F0(void* arg0, s32 arg1);
void fn_80458880(void* self, u32 arg1, s8 arg2);
