// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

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
    /* 0x018 */ u8 unk_0x018[0x2C4 - 0x18];
    /* 0x2C4 */ JPABaseEmitter* unk_0x2C4;
} UnkActor;

extern const f32 lbl_8053FCD4;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);
u8 fn_80219E04(UnkActor* self);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_8021B5C4(UnkActor* self) {
    s32 layer;
    s8 arg4;

    if (self->unk_0x2C4 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x2C4);
        self->unk_0x2C4 = NULL;
    }
    layer = self->mLayer;
    arg4 = 0;
    if (fn_80219E04(self)) {
        arg4 = -6;
    }
    self->unk_0x2C4 = fn_8013CC50(layer, &self->mPos, 0x344, 0, arg4, NULL, NULL, 1, lbl_8053FCD4);
}
