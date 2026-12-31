// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80157C68 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x3C;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xD8 - 0x9C];
    /* 0x0D8 */ s32 unk_0xD8;
    /* 0x0DC */ s32 unk_0xDC;
    /* 0x0E0 */ u8 unk_0x0E0[0x108 - 0xE0];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x254 - 0x234];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x2A8 - 0x258];
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2AC */ Vec3f unk_0x2AC;
    /* 0x2B8 */ Vec3f unk_0x2B8; /* the position checked for a tile */
} UnkActor_80157C68;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053D378;
extern const f32 lbl_8053D388;
extern const f32 lbl_8053D3D8;

u16 fn_801F6874(s32 direction);         /* direction to angle */
u16 fn_8022461C(Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_802DE9A0(void);

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void setVec3f(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

BOOL fn_80157C68(UnkActor_80157C68* self) {
    s32 type;

    if (self->mState == 13) {
        return TRUE;
    }
    if (self->mPos.z > lbl_8053D3D8) {
        return FALSE;
    }

    self->unk_0x2B8.x = self->mPos.x;
    self->unk_0x2B8.y = self->mPos.y;
    self->unk_0x2B8.z = self->mPos.z;
    self->unk_0x2B8.x = (s32)self->unk_0x2B8.x & 0xFFF8;
    self->unk_0x2B8.y = (s32)self->unk_0x2B8.y & 0xFFF8;
    self->unk_0x2B8.x += lbl_8053D388 * sinShort(fn_801F6874(self->mDirection));
    self->unk_0x2B8.y += lbl_8053D388 * cosShort(fn_801F6874(self->mDirection));

    type = fn_8022461C(&self->unk_0x2B8, self->mLayer);
    if (type == 2 || type == 3 || type == 14) {
        if (type == 14 && fn_802DE9A0() == TRUE) {
            self->unk_0x2A8 = 1;
        }
        self->unk_0xD8 = 0;
        self->unk_0xDC = 0;
        setVec3f(&self->unk_0x3C, lbl_8053D378, lbl_8053D378, lbl_8053D378);
        setVec3f(&self->unk_0x2AC, lbl_8053D378, lbl_8053D378, lbl_8053D378);
        self->unk_0x254 = 10000;
        self->mState = 12;
        self->unk_0x108 = 200;
        return TRUE;
    }
    return FALSE;
}
