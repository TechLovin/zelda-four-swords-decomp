// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec2f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // layers 0-7
    /* 0xDC */ TBox2 unk_0xDC; // layers 8 and up

    const TBox2& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x2A1];
    /* 0x2A1 */ u8 unk_0x2A1;

    s32 getUnk2A1() const { return unk_0x2A1; }
};

struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x324 - 0x14];
    /* 0x324 */ Vec3f unk_0x324; // target position
    /* 0x330 */ u8 unk_0x330[0x344 - 0x330];
    /* 0x344 */ Vec3f mVelocity;
    /* 0x350 */ u8 unk_0x350[0x3B4 - 0x350];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection; // 0 +x, 1 -x, 2 +y, 3 -y
    /* 0x3E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x3E8 */ s32 unk_0x3E8; // direction
    /* 0x3EC */ u8 unk_0x3EC[0x441 - 0x3EC];
    /* 0x441 */ u8 unk_0x441;
    /* 0x442 */ u8 unk_0x442[0xD68 - 0x442];
    /* 0xD68 */ s32 unk_0xD68; // actor id, -1 = none
    /* 0xD6C */ u32 unk_0xD6C; // four-character code, 'NULL' = none

    // Drops straight down to the target's y
    void fallToTarget();
};

extern "C" {
extern const f32 lbl_80540150; // 0.0f
extern const f32 lbl_80540154; // 16.0f
extern const f32 lbl_80540180; // 2.0f

void* fn_801F856C(void); // actor manager
UnkActor* fn_801F666C(void* manager, s32 id);
u16 fn_802265FC(const Vec2f* pos, s32 layer);
void fn_8028414C(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
void fn_80263078(UnkPlayer* player);
}

inline void UnkPlayer::fallToTarget() {
    mVelocity.z = lbl_80540180;
    mPos.z = unk_0x324.y - mPos.y;
    mPos.y = unk_0x324.y;
}

void fn_80263078(UnkPlayer* player) {
    fn_8028414C(player);

    if (player->unk_0xD6C == 'NIWA' && player->unk_0x441 == 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), player->unk_0xD68);

        if (actor != NULL && actor->getUnk2A1() == 1) {
            // Look for a landing spot past two tiles of kind 0x10-0x17
            s32 count = 2;
            Vec2f pos;

            pos.x = player->mPos.x;
            pos.y = player->mPos.y;
            do {
                pos.x = player->mVelocity.x > lbl_80540150 ? pos.x + lbl_80540154 : pos.x - lbl_80540154;
                if (!fn_802D6A9C()->getLayerBox(player->mLayer).isInside(pos)) {
                    break;
                }
                u16 tile = fn_802265FC(&pos, player->mLayer);
                if (tile >= 0x10 && tile <= 0x17) {
                    count--;
                }
            } while (count > 0);

            if (count == 0) {
                pos.x = player->mVelocity.x > lbl_80540150 ? pos.x + lbl_80540154 : pos.x - lbl_80540154;
                player->unk_0x324.x = pos.x;
                player->unk_0x324.y = pos.y;
                player->mVelocity.z = lbl_80540180;
            } else {
                player->fallToTarget();
            }
        } else {
            player->fallToTarget();
        }

        if (player->mVelocity.x > lbl_80540150) {
            player->mDirection = 0;
            player->unk_0x3E8 = 0;
        } else if (player->mVelocity.x < lbl_80540150) {
            player->mDirection = 1;
            player->unk_0x3E8 = 1;
        }
    }
}
