/* Functions from 0x8035E238 to 0x8035E274, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8035E238 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x8];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_8035E238;

void fn_8035E238(UnkStruct_8035E238* self) {
    if (self->unk_0x244 == 0) {
        self->unk_0x248 = 0;
    }
    if (self->unk_0x238 != 0) {
        self->unk_0x230 = 3;
        self->unk_0x234 = 0x64;
        self->unk_0x238 = 0;
    }
}
