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

typedef struct UnkActor_803554B8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x2C0 - 0x18];
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
} UnkActor_803554B8;

extern const f32 lbl_80542798;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_803554B8* actor, u32 soundId, s32 arg2);
void fn_801F3668(UnkActor_803554B8* self);

void fn_803554B8(UnkActor_803554B8* self) {
    u16 effect0;
    u16 effect1;
    u16 effect2;

    switch (self->unk_0x2C0) {
    case 0:
        switch (self->unk_0x2C4) {
        case 0:
            effect0 = 0xA1;
            effect1 = 0xA2;
            effect2 = 0xA3;
            break;
        case 1:
            effect0 = 0x9B;
            effect1 = 0x9C;
            effect2 = 0x9D;
            break;
        }
        break;
    case 1:
        switch (self->unk_0x2C4) {
        case 0:
            effect0 = 0xA4;
            effect1 = 0xA5;
            effect2 = 0xA6;
            break;
        case 1:
            effect0 = 0x9E;
            effect1 = 0x9F;
            effect2 = 0xA0;
            break;
        }
        break;
    }

    fn_8013CC50(self->mLayer, &self->mPos, effect0, 1, 0, NULL, NULL, 1, lbl_80542798);
    fn_8013CC50(self->mLayer, &self->mPos, effect1, 1, 0, NULL, NULL, 1, lbl_80542798);
    fn_8013CC50(self->mLayer, &self->mPos, effect2, 1, 0, NULL, NULL, 1, lbl_80542798);
    fn_801F0E34(self, 0x30003, 0);
    fn_801F3668(self);
}
