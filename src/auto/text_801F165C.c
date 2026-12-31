// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;

    bool isOutside(const Vec3f& pos) const {
        return pos.x < left || pos.y < top || pos.x >= right || pos.y >= bottom;
    }
}; // size 0x10

struct UnkScene {
    const UnkBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
};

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
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos);
};

extern "C" UnkScene* fn_802D6A9C(void);

/* TRUE if pos is outside the layer's box, or the actor's own check (0x4C) says so. */
extern "C" BOOL fn_801F165C(UnkActor* self, s32 layer, const Vec3f* pos) {
    UnkScene* scene = fn_802D6A9C();
    const UnkBox* box;
    BOOL result;

    if (layer < 8) {
        box = &scene->unk_0xCC;
    } else {
        box = &scene->unk_0xDC;
    }

    result = FALSE;
    if (self->unkVirtual_0x4C(layer, pos) || pos->x < box->left || pos->y < box->top || pos->x >= box->right ||
        pos->y >= box->bottom) {
        result = TRUE;
    }
    return result;
}

#pragma cplusplus reset
