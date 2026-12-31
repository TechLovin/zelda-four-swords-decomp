// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkStruct_801D4BAC {
    /* 0x000 */ u8 unk_0x000[0x14];
    /* 0x014 */ f32 unk_0x014;
    /* 0x018 */ u8 unk_0x018[0x44 - 0x18];
    /* 0x044 */ f32 unk_0x044;
    /* 0x048 */ u8 unk_0x048[0x248 - 0x48];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x5D4 - 0x24C];
    /* 0x5D4 */ s16 unk_0x5D4; /* angle */
} UnkStruct_801D4BAC;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053F0C8;
extern const f32 lbl_8053F0E0;
extern const f32 lbl_8053F0E4;
extern const f32 lbl_8053F0E8;
extern const f32 lbl_8053F0EC;
extern const f32 lbl_8053F0F0;

void fn_801D4C70(UnkStruct_801D4BAC* self);

void fn_801D4BAC(UnkStruct_801D4BAC* self) {
    fn_801D4C70(self);
    switch (self->unk_0x248) {
        case 1:
            self->unk_0x044 = lbl_8053F0E0;
            break;
        case 6:
            self->unk_0x044 = lbl_8053F0E4;
            break;
        case 8:
            self->unk_0x044 += lbl_8053F0E8;
            break;
        default:
            self->unk_0x044 = lbl_8053F0C8;
            break;
    }
    if (self->unk_0x248 == 5) {
        self->unk_0x5D4 += 0x300;
        self->unk_0x014 = lbl_8053F0EC + lbl_8053F0F0 * lbl_8052EBC0[(u16)self->unk_0x5D4 >> 5].sin;
    }
}
