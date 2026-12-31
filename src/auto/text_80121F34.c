/* Functions from 0x80121F34 to 0x80121FA8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80121F34 {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ f32 unk_0x3C;
    /* 0x40 */ f32 unk_0x40;
    /* 0x44 */ f32 unk_0x44;
    /* 0x48 */ u8 unk_0x48[0x98 - 0x48];
    /* 0x98 */ s32 unk_0x98;
} UnkStruct_80121F34;

extern const f32 lbl_8053C9B4;
extern const f32 lbl_8053C9C8;
extern const f32 lbl_8053C9E8;
extern const f32 lbl_8053C9EC;

void fn_80121F34(UnkStruct_80121F34* self) {
    self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = lbl_8053C9B4;

    switch (self->unk_0x98) {
        case 0:
            self->unk_0x3C = lbl_8053C9E8;
            break;
        case 1:
            self->unk_0x3C = lbl_8053C9EC;
            break;
        case 2:
            self->unk_0x40 = lbl_8053C9E8;
            break;
        case 3:
            self->unk_0x40 = lbl_8053C9EC;
            break;
    }

    self->unk_0x44 = lbl_8053C9C8;
}
