// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80154A10 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 pos[3];
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0xF8];
    /* 0x18C */ s32 unk_0x18C;
} UnkActor_80154A10;

void* fn_801F856C(void); /* actor manager */
void* fn_801F8544(void* manager, s32 type, s32 arg2, f32* pos, s32 params);
void* fn_801F9484(void* manager, s32 type, s32 arg2, f32* pos, s32 params, s32 arg5, s32 arg6);
void fn_801F4F28(void* self);

void fn_80154A10(UnkActor_80154A10* self) {
    self->unk_0x18C = 0;
    if (self->unk_0x090 != 0) {
        fn_801F8544(fn_801F856C(), 'RUPY', self->unk_0x004, self->pos, 3);
    } else {
        fn_801F9484(fn_801F856C(), 'HART', self->unk_0x004, self->pos, 0, -1, -1);
    }
    fn_801F4F28(self);
}
