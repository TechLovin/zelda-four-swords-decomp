// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkActor {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ u32 mParams;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x458 - 0x3B8];
    /* 0x0458 */ u8 unk_0x0458;
    /* 0x0459 */ u8 unk_0x0459[0x137C - 0x459];
    /* 0x137C */ JPABaseEmitter* unk_0x137C;
    /* 0x1380 */ JPABaseEmitter* unk_0x1380;
} UnkActor;

extern const f32 lbl_80540288;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8024F0E8(UnkActor* self, s32 arg1);

void fn_8027769C(UnkActor* self) {
    self->unk_0x0458 = 0;
    if (self->unk_0x137C == NULL) {
        self->unk_0x137C = fn_8013CC50(self->mLayer, &self->mPos, 0x285, 0, -1, NULL, NULL, 1, lbl_80540288);
    }
    if (self->unk_0x1380 == NULL) {
        self->unk_0x1380 = fn_8013CC50(self->mLayer, &self->mPos, 0x286, 0, 3, NULL, NULL, 1, lbl_80540288);
    }
    fn_8024F0E8(self, 0x10013);
}
