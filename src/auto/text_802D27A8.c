// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor_802D27A8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 unk_0x090; /* spawn parameters */
    /* 0x094 */ s16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ UnkEffect* mEffect;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254;
} UnkActor_802D27A8;

extern const f32 lbl_80540ECC;
extern const f32 lbl_80540ED0;
extern const f32 lbl_80540F08;
extern const f32 lbl_80540F0C;
extern const f32 lbl_80540F10;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_802D27A8(UnkActor_802D27A8* self) {
    self->unk_0x240 = self->unk_0x090 & 0x7F;
    self->unk_0x234 = (self->unk_0x090 >> 7) & 0x1F;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x060 = lbl_80540F08;
    self->unk_0x064 = lbl_80540F08;
    self->unk_0x068 = lbl_80540ED0;
    self->unk_0x06C = lbl_80540ED0;
    self->unk_0x080 = lbl_80540F0C;
    self->unk_0x084 = lbl_80540F0C;
    self->unk_0x088 = lbl_80540F10;
    self->unk_0x08C = lbl_80540F10;
    self->unk_0x254 = 0xFF;
    self->unk_0x094 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->mEffect = NULL;
    self->unk_0x244 = 0;
    if (self->unk_0x234 == 1) {
        self->mEffect = fn_8013CC50(self->mLayer, &self->mPos, 0x1A8, 0, 0, NULL, NULL, 1, lbl_80540ECC);
    }
    self->unk_0x250 = 4;
}
