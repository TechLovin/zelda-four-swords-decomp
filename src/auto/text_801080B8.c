/* Functions from 0x801080B8 to 0x801080E8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801080B8 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 pad_0x8[0x26A - 0x8];
    /* 0x26A */ u8 unk_0x26A;
} UnkStruct_801080B8;

extern const f32 lbl_8053C2F8;
extern const f32 lbl_8053C314;

f32 fn_801080B8(UnkStruct_801080B8* self) {
    if (self->unk_0x4 == 0) {
        return lbl_8053C2F8;
    }
    if (self->unk_0x26A != 0) {
        return lbl_8053C2F8;
    }
    return lbl_8053C314;
}
