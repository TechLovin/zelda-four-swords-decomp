// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x3C4];
    /* 0x03C4 */ u16 unk_0x3C4; // animation
    /* 0x03C6 */ u8 unk_0x3C6[0x43E - 0x3C6];
    /* 0x043E */ u8 unk_0x43E;
    /* 0x043F */ u8 unk_0x43F[0xD60 - 0x43F];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
    /* 0x0D64 */ u8 unk_0xD64[0x1240 - 0xD64];
    /* 0x1240 */ s32 unk_0x1240; // state
} UnkPlayer;

#pragma cplusplus on

extern "C" {
Vec3f* fn_80238430(s32 index); /* position of an active player */
u8 fn_8026E5F8(UnkPlayer* self, const Vec2f* pos);

void fn_80242CB0(UnkPlayer* self);
}

/* same test as fn_80241380 */
static inline bool isState_80241380(UnkPlayer* self) {
    return self->unk_0x1240 == 0 || self->unk_0x1240 == 2 || self->unk_0x1240 == 3 ||
           self->unk_0x1240 == 4 || self->unk_0x1240 == 8 || self->unk_0x1240 == 0x4A ||
           self->unk_0x1240 == 0x4B;
}

/* same test as fn_80241200 */
static inline bool isState_80241200(UnkPlayer* self) {
    return self->unk_0x1240 == 1 || (self->unk_0x3C4 >= 0x1BF && self->unk_0x3C4 < 0x1C6);
}

void fn_80242CB0(UnkPlayer* self) {
    if (self->unk_0x43E == 1) {
        if ((isState_80241380(self) || self->unk_0x1240 == 0x12) && !isState_80241200(self)) {
            if (self->unk_0xD60 < 0) {
                self->unk_0x43E = 0;
            } else {
                Vec3f* target = fn_80238430(self->unk_0xD60);
                Vec2f pos;

                pos.x = target->x;
                pos.y = target->y;
                if (fn_8026E5F8(self, &pos)) {
                    self->unk_0x43E = 0;
                }
            }
        }
    }
}
