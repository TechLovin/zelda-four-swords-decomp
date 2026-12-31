// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80343AD0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 pos[3];
    /* 0x018 */ u8 unk_0x018[0x274 - 0x18];
    /* 0x274 */ s32 unk_0x274;
} UnkActor_80343AD0;

void* fn_801F856C(void); /* actor manager */
void* fn_801F8544(void* manager, s32 type, s32 arg2, f32* pos, s32 params);
void fn_801F4F28(void* self);

void fn_80343AD0(UnkActor_80343AD0* self) {
    s32 type;

    if (self->unk_0x274 == 1) {
        type = 3;
    } else if (self->unk_0x274 == 2) {
        type = 1;
    }
    fn_801F8544(fn_801F856C(), 'RUPY', self->unk_0x004, self->pos, type | 0x261E00);
    fn_801F4F28(self);
}
