/* Functions from 0x80285068 to 0x80285098, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80285074 {
    u8 pad_0x0[0xD94];
    /* 0xD94 */ s32 unk_0xD94;
    /* 0xD98 */ s32 unk_0xD98;
    /* 0xD9C */ s32 unk_0xD9C;
    u8 pad_0xDA0[0x1244 - 0xDA0];
    /* 0x1244 */ s32 unk_0x1244;
} UnkStruct_80285074;

void fn_80285068(u8* arg0) {
    arg0[0x458] = 0;
}

void fn_80285074(UnkStruct_80285074* self) {
    if (self->unk_0x1244 != 0xE) {
        self->unk_0xD94 = -1;
        self->unk_0xD9C = -1;
        self->unk_0xD98 = 0;
    }
}

