// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTarget_8035B7A8 {
    /* 0x000 */ u8 unk_0x0[0x238];
    /* 0x238 */ s32 unk_0x238;
} UnkTarget_8035B7A8;

typedef struct UnkActor_8035B7A8 {
    /* 0x000 */ u8 unk_0x0[0x234];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x40];
    /* 0x278 */ s32 unk_0x278; /* id of another actor */
    /* 0x27C */ u8 unk_0x27C[0x18];
    /* 0x294 */ s32 unk_0x294; /* id of another actor */
} UnkActor_8035B7A8;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
