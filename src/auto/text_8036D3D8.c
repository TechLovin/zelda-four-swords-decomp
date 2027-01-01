// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 unk_0x0;
    /* 0x4 */ f32 unk_0x4;
    /* 0x8 */ f32 unk_0x8;
    /* 0xC */ f32 unk_0xC;
} UnkBox;

typedef struct UnkActor_8036D3D8 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mParentId;
} UnkActor_8036D3D8;

#pragma cplusplus on

class UnkStruct_8036D3D8 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams; // bits 4-5: index, 0 for the one that spawns the others
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x198 - 0x10C];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 mChildIds[3]; // ids of the 'PSW2' actors
    /* 0x240 */ u8 unk_0x240[0x24C - 0x240];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250;
    /* 0x251 */ u8 unk_0x251[0x254 - 0x251];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
};

extern "C" {
extern const f32 lbl_80542CD8; /* 0.0f */
extern const f32 lbl_80542CE0;
extern const f32 lbl_80542CF4;
extern const f32 lbl_80542D04;

void fn_801F3668(UnkStruct_8036D3D8* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_8036D3D8(UnkStruct_8036D3D8* self);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void UnkBox_set(UnkBox* box, f32 a, f32 b, f32 c, f32 d) {
    box->unk_0x0 = a;
    box->unk_0x4 = b;
    box->unk_0x8 = c;
    box->unk_0xC = d;
}

static inline s32 spawnActor(s32 type, s32 layer, const Vec3f* pos, s32 params) {
    return fn_801F9484(fn_801F856C(), type, layer, pos, params, -1, -1);
}

static inline UnkActor_8036D3D8* getActor(s32 id) {
    return (UnkActor_8036D3D8*)fn_801F666C(fn_801F856C(), id);
}

void fn_8036D3D8(UnkStruct_8036D3D8* self) {
    if (((self->mParams >> 4) & 3) == 0) {
        s32 i;

        for (i = 0; i < 3; i++) {
            s32 index = i + 1;
            Vec3f spawnPos;
            Vec3f offset;
            Vec3f pos;

            self->mChildIds[i] = -1;
            u32 params = (self->mParams & ~0x07FFFFF0) | (index << 4);
            f32 offsetX = lbl_80542CF4 * index;
            Vec3f_copy(&pos, &self->mPos);
            Vec3f_set(&offset, offsetX, lbl_80542CD8, lbl_80542CD8);
            Vec3f_add(&pos, &offset);
            Vec3f_copy(&spawnPos, &pos);
            s32 id = fn_801F9484(fn_801F856C(), 'PSW2', self->mLayer, &spawnPos, params, -1, -1);
            self->mChildIds[i] = id;
            id = self->mChildIds[i];
            if (id >= 0) {
                getActor(id)->mParentId = self->mId;
            } else {
                fn_801F3668(self);
            }
        }
    }

    UnkBox_set(&self->unk_0x060, lbl_80542D04, lbl_80542D04, lbl_80542CE0, lbl_80542CE0);
    UnkBox_set(&self->unk_0x080, lbl_80542CD8, lbl_80542CD8, lbl_80542CD8, lbl_80542CD8);
    self->unk_0x108 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = self->unkVirtual_0x34();
    if (self->unk_0x250 != 0) {
        self->unk_0x254 = lbl_80542CE0;
        self->mPos.y = self->unk_0x024.y + self->unk_0x254;
    } else {
        self->unk_0x254 = lbl_80542CD8;
    }
    Vec3f_set(&self->mVelocity, lbl_80542CD8, lbl_80542CD8, lbl_80542CD8);
    self->unk_0x258 = 0;
    self->unk_0x25C = -1;
    self->unk_0x260 = 0;
}
