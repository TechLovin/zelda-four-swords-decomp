// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801C14A8 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ u16 unk_0x04; /* number of active entries */
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ s32 unk_0x0C; /* next free slot in unk_0x10 */
    /* 0x10 */ s32 unk_0x10[1]; /* real length unknown */
} UnkStruct_801C14A8;

void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);

u16 fn_801C14A8(UnkStruct_801C14A8* self, s32 value) {
    self->unk_0x10[self->unk_0x0C] = value;
    self->unk_0x0C++;
    self->unk_0x04++;
    if (self->unk_0x04 == 1) {
        fn_802D7440(fn_802D6A9C(), 0);
    }
    return self->unk_0x04 - 1;
}
