/* Functions from 0x801B49DC to 0x801B4AE8, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkRect {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} UnkRect;

typedef struct UnkActor_801B49DC {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ UnkRect unk_0x070;
    /* 0x080 */ u8 unk_0x080[0x90 - 0x80];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x1A8 - 0x96];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x230 - 0x1A9];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 mType;     /* mParams bits 0-7 */
    /* 0x254 */ s32 unk_0x254; /* mParams bits 22-26 */
    /* 0x258 */ s32 unk_0x258; /* mParams bits 8-11 */
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0x26C - 0x260];
    /* 0x26C */ Vec3f mInitialPos;
} UnkActor_801B49DC;

extern const f32 lbl_8053E9C0;
extern const f32 lbl_8053E9EC;
extern const f32 lbl_8053EA08;

void fn_801B49DC(UnkActor_801B49DC* self) {
    self->unk_0x060.x0 = lbl_8053EA08;
    self->unk_0x060.y0 = lbl_8053EA08;
    self->unk_0x060.x1 = lbl_8053E9EC;
    self->unk_0x060.y1 = lbl_8053E9EC;
    self->unk_0x070.x0 = lbl_8053EA08;
    self->unk_0x070.y0 = lbl_8053EA08;
    self->unk_0x070.x1 = lbl_8053E9EC;
    self->unk_0x070.y1 = lbl_8053E9EC;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->mType = self->mParams & 0xFF;
    self->unk_0x254 = (self->mParams >> 22) & 0x1F;
    self->unk_0x258 = (self->mParams >> 8) & 0xF;
    self->unk_0x24C = 0;
    self->mInitialPos.x = self->mPos.x;
    self->mInitialPos.y = self->mPos.y;
    self->mInitialPos.z = self->mPos.z;
    self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_8053E9C0;
    self->unk_0x25C = 0;
    self->unk_0x094 = 0;
    self->unk_0x1A8 = 0;

    switch (self->mType) {
        case 0:
            self->mState = 0;
            break;
        case 2:
            self->mState = 1;
            break;
        case 1:
            self->mState = 2;
            break;
        case 3:
        case 7:
            self->mState = 4;
            break;
        default:
            self->mState = 10;
            break;
    }
}
