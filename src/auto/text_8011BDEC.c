// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8011BDEC {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234;
} UnkActor_8011BDEC;

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8; // frame
} UnkClass_8011921C;

extern const s32 lbl_80464AF8[]; // frames at which the states start

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_8011B878(UnkActor_8011BDEC* self, u32 state);

