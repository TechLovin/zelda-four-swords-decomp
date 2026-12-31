// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8021ACE0 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s16 unk_0x4;
    /* 0x6 */ s16 unk_0x6;
    /* 0x8 */ s16 unk_0x8;
    /* 0xA */ s16 unk_0xA;
    /* 0xC */ u8 unk_0xC;
    /* 0xD */ u8 unk_0xD;
} UnkStruct_8021ACE0;

typedef struct UnkClass_80200A88 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x29C]; /* base class, built by fn_801F5AE0 */
    /* 0x2A0 */ UnkStruct_8021ACE0 unk_0x2A0;
} UnkClass_80200A88;

extern u8 lbl_804ADAC8[];

void* fn_801F5AE0(void* self);
void fn_8021ACE0(UnkStruct_8021ACE0* self);

UnkClass_80200A88* fn_80200A88(UnkClass_80200A88* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804ADAC8;
    fn_8021ACE0(&self->unk_0x2A0);
    return self;
}
