// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3FC - 0x14];
    /* 0x03FC */ u8 unk_0x03FC; /* frame counter */
    /* 0x03FD */ u8 unk_0x03FD; /* animation frame */
    /* 0x03FE */ u8 unk_0x03FE[0x1308 - 0x3FE];
    /* 0x1308 */ UnkEffect* mEffect;
    /* 0x130C */ u8 unk_0x130C[4];
    /* 0x1310 */ Vec3f unk_0x1310;
    /* 0x131C */ u8 unk_0x131C[4];
    /* 0x1320 */ Vec3f unk_0x1320;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_805402D8;

static inline void setVec3f(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

u8 fn_80251AEC(UnkActor* self, s32 state); /* requests a state change */
void fn_80268B3C(UnkActor* self);

void fn_80279FE8(UnkActor* self) {
    self->unk_0x03FC++;
    if (lbl_8053AAF8->unk_0x7F != 0) {
        if (self->unk_0x03FC >= 120) {
            fn_80251AEC(self, 0);
        }
    } else if (self->unk_0x03FC >= 90) {
        fn_80251AEC(self, 0);
    }
    self->unk_0x03FD = (self->unk_0x03FC / 6) % 4;
    fn_80268B3C(self);
    if (self->mEffect != NULL) {
        setVec3f(&self->unk_0x1320, self->mPos.x, self->mPos.y, lbl_805402D8 + self->mPos.z);
        self->unk_0x1310.x = self->unk_0x1320.x;
        self->unk_0x1310.y = self->unk_0x1320.y;
        self->unk_0x1310.z = self->unk_0x1320.z;
    }
}
