// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80121164 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 pad_0x004[0x3C0];
    /* 0x3C4 */ u8 unk_0x3C4;
    /* 0x3C5 */ u8 pad_0x3C5[0x3];
    /* 0x3C8 */ s32 unk_0x3C8;
    /* 0x3CC */ s32 unk_0x3CC;
    /* 0x3D0 */ s32 unk_0x3D0;
} UnkClass_80121164;

extern const char lbl_80464CC0[];
extern void* lbl_8049DF78[];

extern void* fn_801247C8(void* self, const char* fileName, s32 arg2, s32 arg3);

UnkClass_80121164* fn_80121164(UnkClass_80121164* self) {
    fn_801247C8(self, lbl_80464CC0, 0x242, 0);
    self->vtable = lbl_8049DF78;
    self->unk_0x3C4 = 0;
    self->unk_0x3C8 = 0;
    self->unk_0x3CC = -1;
    self->unk_0x3D0 = 0;
    return self;
}
