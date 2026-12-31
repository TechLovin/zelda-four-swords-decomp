// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8024C4C4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 pos[3];
} UnkActor_8024C4C4;

typedef struct UnkPlayer_8024C4C4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004; // player index
    /* 0x008 */ f32 pos[3];
    /* 0x014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x3B4 */ s32 unk_0x3B4; // layer
    /* 0x3B8 */ u8 unk_0x3B8[0xD44 - 0x3B8];
    /* 0xD44 */ s32 unk_0xD44; // actor id
    /* 0xD48 */ u8 unk_0xD48[0xD4C - 0xD48];
    /* 0xD4C */ u8 unk_0xD4C;
    /* 0xD4D */ u8 unk_0xD4D;
} UnkPlayer_8024C4C4;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, f32* pos, s32 params, s32 arg5, s32 arg6);

BOOL fn_8024C4C4(UnkPlayer_8024C4C4* self, s32 id) {
    UnkActor_8024C4C4* actor;

    if (self->unk_0xD4C == 1) {
        return FALSE;
    }
    self->unk_0xD4C = 1;
    self->unk_0xD44 = id;
    self->unk_0xD4D = 1;
    actor = fn_801F666C(fn_801F856C(), id);
    if (actor == NULL || actor->pos[0] < self->pos[0]) {
        fn_801F9484(fn_801F856C(), 'PEFF', self->unk_0x3B4, self->pos, (self->unk_0x004 & 3) | 0x18, -1, -1);
    } else {
        fn_801F9484(fn_801F856C(), 'PEFF', self->unk_0x3B4, self->pos, (self->unk_0x004 & 3) | 0x1C, -1, -1);
    }
    return TRUE;
}
