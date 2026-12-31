// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80114C1C {
    /* 0x000 */ u8 unk_0x0[0x232];
    /* 0x232 */ u8 unk_0x232;
    /* 0x233 */ u8 unk_0x233[0x5];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
} UnkStruct_80114C1C;

extern const s32 lbl_80464830[15];

void fn_8010DF58(UnkStruct_80114C1C* self);
void fn_80113790(UnkStruct_80114C1C* self);
void fn_80113B54(UnkStruct_80114C1C* self, s32 index);

void fn_80114C1C(UnkStruct_80114C1C* self) {
    fn_8010DF58(self);
    fn_80113790(self);
    switch (self->unk_0x23C) {
        case 0x10:
            fn_80113B54(self, 0x1D6);
            break;
        default:
            if (self->unk_0x232) {
                fn_80113B54(self, lbl_80464830[self->unk_0x238]);
            }
            break;
    }
}
