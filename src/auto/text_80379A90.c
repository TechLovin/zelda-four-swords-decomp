// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size: 0xC

struct UnkRect {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 right;
    /* 0x0C */ f32 bottom;
}; // size: 0x10

class UnkActor_80379A90 {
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

    bool isTouchingWall();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ s32 mDirection;
    /* 0x094 */ u8 unk_0x094[0x198 - 0x94];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
};

extern "C" {
extern const UnkRect lbl_80475340[8];

u8 fn_801F2618(UnkActor_80379A90* actor, Vec3f* normal, s32 arg2);
void fn_80239914(UnkRect* rect, s32 layer, s32 id);
u8 fn_803798D0(UnkActor_80379A90* self);
void fn_80379A90(UnkActor_80379A90* self);
}

/* Vec3f with x and y as a paired single */
struct Vec3fPair {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
};

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    ((Vec3fPair*)dst)->xy = ((const Vec3fPair*)src)->xy;
    dst->z = src->z;
}

/* Whether the actor touches a wall; its position is left unchanged. */
static inline bool isTouchingWall(UnkActor_80379A90* self) {
    Vec3f pos;
    bool result;

    Vec3f_copy(&pos, &self->mPos);
    result = false;
    if (fn_801F2618(self, 0, 0)) {
        result = true;
    }
    Vec3f_copy(&self->mPos, &pos);
    return result;
}

void fn_80379A90(UnkActor_80379A90* self) {
    UnkRect rect;
    u8 index;

    if (self->unk_0x234 == 0 || self->unkVirtual_0x34()) {
        switch (self->unk_0x230) {
            case 0:
                if (!fn_803798D0(self)) {
                    return;
                }
                break;
            case 1: {
                Vec3f pos;
                u8 isTouching;

                Vec3f_copy(&pos, &self->mPos);
                isTouching = FALSE;
                if (fn_801F2618(self, 0, 0)) {
                    isTouching = TRUE;
                }
                Vec3f_copy(&self->mPos, &pos);
                if (!isTouching) {
                    return;
                }
                break;
            }
        }

        index = (self->mDirection & 3) + self->unk_0x230 * 4;
        rect.left = lbl_80475340[index].left;
        rect.top = lbl_80475340[index].top;
        rect.right = lbl_80475340[index].right;
        rect.bottom = lbl_80475340[index].bottom;
        rect.left += self->mPos.x;
        rect.top += self->mPos.y;
        rect.right += self->mPos.x;
        rect.bottom += self->mPos.y;
        fn_80239914(&rect, self->mLayer, self->mId);
    }
}
