// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80172894 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 pos[3];
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0xF8];
    /* 0x18C */ s32 unk_0x18C;
} UnkActor_80172894;

void* fn_801F856C(void); /* actor manager */
void* fn_801F9484(void* manager, s32 type, s32 arg2, f32* pos, s32 params, s32 arg5, s32 arg6);
void fn_801F4F28(void* self);

void fn_80172894(UnkActor_80172894* self) {
    s32 type = self->unk_0x090 & 0xFF;

    if (type == 6) {
        self->unk_0x18C = 0;
        fn_801F9484(fn_801F856C(), 'HART', self->unk_0x004, self->pos, 0, -1, -1);
    }
    fn_801F4F28(self);
}
