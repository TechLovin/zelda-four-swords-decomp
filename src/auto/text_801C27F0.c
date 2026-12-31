// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 unk_0x230; // flags
} UnkActor;

void* fn_801C0D70(void);
void fn_801C1374(void* self, u8 arg1);
void fn_801F4F28(void* self);

void fn_801C27F0(UnkActor* self) {
    BOOL flag = (self->unk_0x230 & 0x8000000) != 0;
    void* manager = fn_801C0D70();

    fn_801C1374(manager, flag);
    fn_801F4F28(self);
}
