/* Functions from 0x80240D50 to 0x80240DCC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_80240D50 {
    /* 0x0000 */ u8 pad_0x0[0x1240];
    /* 0x1240 */ s32 unk_0x1240; // state
    /* 0x1244 */ s32 unk_0x1244;
} UnkActor_80240D50;

BOOL fn_80240D50(UnkActor_80240D50* self) {
    return self->unk_0x1240 == 0x4F;
}

BOOL fn_80240D64(UnkActor_80240D50* self) {
    return self->unk_0x1240 == 0x4C || self->unk_0x1240 == 0x4D || self->unk_0x1240 == 0x4E;
}

BOOL fn_80240D8C(UnkActor_80240D50* self) {
    return self->unk_0x1244 == 0x38 || self->unk_0x1244 == 0x13;
}

BOOL fn_80240DAC(UnkActor_80240D50* self) {
    return self->unk_0x1240 == 0x38 || self->unk_0x1240 == 0x13;
}

