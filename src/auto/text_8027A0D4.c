// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ u32 mParams;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x458 - 0x3B8];
    /* 0x0458 */ u8 unk_0x0458;
    /* 0x0459 */ u8 unk_0x0459[0x1308 - 0x459];
    /* 0x1308 */ UnkEffect* mEffect;
    /* 0x130C */ u8 unk_0x130C[4];
} UnkActor;

extern const f32 lbl_8054029C;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F856C(void); /* actor manager */
void* fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_8024F0E8(UnkActor* self, s32 arg1);

void fn_8027A0D4(UnkActor* self) {
    self->unk_0x0458 = 0;
    if (self->mEffect == NULL) {
        self->mEffect = fn_8013CC50(self->mLayer, &self->mPos, 0x565, 0, -1, NULL, self->unk_0x130C, 1, lbl_8054029C);
    }
    fn_801F9484(fn_801F856C(), 'PEFF', self->mLayer, &self->mPos, (self->mParams & 3) | 0x10, -1, -1);
    fn_8024F0E8(self, 0x2002A);
}
