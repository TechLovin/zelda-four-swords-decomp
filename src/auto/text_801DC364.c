// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801DC364 {
    /* 0x000 */ u8 pad_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 pad_0x070[0x130];
    /* 0x1A0 */ u32 unk_0x1A0;
} UnkActor_801DC364;

/* excludeIds is a list ending with 'NULL' */
u8 fn_801F2DB4(UnkActor_801DC364* self, u32 id, u32 excludeId, u32* excludeIds);

extern const f32 lbl_8053F344; /* 0.0f */

s32 fn_801DC364(UnkActor_801DC364* self) {
    if (self->unk_0x68 - self->unk_0x60 > lbl_8053F344 && self->unk_0x6C - self->unk_0x64 > lbl_8053F344) {
        fn_801F2DB4(self, self->unk_0x1A0, 'NULL', NULL);
    }
    return 0;
}
