// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x218];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0xC];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x10];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x30];
    /* 0x28C */ f32 unk_0x28C;
} UnkActor;

extern const f32 lbl_805425E8;
extern const f32 lbl_805425F0;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

void fn_803513C0(UnkActor* self) {
    s32 layer = self->mLayer;

    if (layer >= 8) {
        if (layer >= 8) {
            fn_801F9484(fn_801F856C(), 'KMRI', layer, &self->mPos, 0x83, -1, -1);
            self->unk_0x28C = lbl_805425F0;
        } else {
            fn_8013CC50(layer, &self->mPos, 0x503, 1, 0, NULL, NULL, 1, lbl_805425E8);
        }
        fn_801F0E34(self, 0x30003, 0);
    } else {
        fn_8013CC50(layer, &self->mPos, 0x459, 0, -3, NULL, NULL, 1, lbl_805425F0);
        fn_8013CC50(self->mLayer, &self->mPos, 0x45A, 0, -3, NULL, NULL, 1, lbl_805425F0);
        fn_8013CC50(self->mLayer, &self->mPos, 0x45B, 0, -3, NULL, NULL, 1, lbl_805425F0);
    }
    fn_801F0E34(self, 0x30065, 0);
    self->unk_0x254 = 30;
    self->unk_0x258 = 12;
    self->unk_0x230 = 0;
    self->unk_0x240 = 10;
}
