/* Functions from 0x801E1CF8 to 0x801E1DE8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_801E1CF8 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; /* state */
    /* 0x24C */ u8 unk_0x24C[0x278 - 0x24C];
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ u8 unk_0x27C[0x2CC - 0x27C];
    /* 0x2CC */ u16 unk_0x2CC;
} UnkActor_801E1CF8;

static inline u8 checkUnk278(UnkActor_801E1CF8* self) {
    u8 result = FALSE;

    switch (self->unk_0x278) {
        case 0:
        case 1:
        case 2:
        case 13:
        case 14:
        case 15:
        case 16:
            result = TRUE;
            break;
    }
    return result;
}

BOOL fn_801E1CF8(UnkActor_801E1CF8* self) {
    BOOL result = FALSE;

    switch (self->unk_0x248) {
        case 0:
        case 15:
        case 16:
        case 17:
        case 18:
            break;
        default:
            if (!(self->unk_0x230 & 0x80000) && self->unk_0x2CC == 0 && checkUnk278(self)) {
                result = TRUE;
            }
            break;
    }
    return result;
}

BOOL fn_801E1D7C(UnkActor_801E1CF8* self) {
    BOOL result = FALSE;

    switch (self->unk_0x248) {
        case 11:
        case 12:
            result = TRUE;
            break;
    }
    return result;
}

BOOL fn_801E1D9C(UnkActor_801E1CF8* self) {
    BOOL result = FALSE;

    if (self->unk_0x278 == 2) {
        result = TRUE;
    }
    return result;
}

u8 fn_801E1DB4(UnkActor_801E1CF8* self) {
    return checkUnk278(self);
}

