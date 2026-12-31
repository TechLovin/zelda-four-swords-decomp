// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: this uses virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on

extern const f32 lbl_80540D58; /* 8.0f */

#pragma pack(4)
struct Vec3fPair {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
}; // size 0xC
#pragma pack()

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

class UnkActor {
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
    /* 0x5C */ virtual u8 isNear(f32 a, f32 b, f32 range);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198; // id of an actor to skip
};

extern "C" {
UnkScene* fn_802D6A9C(void);
void* fn_801F856C(void); /* actor manager */
UnkActor* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
u8 fn_802C1970(UnkActor* self, s32 layer, Vec3f* pos);
void fn_802C2B64(UnkActor* self);
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_802C8530(UnkActor* self) {
    s32 id = -1;
    s32 layer = self->mLayer;

    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer)) {
        return FALSE;
    }

    while (TRUE) {
        id = fn_801F78F4(fn_801F856C(), 'KEY0', id);
        if (id < 0) {
            return FALSE;
        }
        if (id == self->unk_0x198) {
            continue;
        }
        UnkActor* key = fn_801F666C(fn_801F856C(), id);
        if (key == NULL) {
            continue;
        }
        Vec3f pos;
        Vec3f_copy(&pos, &key->mPos);
        if (self->mLayer != key->mLayer) {
            continue;
        }
        if (!self->isNear(lbl_80540D58 + self->mPos.x, pos.x, lbl_80540D58)) {
            continue;
        }
        if (!self->isNear(lbl_80540D58 + self->mPos.y, pos.y, lbl_80540D58)) {
            continue;
        }
        if (!self->isNear(self->mPos.z, pos.z, lbl_80540D58)) {
            continue;
        }
        if (!fn_802C1970(key, self->mLayer, &self->mPos)) {
            continue;
        }
        fn_802C2B64(key);
        return TRUE;
    }
}
#pragma cplusplus reset
