// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801F6884 {
    /* 0x0000 */ u8 pad_0x0[0x3041];
    /* 0x3041 */ u8 unk_0x3041; /* one bit per player */
} UnkStruct_801F6884;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x7];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AD70;
extern const f32 lbl_8053F808; /* 0.05f */

u8 fn_802300EC(s32 player);
s32 fn_80230AD4(s32 player);
void fn_80230C6C(s32 player);
u8 fn_8023E854(s32 player);
u8 fn_8023ED8C(s32 player);
u8 fn_8023F264(s32 player);
void fn_8037AE00(void* self);
