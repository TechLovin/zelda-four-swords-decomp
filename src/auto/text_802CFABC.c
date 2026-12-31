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

typedef struct UnkActor_802CFABC {
    /* 0x000 */ u8 unk_0x000[0x4];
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
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
} UnkActor_802CFABC;

extern const f32 lbl_80540E58;
extern const f32 lbl_80540E68;
extern const f32 lbl_80540E6C;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_802CFABC(UnkActor_802CFABC* self) {
    self->unk_0x230 = self->unk_0x090 & 0xF;
    self->unk_0x234 = (self->unk_0x090 >> 16) & 0xF;
    self->unk_0x238 = (self->unk_0x090 >> 20) & 0xF;
    self->unk_0x244 = 0xFF;
    self->unk_0x060 = lbl_80540E68;
    self->unk_0x064 = lbl_80540E68;
    self->unk_0x068 = lbl_80540E6C;
    self->unk_0x06C = lbl_80540E6C;
    self->unk_0x080 = lbl_80540E68;
    self->unk_0x084 = lbl_80540E68;
    self->unk_0x088 = lbl_80540E6C;
    self->unk_0x08C = lbl_80540E6C;
    self->unk_0x23C = 0;
    self->unk_0x245 = 0;
    if (self->unk_0x238 == 2) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x3D1, 0, 0, NULL, NULL, 1, lbl_80540E58);
        fn_8013CC50(self->mLayer, &self->mPos, 0x3D2, 0, 0, NULL, NULL, 1, lbl_80540E58);
        self->unk_0x240 = 30;
    }
}
