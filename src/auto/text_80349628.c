/* Functions from 0x80349628 to 0x803496F0, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x108 - 0x70];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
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
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ s16 unk_0x260;
    /* 0x262 */ u8 unk_0x262;
    /* 0x263 */ u8 unk_0x263;
    /* 0x264 */ u8 unk_0x264;
    /* 0x265 */ u8 unk_0x265;
    /* 0x268 */ Vec3f unk_0x268;
    /* 0x274 */ Vec3f unk_0x274;
    /* 0x280 */ Vec3f unk_0x280;
    /* 0x28C */ Vec3f unk_0x28C;
    /* 0x298 */ Vec3f unk_0x298;
} UnkActor;

extern const f32 lbl_80542484; /* 0.0f */
extern const f32 lbl_80542494; /* 8.0f */
extern const f32 lbl_8054249C; /* 5.0f */
extern const f32 lbl_805424A8; /* 32.0f */
extern const f32 lbl_805424C8; /* -8.0f */

void fn_80349628(UnkActor* self) {
    self->unk_0x108 = 8;
    self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_80542484;
    self->unk_0x298.x = self->unk_0x298.y = self->unk_0x298.z = lbl_80542484;
    self->unk_0x268.x = self->unk_0x268.y = self->unk_0x268.z = lbl_80542484;
    self->unk_0x274.x = self->unk_0x274.y = self->unk_0x274.z = lbl_80542484;
    self->unk_0x280.x = self->unk_0x280.y = self->unk_0x280.z = lbl_80542484;
    self->unk_0x28C.x = self->unk_0x28C.y = self->unk_0x28C.z = lbl_80542484;
    self->unk_0x258 = lbl_8054249C;
    self->unk_0x25C = lbl_805424A8;
    self->unk_0x248 = 0;
    self->unk_0x260 = 0;
    self->unk_0x254 = 0;
    self->unk_0x234 = 120;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = -1;
    self->unk_0x24C = self->unk_0x250 = -1;
    self->unk_0x262 = 0;
    self->unk_0x263 = 0;
    self->unk_0x264 = 0;
    self->unk_0x265 = 0;
    self->unk_0x060.left = lbl_805424C8;
    self->unk_0x060.top = lbl_805424C8;
    self->unk_0x060.right = lbl_80542494;
    self->unk_0x060.bottom = lbl_80542494;
    self->unk_0x230 = 0;
}
