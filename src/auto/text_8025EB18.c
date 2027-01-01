// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    void addXY(f32 offsetX, f32 offsetY) {
        f32 newX = x + offsetX;
        f32 newY = y + offsetY;

        x = newX;
        y = newY;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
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
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos); // is the position blocked?
};

struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4; // position to check
    /* 0x0300 */ u8 unk_0x300[0x3B4 - 0x300];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0xD64 - 0x3B8];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0x0D68 */ s32 unk_0xD68; // actor id
    /* 0x0D6C */ u8 unk_0xD6C[0xD70 - 0xD6C];
    /* 0x0D70 */ s32 unk_0xD70; // player index, 0-3 when valid
};

extern "C" {
void* fn_801F856C(void);
UnkActor* fn_801F666C(void* manager, s32 id);
u16 fn_8022461C(const Vec3f* pos, s32 layer);
u8 fn_802265DC(const Vec3f* pos, s32 layer, u8 arg2);
s32 fn_8023DE58(s32 index); // the player's layer
u8 fn_802684A4(UnkPlayer* player, const Vec3f* pos, s32 layer);
UnkScene* fn_802D6A9C(void);
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u8 UnkPlayer_isUnk0xD64Set(const UnkPlayer* player) {
    return player->unk_0xD64 == 1;
}

static inline u8 UnkPlayer_isUnk0xD70Set(const UnkPlayer* player) {
    if (UnkPlayer_isUnk0xD64Set(player) == TRUE && player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) {
        return TRUE;
    }
    return FALSE;
}

static inline const UnkBox& getLayerBox(s32 layer) {
    return fn_802D6A9C()->getLayerBox(layer);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" u8 fn_8025EB18(UnkPlayer* self) {
    if (UnkPlayer_isUnk0xD70Set(self) && self->mLayer == 8 && fn_8023DE58(self->unk_0xD70) < 8) {
        Vec3f pos;

        Vec3f_copy(&pos, &self->unk_0x2F4);
        const UnkBox& to = getLayerBox(fn_8023DE58(self->unk_0xD70));
        f32 x = to.left;
        f32 y = to.top;
        const UnkBox& from = getLayerBox(self->mLayer);
        pos.x += x - from.left;
        pos.y += y - from.top;

        u16 type = fn_8022461C(&pos, fn_8023DE58(self->unk_0xD70));
        if ((fn_802265DC(&pos, fn_8023DE58(self->unk_0xD70), 1) && type != 0xE && type != 0x39 && type != 0xD) ||
            fn_802684A4(self, &pos, fn_8023DE58(self->unk_0xD70))) {
            self->unk_0x2F4.x = self->mPos.x;
            self->unk_0x2F4.y = self->mPos.y;
            return TRUE;
        }
    } else {
        u16 type = fn_8022461C(&self->unk_0x2F4, self->mLayer);
        if (UnkPlayer_isUnk0xD70Set(self)) {
            if ((fn_802265DC(&self->unk_0x2F4, self->mLayer, 1) && type != 0xE && type != 0x39 && type != 0xD) ||
                fn_802684A4(self, &self->unk_0x2F4, self->mLayer)) {
                self->unk_0x2F4.x = self->mPos.x;
                self->unk_0x2F4.y = self->mPos.y;
                return TRUE;
            }
        } else {
            UnkActor* actor = fn_801F666C(fn_801F856C(), self->unk_0xD68);
            if (actor != NULL && actor->unkVirtual_0x4C(self->mLayer, &self->unk_0x2F4)) {
                self->unk_0x2F4.x = self->mPos.x;
                self->unk_0x2F4.y = self->mPos.y;
                return TRUE;
            }
        }
    }
    return FALSE;
}
#pragma cplusplus reset
