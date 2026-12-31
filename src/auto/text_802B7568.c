// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkActor_802B7568 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x90; /* packed parameters */
    /* 0x094 */ u8 unk_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x1A4 - 0x170];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x230 - 0x1A8];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ const char* unk_0x248;
} UnkActor_802B7568;

extern void* lbl_8053AC98;
extern const f32 lbl_80540AA0;
extern const f32 lbl_80540AA8;
extern const f32 lbl_80540AAC;
extern const f32 lbl_80540AB0;
extern const f32 lbl_80540AB4;

void fn_8029D8F0(void* self, Vec3f* pos, s32 layer, s32 arg3, s32 arg4);
void* fn_802D6A9C(void);
u8 fn_802D7544(void* self, s32 index);
const char* fn_802D9C4C(void* self);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void callFn_8029D8F0(f32 x, f32 y, f32 z, s32 layer, s32 arg3, s32 arg4) {
    Vec3f pos;

    Vec3f_set(&pos, x, y, z);
    fn_8029D8F0(lbl_8053AC98, &pos, layer, arg3, arg4);
}

void fn_802B7568(UnkActor_802B7568* self) {
    self->unk_0x238 = (self->unk_0x90 >> 22) & 0x1F;
    self->mPos.x += lbl_80540AA0;
    self->unk_0x60 = lbl_80540AA8;
    self->unk_0x64 = lbl_80540AAC;
    self->unk_0x68 = lbl_80540AB0;
    self->unk_0x6C = lbl_80540AB4;
    self->unk_0x1A4 = 1;
    if (self->mLayer < 8) {
        self->unk_0x244 = 1;
    } else {
        self->unk_0x244 = 8;
    }
    self->unk_0x23C = 2;
    self->unk_0x234 = 0;
    self->unk_0x248 = fn_802D9C4C(fn_802D6A9C());
    self->unk_0x230 = 0;
    self->unk_0x240 = 0;
    if (fn_802D7544(fn_802D6A9C(), self->unk_0x16C)) {
        Vec3f pos;

        pos.x = self->mPos.x - lbl_80540AA0;
        pos.y = self->mPos.y;
        pos.z = self->mPos.z;
        fn_8029D8F0(lbl_8053AC98, &pos, self->mLayer, self->unk_0x244, 0);
        self->unk_0x11C = 0;
    }
}
