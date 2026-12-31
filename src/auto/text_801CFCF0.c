// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x00[0x80];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
} UnkActor;

extern const f32 lbl_8053EFFC; /* 6.0f */
u8 fn_801CFD68(UnkActor* self, s32 direction, f32 distance);

u8 fn_801CFCF0(UnkActor* self, s32 direction) {
    f32 distance = lbl_8053EFFC;

    switch (direction) {
        case 0:
            distance += self->unk_0x88;
            break;
        case 1:
            distance -= self->unk_0x80;
            break;
        case 2:
            distance += self->unk_0x8C;
            break;
        case 3:
            distance -= self->unk_0x84;
            break;
    }
    return fn_801CFD68(self, direction, distance);
}
