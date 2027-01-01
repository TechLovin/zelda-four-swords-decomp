// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    void set(const Vec3f& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;

    UnkBox(f32 l, f32 t, f32 r, f32 b) : left(l), top(t), right(r), bottom(b) {}
}; // size 0x10

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ UnkBox unk_0x070;
    /* 0x080 */ u8 unk_0x080[0x90 - 0x80];
    /* 0x090 */ u32 mParams; // for 'RUPY', the low byte is the rupee type
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x194 - 0x11D];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ s32 unk_0x230; // flags, a state in rupees
    /* 0x234 */ u8 unk_0x234[0x2AC - 0x234];
    /* 0x2AC */ s32 unk_0x2AC; // actor ids, -1 if none
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
    /* 0x2B8 */ u8 unk_0x2B8[0x2BC - 0x2B8];
    /* 0x2BC */ s32 mChildId;
    /* 0x2C0 */ s32 unk_0x2C0;
};

extern "C" {
extern const f32 lbl_8053F4C0; // 1.0f
extern const f32 lbl_8053F4C4; // -1.0f

void fn_801E1AB4(UnkActor* self, u8 arg1);
void fn_801F3668(UnkActor* self);
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, u32 type, s32 layer, const Vec3f* pos, u32 params, s32 arg5, s32 arg6);
void fn_8021FDB8(UnkActor* self);
s32 fn_8032D564(void* self, s32 index);
}

// The first of the three actors that still exists.
static inline UnkActor* findTarget(UnkActor* self) {
    UnkActor* actor = 0;
    s32 id = self->unk_0x2AC;

    if (id >= 0) {
        actor = fn_801F666C(fn_801F856C(), id);
    }
    if (actor == 0) {
        id = self->unk_0x2B0;
        if (id >= 0) {
            actor = fn_801F666C(fn_801F856C(), id);
        }
    }
    if (actor == 0) {
        id = self->unk_0x2B4;
        if (id >= 0) {
            actor = fn_801F666C(fn_801F856C(), id);
        }
    }
    return actor;
}
