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

struct UnkActor_80114860;

typedef struct UnkActorVtable_80114860 {
    /* 0x00 */ u8 unk_0x00[0x60];
    /* 0x60 */ void (*setState)(struct UnkActor_80114860* self, s32 state);
} UnkActorVtable_80114860;

typedef struct UnkActor_80114860 {
    /* 0x000 */ const UnkActorVtable_80114860* vtable;
    /* 0x004 */ u8 unk_0x004[0x238 - 0x4];
    /* 0x238 */ s32 mType;
} UnkActor_80114860;

extern const s32 lbl_8046486C[18]; // frame each state starts at

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */

static inline s32 UnkClass_8011921C_getFrame(const UnkClass_8011921C* self) {
    return self->unk_0x8;
}
