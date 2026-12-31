/* Functions from 0x803703C8 to 0x803704E8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0xC];
    /* 0x020 */ f32 unk_0x020;
    /* 0x024 */ u8 unk_0x024[0x155];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x67A];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ u8 unk_0x7FC[0xC];
    /* 0x808 */ f32 unk_0x808;
    /* 0x80C */ f32 unk_0x80C;
    /* 0x810 */ f32 unk_0x810;
    /* 0x814 */ f32 unk_0x814;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkActor_803703C8 {
    /* 0x000 */ u8 unk_0x000[0x244];
    /* 0x244 */ f32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x4];
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x4];
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
} UnkActor_803703C8;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80542DC4; /* 0.0f */
extern const f32 lbl_80542DF4; /* 2304.0f */
extern const f32 lbl_80542DF8;
extern const f32 lbl_80542DFC;

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x808 = x0;
        camera->unk_0x80C = y0;
        camera->unk_0x810 = x1;
        camera->unk_0x814 = y1;
        camera->unk_0x7F6 = 0;
    }
}

void fn_803703C8(UnkActor_803703C8* self) {
    f32 bottom, top, y, x;
    f32 cameraX = -lbl_8053AB10->unk_0x24->unk_0x010;
    f32 cameraY = -lbl_8053AB10->unk_0x24->unk_0x020;

    if (fabsf(cameraX - lbl_80542DF4) < fabsf(self->unk_0x250)) {
        self->unk_0x250 = lbl_80542DC4;
        self->unk_0x244 = lbl_80542DF4;
    } else {
        self->unk_0x244 += self->unk_0x250;
    }

    if (fabsf(cameraY - lbl_80542DF8) < fabsf(self->unk_0x254)) {
        self->unk_0x254 = lbl_80542DC4;
        self->unk_0x248 = lbl_80542DF8;
    } else {
        self->unk_0x248 += self->unk_0x254;
    }

    if (fabsf(self->unk_0x25C - lbl_80542DFC) < fabsf(self->unk_0x260)) {
        self->unk_0x260 = lbl_80542DC4;
        self->unk_0x260 = lbl_80542DFC;
    } else {
        self->unk_0x25C += self->unk_0x260;
    }

    y = self->unk_0x248;
    bottom = y + self->unk_0x25C;
    top = y - self->unk_0x25C;
    x = self->unk_0x244;

    lbl_8053AB10->unk_0x24->unk_0x179 = 1;
    requestUnk7F8(lbl_8053AB10->unk_0x24, 5, x, top, x, bottom);
}
