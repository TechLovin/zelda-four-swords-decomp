// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80121ABC {
    /* 0x000 */ u8 pad_0x0[0x11D];
    /* 0x11D */ u8 unk_0x11D;
} UnkActor_80121ABC;

#pragma cplusplus on

class UnkStruct_80121ABC {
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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x332 - 0x18];
    /* 0x332 */ u8 unk_0x332;
    /* 0x333 */ u8 pad_0x333[0x360 - 0x333];
    /* 0x360 */ s32 count;
    /* 0x364 */ s32 ids[1]; // actor ids, real length unknown
};

extern "C" {
extern u8 lbl_8053AAA0;
extern const f32 lbl_8053C9B0;
extern const f32 lbl_8053C9BC;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80121ABC(UnkStruct_80121ABC* self);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline UnkActor_80121ABC* getActor(s32 id) {
    return (UnkActor_80121ABC*)fn_801F666C(fn_801F856C(), id);
}

static inline s32 createActor(UnkStruct_80121ABC* self, s32 index, Vec3f* pos) {
    self->ids[index] = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, pos, 0, -1, -1);
    return self->ids[index];
}

void fn_80121ABC(UnkStruct_80121ABC* self) {
    s32 i;

    lbl_8053AAA0 = 0;
    self->unkVirtual_0x7C();
    if (self->unk_0x332 != 0) {
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.x -= lbl_8053C9BC;
        for (i = 0; i < self->count; i++) {
            pos.x += lbl_8053C9B0;
            self->ids[i] = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, &pos, 0, -1, -1);
            s32 id = self->ids[i];
            if (id < 0) {
                break;
            }
            UnkActor_80121ABC* actor = getActor(id);
            if (actor != NULL) {
                actor->unk_0x11D = 0;
            }
        }
    }
}
