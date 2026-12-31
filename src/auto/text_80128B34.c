// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8011921C {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
} UnkClass_8011921C;

typedef struct UnkStruct_80128F10 UnkStruct_80128F10;

extern const s32 lbl_80464FC0[11]; /* start frame of each state (inferred) */

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80128728(UnkStruct_80128F10* self, u32 state);
