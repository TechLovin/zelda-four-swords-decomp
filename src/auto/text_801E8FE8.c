// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8053AB10_0x28;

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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; // state
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x3C0 - 0x250];
    /* 0x3C0 */ JPABaseEmitter* unk_0x3C0;
} UnkActor;

extern const f32 lbl_8053F5FC; // 0.0f
extern const f32 lbl_8053F600;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_801E9B58(UnkActor* self);

s32 fn_801E8FE8(UnkActor* self) {
    if (self->unk_0x248 == 0 &&
        self->unk_0x060.right - self->unk_0x060.left > lbl_8053F5FC &&
        self->unk_0x060.bottom - self->unk_0x060.top > lbl_8053F5FC &&
        fn_801E9B58(self) >= 0) {
        self->unk_0x230 |= 0x2000;
        if (self->unk_0x3C0 != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
            fn_800EC240(manager, self->unk_0x3C0);
        }
        self->unk_0x3C0 = fn_8013CC50(self->mLayer, &self->mPos, 0x260, 0, -2, NULL, NULL, 1, lbl_8053F600);
        self->unk_0x24C = 0;
        self->unk_0x248 = 1;
    }
    return 0;
}
