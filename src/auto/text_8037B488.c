/* Functions from 0x8037B488 to 0x8037B7F8, found by decomp-toolkit. */
#include "common.h"
typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;
typedef struct UnkStruct_8037B374 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f unk_0xC;
    /* 0x018 */ u8 unk_0x18[0x21C];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0xC];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x27];
    /* 0x273 */ u8 unk_0x273;
} UnkStruct_8037B374;

typedef struct UnkStruct_802AC09C {
    /* 0x000 */ u8 unk_0x000[0x238];
    /* 0x238 */ s32 unk_0x238;
} UnkStruct_802AC09C;


typedef struct UnkStruct_8037B488 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234; /* frames left */
    /* 0x238 */ s32 unk_0x238; /* pattern shown */
    /* 0x23C */ s32 unk_0x23C; /* step in the pattern table */
    /* 0x240 */ u8 unk_0x240[0x8];
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_8037B488;

extern u8 lbl_8053A1F8[4];
extern u8 lbl_8053A1FC[4];
extern u8 lbl_8053A200[4];
extern u8 lbl_8053A204[8];

void fn_8037B488(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 == 25) {
        arg0->unk_0x238 = 1;
    } else if (arg0->unk_0x234 == 10) {
        arg0->unk_0x238 = 2;
    } else if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x234 = 30;
        arg0->unk_0x238 = 0;
    }
}

void fn_8037B4D0(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 == 35) {
        arg0->unk_0x238 = 1;
    } else if (arg0->unk_0x234 == 20) {
        arg0->unk_0x238 = 2;
    } else if (arg0->unk_0x234 == 18) {
        arg0->unk_0x238 = 0;
    } else if (arg0->unk_0x234 == 17) {
        arg0->unk_0x238 = 1;
    } else if (arg0->unk_0x234 == 2) {
        arg0->unk_0x238 = 2;
    } else if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x238 = 0;
        arg0->unk_0x234 = 55;
    }
}

void fn_8037B554(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 <= 0) {
        s32 offset;

        arg0->unk_0x23C++;
        arg0->unk_0x23C &= 3;
        arg0->unk_0x234 = lbl_8053A200[arg0->unk_0x23C];
        offset = arg0->unk_0x248 / 2 * 4;
        arg0->unk_0x238 = lbl_8053A204[offset + arg0->unk_0x23C];
    }
}

void fn_8037B5B4(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x23C++;
        arg0->unk_0x23C &= 3;
        arg0->unk_0x234 = lbl_8053A1F8[arg0->unk_0x23C];
        arg0->unk_0x238 = lbl_8053A1FC[arg0->unk_0x23C];
    }
}

extern const u8 lbl_8053A1F4[2];
void fn_8037B5FC(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x238++;
        arg0->unk_0x238 &= 1;
        arg0->unk_0x234 = lbl_8053A1F4[arg0->unk_0x238];
    }
}

extern u8 lbl_8053A1EC[4];
extern u8 lbl_8053A1F0[4];
void fn_8037B634(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x23C++;
        arg0->unk_0x23C &= 3;
        arg0->unk_0x234 = lbl_8053A1EC[arg0->unk_0x23C];
        arg0->unk_0x238 = lbl_8053A1F0[arg0->unk_0x23C];
    }
}

extern u8 lbl_8053A1E4[4];
extern u8 lbl_8053A1E8[4];
void fn_8037B67C(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x23C++;
        arg0->unk_0x23C &= 3;
        arg0->unk_0x234 = lbl_8053A1E4[arg0->unk_0x23C];
        arg0->unk_0x238 = lbl_8053A1E8[arg0->unk_0x23C];
    }
}

extern u8 lbl_8053A1DC[4];
extern u8 lbl_8053A1E0[4];
void fn_8037B6C4(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x23C++;
        arg0->unk_0x23C &= 3;
        arg0->unk_0x234 = lbl_8053A1DC[arg0->unk_0x23C];
        arg0->unk_0x238 = lbl_8053A1E0[arg0->unk_0x23C];
    }
}

extern const u8 lbl_8053A1D8[2];
void fn_8037B70C(UnkStruct_8037B374* self) {
    if (self->unk_0x234 <= 0) {
        self->unk_0x238++;
        self->unk_0x238 &= 1;
        self->unk_0x234 = lbl_8053A1D8[self->unk_0x238];
    }
}

extern u8 lbl_8053A1D0[4];
extern u8 lbl_8053A1D4[4];
void fn_8037B744(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x23C++;
        arg0->unk_0x23C &= 3;
        arg0->unk_0x234 = lbl_8053A1D0[arg0->unk_0x23C];
        arg0->unk_0x238 = lbl_8053A1D4[arg0->unk_0x23C];
    }
}

void fn_8037B78C(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x234 = arg0->unk_0x23C;
        arg0->unk_0x238++;
        arg0->unk_0x238 &= 7;
    }
}

void fn_8037B7BC(UnkStruct_8037B488* arg0) {
    if (arg0->unk_0x234 <= 0) {
        arg0->unk_0x234 = arg0->unk_0x23C;
        arg0->unk_0x238++;
        arg0->unk_0x238 &= 1;
    }
}

void fn_8037B7EC(UnkStruct_802AC09C* arg0) {
    arg0->unk_0x238 = 0;
}

