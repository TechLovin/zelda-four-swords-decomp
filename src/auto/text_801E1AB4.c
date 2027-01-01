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

struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    UnkVec2() {}

    void set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
}; // size 0x8

struct UnkBox {
    /* 0x0 */ UnkVec2 min;
    /* 0x8 */ UnkVec2 max;

    UnkBox(f32 x0, f32 y0, f32 x1, f32 y1) {
        min.set(x0, y0);
        max.set(x1, y1);
    }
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
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, u32 type, s32 layer, const Vec3f* pos, u32 params, s32 arg5, s32 arg6);
void fn_8021FDB8(UnkActor* self);
s32 fn_8032D564(void* self, s32 index);
}

static inline void initChild(UnkActor* self, UnkActor* child, u8 arg1) {
    if (child != 0) {
        child->unk_0x194 = 1;
        self->unk_0x2C0 = fn_8032D564(child, (u8)child->mParams);
        if (arg1) {
            fn_8021FDB8(self);
            child->unk_0x060 = UnkBox(lbl_8053F4C0, lbl_8053F4C0, lbl_8053F4C4, lbl_8053F4C4);
            child->unk_0x070 = UnkBox(lbl_8053F4C0, lbl_8053F4C0, lbl_8053F4C4, lbl_8053F4C4);
        }
    }
}

// The first of the three actors that still exists.
static inline void* findTarget(UnkActor* self) {
    void* actor = 0;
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

// Where the rupee appears and its parameters; FALSE if there is nothing to spawn.
static inline u8 getSpawnInfo(UnkActor* self, u8 arg1, Vec3f& pos, s32& params) {
    u8 spawn = FALSE;

    if (arg1) {
        pos.set(self->mPos);
        params = 2;
        spawn = TRUE;
    } else {
        UnkActor* target = (UnkActor*)findTarget(self);

        pos.set(target->mPos);
        params = target->mParams;
        if (target->unk_0x230 == 0 || target->unk_0x230 == 15 || target->unk_0x230 == 16 || target->unk_0x230 == 1 ||
            target->unk_0x230 == 2 || target->unk_0x230 == 9 || target->unk_0x230 == 13) {
            fn_801F3668(target);
        }
        if (!target->unk_0x11C) {
            spawn = TRUE;
        }
    }
    return spawn;
}

void fn_801E1AB4(UnkActor* self, u8 arg1) {
    Vec3f pos;
    s32 params;
    u8 spawn = FALSE;

    if (arg1) {
        pos.set(self->mPos);
        params = 2;
        spawn = TRUE;
    } else {
        UnkActor* target = (UnkActor*)findTarget(self);

        pos.set(target->mPos);
        params = target->mParams;
        if (target->unk_0x230 == 0 || target->unk_0x230 == 15 || target->unk_0x230 == 16 || target->unk_0x230 == 1 ||
            target->unk_0x230 == 2 || target->unk_0x230 == 9 || target->unk_0x230 == 13) {
            fn_801F3668(target);
        }
        if (!target->unk_0x11C) {
            spawn = TRUE;
        }
    }

    if (spawn) {
        self->unk_0x230 &= ~0x8000;
        self->mChildId = fn_801F9484(fn_801F856C(), 'RUPY', self->mLayer, &pos, (params & 0xFFFF) | 0x10000, -1, -1);
        if (self->mChildId >= 0) {
            if (!arg1 && self->unk_0x2B0 >= 0) {
                self->unk_0x230 |= 0x8000;
            }
            initChild(self, (UnkActor*)fn_801F666C(fn_801F856C(), self->mChildId), arg1);
        }
        self->unk_0x2AC = -1;
        self->unk_0x2B0 = -1;
        self->unk_0x2B4 = -1;
    }
}
