/* Functions from 0x801EAB0C to 0x801EADE8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801EAB0C {
    /* 0x00 */ u8 unk_0x00[4];
    /* 0x04 */ u8 unk_0x04[16];
    /* 0x14 */ s32 unk_0x14[16];
} UnkStruct_801EAB0C;

void fn_801EAB0C(UnkStruct_801EAB0C* arg0) {
    int i;

    for (i = 0; i < 4; i++) {
        if (arg0->unk_0x00[i] != 0) {
            arg0->unk_0x00[i]--;
        }
    }
    for (i = 0; i < 16; i++) {
        if (arg0->unk_0x04[i] != 0) {
            arg0->unk_0x04[i]--;
            if (arg0->unk_0x04[i] == 0) {
                arg0->unk_0x14[i] = -1;
            }
        }
    }
}

static inline u8 hasId(UnkStruct_801EAB0C* arg0, s32 id) {
    u8 result = FALSE;
    int i;

    if (id >= 0) {
        for (i = 0; i < 16; i++) {
            if (arg0->unk_0x04[i] != 0 && arg0->unk_0x14[i] == id) {
                result = TRUE;
                break;
            }
        }
    }
    return result;
}

BOOL fn_801EAC20(UnkStruct_801EAB0C* arg0, s32 index) {
    BOOL result = FALSE;

    if (index >= 0 && index < 4 && arg0->unk_0x00[index] == 0) {
        arg0->unk_0x00[index] = 24;
        result = TRUE;
    }
    return result;
}

BOOL fn_801EAC54(UnkStruct_801EAB0C* arg0, s32 id) {
    BOOL result = FALSE;
    int i;

    if (id >= 0 && !hasId(arg0, id)) {
        for (i = 0; i < 16; i++) {
            if (arg0->unk_0x04[i] == 0) {
                arg0->unk_0x04[i] = 24;
                arg0->unk_0x14[i] = id;
                result = TRUE;
                break;
            }
        }
    }
    return result;
}

void fn_801EAD68(UnkStruct_801EAB0C* arg0) {
    int i;

    for (i = 0; i < 4; i++) {
        arg0->unk_0x00[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        arg0->unk_0x04[i] = 0;
        arg0->unk_0x14[i] = -1;
    }
}

