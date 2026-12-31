/* Functions from 0x80240AD4 to 0x80240B84, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_80240AD4 {
    /* 0x0000 */ u8 unk_0x0[0x46C];
    /* 0x046C */ s32 unk_0x46C;
    /* 0x0470 */ u8 unk_0x470[0xCE8 - 0x470];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0x1216 - 0xCE9];
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x1240 - 0x1217];
    /* 0x1240 */ s32 unk_0x1240; // state
} UnkActor_80240AD4;

u8 fn_80240AD4(UnkActor_80240AD4* self) {
    if (self->unk_0xCE8 != 0) {
        return 0;
    }
    return self->unk_0x1216;
}

u8 fn_80240AF0(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x1215);
}

u8 fn_80240AF8(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x1214);
}

BOOL fn_80240B00(UnkActor_80240AD4* self) {
    return self->unk_0x1240 == 0xF || self->unk_0x1240 == 0x10;
}

BOOL fn_80240B20(UnkActor_80240AD4* self) {
    return self->unk_0x1240 == 0x11;
}

BOOL fn_80240B34(UnkActor_80240AD4* self) {
    return self->unk_0x1240 == 0x51 && self->unk_0x46C >= 0xD2;
}

BOOL fn_80240B5C(UnkActor_80240AD4* self) {
    return self->unk_0x1240 == 0x51;
}

BOOL fn_80240B70(UnkActor_80240AD4* self) {
    return self->unk_0x1240 == 0x50;
}

