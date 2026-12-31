// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    void set(const Vec3f& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

extern "C" {
s32 fn_8023DE58(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_801CD150(const Vec3f* src, Vec3f* dst);
}

class UnkStruct_801F32F4 {
public:
    /* same check as fn_801F329C */
    bool isShared(s32 player) const {
        bool result = false;
        if (fn_8023DE58(player) < 8 && unk_0x004 == 8) {
            result = true;
        }
        return result;
    }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x1AC - 0x8];
    /* 0x1AC */ Vec3f unk_0x1AC[4]; /* target positions, one per player */
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801F32F4(UnkStruct_801F32F4* self) {
    for (s32 i = 0; i < 4; i++) {
        if (self->isShared(i)) {
            Vec3f pos;
            fn_801CD150(fn_8023E724(i), &pos);
            self->unk_0x1AC[i].set(pos);
        } else {
            self->unk_0x1AC[i].set(*fn_8023E724(i));
        }
    }
}
#pragma cplusplus reset
