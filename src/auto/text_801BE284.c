// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801BE284 {
    /* 0x000 */ u8 unk_0x0[0x1A0];
    /* 0x1A0 */ u32 unk_0x1A0; /* four-character id */
    /* 0x1A4 */ u8 unk_0x1A4[0x106];
    /* 0x2AA */ u16 unk_0x2AA;
} UnkActor_801BE284;

/* excludeIds is a list ending with 'NULL' */
u8 fn_801F2DB4(UnkActor_801BE284* self, u32 id, u32 excludeId, u32* excludeIds);

void fn_801BE284(UnkActor_801BE284* self) {
    fn_801F2DB4(self, self->unk_0x2AA != 0 ? 'NULL' : self->unk_0x1A0, 'SWBM', NULL);
}
