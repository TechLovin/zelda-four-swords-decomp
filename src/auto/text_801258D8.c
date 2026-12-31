// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801258D8 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 pad_0x004[0x3C0];
    /* 0x3C4 */ s32 unk_0x3C4;
    /* 0x3C8 */ s32 unk_0x3C8;
    /* 0x3CC */ s32 unk_0x3CC;
} UnkClass_801258D8;

extern const char lbl_80464E8C[]; // "enemy_gc_sob.bin"
extern void* lbl_8049E1D0[];

extern void* fn_801247C8(void* self, const char* fileName, s32 arg2, s32 arg3);

UnkClass_801258D8* fn_801258D8(UnkClass_801258D8* self) {
    fn_801247C8(self, lbl_80464E8C, 0x2E6, 1);
    self->vtable = lbl_8049E1D0;
    self->unk_0x3C4 = 0;
    self->unk_0x3C8 = 0;
    self->unk_0x3CC = 0;
    return self;
}
