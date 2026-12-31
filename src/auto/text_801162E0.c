// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8; // frame counter
} UnkClass_8011921C;

extern const s32 lbl_804649A4[12]; // frame each state starts at

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80115F9C(void* self, u32 state);
