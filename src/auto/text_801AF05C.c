// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

/* the actor of text_801AF678.c and text_801AF7D0.c */
typedef struct UnkActor801AF05C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x11C - 0xB4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C;
    /* 0x260 */ Vec3f unk_0x260;
    /* 0x26C */ Vec3f unk_0x26C;
    /* 0x278 */ Vec3f unk_0x278;
} UnkActor801AF05C;

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_804A33B8[3]; /* actor types: 'OKTA', 'PEAC', 'STAL' */
extern s32 lbl_804A33C4[3]; /* their parameters */
extern const f32 lbl_8053E838; /* 0.0f */
extern const f32 lbl_8053E85C;
extern const f32 lbl_8053E860;

s32 fn_80138A30(UnkStruct_8053AAF8* self);
void fn_801AF7D0(UnkActor801AF05C* self, s32 state);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline void UnkBox_set(UnkBox* box, f32 left, f32 top, f32 right, f32 bottom) {
    box->left = left;
    box->top = top;
    box->right = right;
    box->bottom = bottom;
}

static inline s32 UnkActor_spawn(const UnkActor801AF05C* self, s32 type, s32 params) {
    return fn_801F9484(fn_801F856C(), type, self->mLayer, &self->mPos, params, -1, -1);
}

void fn_801AF05C(UnkActor801AF05C* self) {
    UnkBox_set(&self->unk_0x060, lbl_8053E85C, lbl_8053E85C, lbl_8053E860, lbl_8053E860);
    UnkBox_set(&self->unk_0x080, lbl_8053E85C, lbl_8053E85C, lbl_8053E860, lbl_8053E860);
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;

    if (fn_80138A30(lbl_8053AAF8) <= 1) {
        s32 index = (self->mParams >> 8) & 0xF;
        if (index > 2) {
            index = 0;
        }
        if (UnkActor_spawn(self, lbl_804A33B8[index], lbl_804A33C4[index]) >= 0) {
            self->unk_0x11C = FALSE;
        }
        return;
    }

    self->unk_0x26C.x = self->unk_0x26C.y = self->unk_0x26C.z = lbl_8053E838;
    self->unk_0x278.x = self->unk_0x278.y = self->unk_0x278.z = lbl_8053E838;
    self->unk_0x254 = 0;
    self->unk_0x258 = -1;
    self->unk_0x25C = 0;
    self->unk_0x250 = self->mParams & 1;
    if (self->unk_0x250 == 0) {
        self->mDirection = 0;
        fn_801AF7D0(self, 0);
    } else {
        self->mDirection = 2;
        fn_801AF7D0(self, 4);
    }
    self->unk_0x260.x = self->unk_0x260.y = self->unk_0x260.z = lbl_8053E838;
    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053E838;
    self->unk_0x0B0 = 0xA042004;
    self->unk_0x230 = 0;
}
