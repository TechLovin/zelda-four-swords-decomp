/* Functions from 0x8024BB88 to 0x8024BBB8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8024BB88 {
    /* 0x000 */ u8 unk_0x0[0xCE8];
    /* 0xCE8 */ u8 unk_0xCE8;
    /* 0xCE9 */ u8 unk_0xCE9[0xCED - 0xCE9];
    /* 0xCED */ u8 unk_0xCED;
    /* 0xCEE */ u8 unk_0xCEE[0xCF4 - 0xCEE];
    /* 0xCF4 */ s32 unk_0xCF4;
} UnkStruct_8024BB88;

void fn_8024BB88(UnkStruct_8024BB88* self) {
    self->unk_0xCED = 1;
}

s32 fn_8024BB94(UnkStruct_8024BB88* self) {
    if (self->unk_0xCE8 != 0) {
        return self->unk_0xCF4;
    }
    return 0;
}

u8 fn_8024BBB0(UnkStruct_8024BB88* self) {
    return self->unk_0xCE8;
}
