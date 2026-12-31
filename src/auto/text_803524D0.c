// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ JPABaseEmitter* unk_0x234;
    /* 0x238 */ JPABaseEmitter* unk_0x238;
} UnkActor;

extern const f32 lbl_805426A0;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_803524D0(UnkActor* self) {
    self->unk_0x234 = NULL;
    self->unk_0x238 = NULL;
    if (self->unk_0x234 == NULL) {
        self->unk_0x234 = fn_8013CC50(self->mLayer, &self->mPos, 0x447, -1, 0, NULL, NULL, 1, lbl_805426A0);
    }
    if (self->unk_0x238 == NULL) {
        self->unk_0x238 = fn_8013CC50(self->mLayer, &self->mPos, 0x448, -1, 0, NULL, NULL, 1, lbl_805426A0);
    }
}
