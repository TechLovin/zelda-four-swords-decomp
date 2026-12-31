/* Functions from 0x80241284 to 0x80241498, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_80241284 {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ u8 unk_0x8[0x2EC];
    /* 0x02F4 */ u8 unk_0x2F4[0x887];
    /* 0x0B7B */ u8 unk_0xB7B;
    /* 0x0B7C */ u8 unk_0xB7C[0x104];
    /* 0x0C80 */ u8 unk_0xC80;
    /* 0x0C81 */ u8 unk_0xC81[0x1F];
    /* 0x0CA0 */ u8 unk_0xCA0;
    /* 0x0CA1 */ u8 unk_0xCA1[0xE];
    /* 0x0CAF */ u8 unk_0xCAF;
    /* 0x0CB0 */ u8 unk_0xCB0[0x39];
    /* 0x0CE9 */ u8 unk_0xCE9;
    /* 0x0CEA */ u8 unk_0xCEA[0x4];
    /* 0x0CEE */ u8 unk_0xCEE;
    /* 0x0CEF */ u8 unk_0xCEF[0x75];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 unk_0xD65[0x4B0];
    /* 0x1215 */ u8 unk_0x1215;
    /* 0x1216 */ u8 unk_0x1216[0x2A];
    /* 0x1240 */ s32 unk_0x1240; // state
} UnkActor_80241284;

BOOL fn_80241284(UnkActor_80241284* self) {
    if (self->unk_0x1240 == 9 || self->unk_0x1240 == 0xA) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_802412A4(UnkActor_80241284* self) {
    if (self->unk_0x1240 == 9 || self->unk_0x1240 == 0xA) {
        return TRUE;
    }
    return FALSE;
}

u8 fn_802412C4(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x458);
}

u8 fn_802412CC(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x460);
}

void fn_802412D4(UnkActor_80241284* self) {
    self->unk_0xCAF = 1;
}

u8 fn_802413E8(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x454);
}

void fn_80241454(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xC80) = arg1;
}

