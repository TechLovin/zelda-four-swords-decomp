// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x2C];
    /* 0x044 */ f32 mVelocityZ;
    /* 0x048 */ u8 unk_0x48[0x38];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x90[0x1A0];
    /* 0x230 */ u32 unk_0x230; /* flags */
} UnkActor;

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

extern const f32 lbl_8053EFC4; /* 0.0f */
extern const f32 lbl_8053EFDC; /* 8.0f */

#pragma cplusplus on
static inline bool UnkActor_isBoxValid(const UnkActor& self) {
    return self.unk_0x88 - self.unk_0x80 > lbl_8053EFC4 && self.unk_0x8C - self.unk_0x84 > lbl_8053EFC4;
}
#pragma cplusplus reset

void fn_801CCD34(const Vec2f* pos, Vec2f* center); /* center of the 16x16 tile at pos */
u16 fn_802265FC(Vec2f* pos, s32 layer);

static inline u8 UnkActor_isLanded(UnkActor* self, Vec2f* pos) {
    u8 result = FALSE;

    switch (fn_802265FC(pos, self->mLayer)) {
        case 0:
            if (self->mPos.z <= lbl_8053EFC4) {
                result = TRUE;
            }
            break;
        case 2:
            break;
        case 1:
        default:
            result = TRUE;
            break;
    }
    return result;
}

#pragma cplusplus on
extern "C" void fn_801CE800(UnkActor* self) {
    if (UnkActor_isBoxValid(*self)) {
        Vec2f pos;
        Vec2f center;
        bool landed = false;

        Vec2f_set(&pos, self->mPos.x, self->unk_0x8C + (self->mPos.y - self->mPos.z));
        switch (fn_802265FC(&pos, self->mLayer)) {
            case 0:
                if (self->mPos.z <= lbl_8053EFC4) {
                    landed = true;
                }
                break;
            case 2:
                break;
            case 1:
            default:
                landed = true;
                break;
        }
        if (landed) {
            fn_801CCD34(&pos, &center);
            self->mPos.y = center.y - lbl_8053EFDC - self->unk_0x8C;
            self->mPos.z = lbl_8053EFC4;
            self->mVelocityZ = lbl_8053EFC4;
            self->unk_0x230 |= 8;
        }
    }
}
#pragma cplusplus reset
