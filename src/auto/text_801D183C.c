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

class UnkActor {
public:
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x338 - 0x18];
    /* 0x338 */ s32 mPlayer;
};

extern "C" {
extern const f32 lbl_8053F028; /* 0.0f */

void fn_801CD150(const Vec3f* src, Vec3f* dst);
u8 fn_801CF888(UnkActor* self, const Vec3f* from, const Vec3f* to, s32 layer);
u8 fn_801F320C(const UnkActor* self, s32 player);
u8 fn_801F329C(UnkActor* self, s32 player);
void fn_8022E114(s32 player, Vec3f* pos); /* gets the player's position */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_801D183C(UnkActor* self, f32 radius) {
    s32 player;
    BOOL result = FALSE;
    if (self->mPlayer >= 0 && self->mPlayer < 4 && fn_801F320C(self, self->mPlayer)) {
        Vec3f target;
        Vec3f shared;
        Vec3f pos;
        player = self->mPlayer;
        fn_8022E114(player, &pos);
        if (fn_801F329C(self, player)) {
            fn_801CD150(&pos, &shared);
            target.set(shared);
        } else {
            target.set(pos);
        }
        if (lbl_8053F028 == radius ||
            (target.x - self->mPos.x) * (target.x - self->mPos.x) +
                    (target.y - self->mPos.y) * (target.y - self->mPos.y) <=
                radius * radius) {
            if (!fn_801CF888(self, &self->mPos, &target, self->mLayer)) {
                result = TRUE;
            }
        }
    }
    return result;
}
#pragma cplusplus reset
