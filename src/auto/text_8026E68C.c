// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec2f {
    void set(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct UnkBox {
    bool contains(const Vec2f& pos) const {
        return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1;
    }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkScene {
    const UnkBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
};

struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mPlayerId;
    /* 0x008 */ u8 unk_0x8[0x324 - 0x8];
    /* 0x324 */ Vec2f unk_0x324;
    /* 0x32C */ u8 unk_0x32C[0x3B4 - 0x32C];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x441 - 0x3B8];
    /* 0x441 */ u8 unk_0x441;
    /* 0x442 */ u8 unk_0x442[0xD64 - 0x442];
    /* 0xD64 */ u8 unk_0xD64;
};

/* same object as in text_8026F710.c */
struct UnkPlayerState {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* mPlayer;
    /* 0x08 */ Vec2f mPos;
    /* 0x10 */ u8 unk_0x10[0x1C - 0x10];
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20[0x38 - 0x20];
    /* 0x38 */ u8 unk_0x38[8];
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const Vec2f lbl_8046B9C8[]; /* step of 8 units for each type, from 0x10 on */

UnkScene* fn_802D6A9C(void);
u16 fn_802265FC(const Vec2f* pos, s32 layer);
u16 fn_80226998(Vec2f* pos, s32 layer);
void fn_802381B8(s32 player);
u8 fn_80240670(UnkPlayer* player); /* player can't act */
u8 fn_80240F28(UnkPlayer* player);
u8 fn_80241230(UnkPlayer* player);
s32 fn_802415CC(UnkPlayer* player);
u8 fn_8024F5E4(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8026EB1C(UnkPlayerState* self, u16 type);
}

static inline const UnkBox& getLayerBox(s32 layer) {
    return fn_802D6A9C()->getLayerBox(layer);
}

/* same as fn_8026E5F8 */
static inline bool requestMove(UnkPlayer* player, const Vec2f& pos) {
    if (player->unk_0xD64 == 0) {
        if (fn_80251AEC(player, 0x38)) {
            player->unk_0x324.x = pos.x;
            player->unk_0x324.y = pos.y;
            return true;
        }
    } else {
        if (fn_80251AEC(player, 0x13)) {
            player->unk_0x324.x = pos.x;
            player->unk_0x324.y = pos.y;
            return true;
        }
    }
    return false;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8026E68C(UnkPlayerState* self, u16 type) {
    fn_802381B8(self->mPlayer->mPlayerId);
    if (fn_80241230(self->mPlayer)) {
        self->unk_0x38[self->unk_0x1C] = 1;
        return;
    }
    if (fn_80240F28(self->mPlayer) && fn_802415CC(self->mPlayer) >= 2) {
        self->unk_0x38[self->unk_0x1C] = 1;
        return;
    }

    if (!fn_80240670(self->mPlayer) &&
        (fn_8026EB1C(self, type) || fn_8024F5E4(self->mPlayer) || fn_80240F28(self->mPlayer) ||
         (lbl_8053AAF8->unk_0x7F && lbl_80529DEC.unk_0x118 == 2 && lbl_80529DEC.unk_0x11C == 1))) {
        Vec2f pos;
        bool isFound;

        pos.x = self->mPos.x;
        pos.y = self->mPos.y;
        if (type == 0x12 || type == 0x13) {
            pos.y += 16.0f;
        }

        isFound = false;
        do {
            pos.x += lbl_8046B9C8[type - 0x10].x;
            pos.y += lbl_8046B9C8[type - 0x10].y;
            if (!getLayerBox(self->mPlayer->mLayer).contains(pos)) {
                break;
            }
            u16 tile = fn_802265FC(&pos, self->mPlayer->mLayer);
            if (tile == 0 || tile == 3 || tile == 0xD || tile == 0x39 || tile == 0x3A) {
                isFound = true;
            }
        } while (!isFound);

        if (!isFound) {
            if (type == 0x12 || type == 0x13) {
                pos.x = self->mPos.x;
                pos.y = self->mPos.y;
                do {
                    pos.x += lbl_8046B9C8[type - 0x10].x;
                    pos.y += lbl_8046B9C8[type - 0x10].y;
                    if (!getLayerBox(self->mPlayer->mLayer).contains(pos)) {
                        return;
                    }
                    u16 tile = fn_802265FC(&pos, self->mPlayer->mLayer);
                    if (tile == 0 || tile == 3 || tile == 0xD || tile == 0x39 || tile == 0x3A) {
                        isFound = true;
                    }
                } while (!isFound);
            } else {
                return;
            }
        }

        /* centre of the tile */
        pos.x = 8.0f + ((s32)pos.x & 0xFFFFFFF0);
        pos.y = 8.0f + ((s32)pos.y & 0xFFFFFFF0);
        if (fn_80226998(&pos, self->mPlayer->mLayer) == 0x17E) {
            pos.x += 8.0f;
        } else if (fn_80226998(&pos, self->mPlayer->mLayer) == 0x17F) {
            pos.x -= 8.0f;
        }

        if (requestMove(self->mPlayer, pos) && type == 0x11) {
            self->mPlayer->unk_0x441 = 1;
        }
    } else {
        self->unk_0x38[self->unk_0x1C] = 1;
    }
}
#pragma cplusplus reset
