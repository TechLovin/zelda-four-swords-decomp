// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ f32 mPosX;
    /* 0x000C */ f32 mPosY;
    /* 0x0010 */ u8 unk_0x0010[0x3DC - 0x10];
    /* 0x03DC */ s32 unk_0x3DC; // facing direction
    /* 0x03E0 */ u8 unk_0x3E0[0x3EC - 0x3E0];
    /* 0x03EC */ s32 mDirection; // direction of unk_0x5EC, -1: none
    /* 0x03F0 */ u8 unk_0x3F0[0x468 - 0x3F0];
    /* 0x0468 */ s32 unk_0x468;
    /* 0x046C */ u8 unk_0x46C[0x5EC - 0x46C];
    /* 0x05EC */ UnkBox unk_0x5EC;
    /* 0x05FC */ u8 unk_0x5FC[0xB98 - 0x5FC];
    /* 0x0B98 */ u8 unk_0xB98; // unk_0x5EC is set
    /* 0x0B99 */ u8 unk_0xB99[0x1240 - 0xB99];
    /* 0x1240 */ s32 unk_0x1240; // state
} UnkPlayer;

extern const f32 lbl_805402C4; /* 8.0f */
extern const f32 lbl_805402D8; /* 16.0f */
extern const f32 lbl_805402E0; /* 15.0f */

u8 fn_80241230(UnkPlayer* player);
u8 fn_80241284(UnkPlayer* player);
u8 fn_802412E0(UnkPlayer* player);
u8 fn_80241338(UnkPlayer* player);
u8 fn_802413F0(UnkPlayer* player);

static inline void UnkPlayer_setBoxAround(UnkPlayer* player) {
    f32 left = player->mPosX - lbl_805402E0;
    f32 top = player->mPosY - lbl_805402E0;
    f32 right = lbl_805402E0 + player->mPosX;
    f32 bottom = player->mPosY - lbl_805402E0;

    player->unk_0x5EC.left = left;
    player->unk_0x5EC.top = top;
    player->unk_0x5EC.right = right;
    player->unk_0x5EC.bottom = bottom;
    player->mDirection = -1;
    player->unk_0xB98 = 1;
}

static inline void UnkPlayer_setBox0(UnkPlayer* player) {
    f32 left = lbl_805402C4 + player->mPosX;
    f32 top = player->mPosY - lbl_805402C4;
    f32 right = lbl_805402D8 + player->mPosX;
    f32 bottom = lbl_805402C4 + player->mPosY;

    player->unk_0x5EC.left = left;
    player->unk_0x5EC.top = top;
    player->unk_0x5EC.right = right;
    player->unk_0x5EC.bottom = bottom;
    player->mDirection = 0;
    player->unk_0xB98 = 1;
}

static inline void UnkPlayer_setBox1(UnkPlayer* player) {
    f32 left = player->mPosX - lbl_805402D8;
    f32 top = player->mPosY - lbl_805402C4;
    f32 right = player->mPosX - lbl_805402C4;
    f32 bottom = lbl_805402C4 + player->mPosY;

    player->unk_0x5EC.left = left;
    player->unk_0x5EC.top = top;
    player->unk_0x5EC.right = right;
    player->unk_0x5EC.bottom = bottom;
    player->mDirection = 1;
    player->unk_0xB98 = 1;
}

static inline void UnkPlayer_setBox2(UnkPlayer* player) {
    f32 left = player->mPosX - lbl_805402C4;
    f32 top = lbl_805402C4 + player->mPosY;
    f32 right = lbl_805402C4 + player->mPosX;
    f32 bottom = lbl_805402D8 + player->mPosY;

    player->unk_0x5EC.left = left;
    player->unk_0x5EC.top = top;
    player->unk_0x5EC.right = right;
    player->unk_0x5EC.bottom = bottom;
    player->mDirection = 2;
    player->unk_0xB98 = 1;
}

static inline void UnkPlayer_setBox3(UnkPlayer* player) {
    f32 left = player->mPosX - lbl_805402C4;
    f32 top = player->mPosY - lbl_805402D8;
    f32 right = lbl_805402C4 + player->mPosX;
    f32 bottom = player->mPosY - lbl_805402C4;

    player->unk_0x5EC.left = left;
    player->unk_0x5EC.top = top;
    player->unk_0x5EC.right = right;
    player->unk_0x5EC.bottom = bottom;
    player->mDirection = 3;
    player->unk_0xB98 = 1;
}

void fn_80276078(UnkPlayer* player) {
    player->unk_0xB98 = 0;
    if (!fn_802413F0(player)) {
        return;
    }
    if (player->unk_0x468 > 0) {
        UnkPlayer_setBoxAround(player);
    } else if (player->unk_0x1240 == 0 || player->unk_0x1240 == 2 || player->unk_0x1240 == 3) {
        switch (player->unk_0x3DC) {
            case 0:
                UnkPlayer_setBox0(player);
                break;
            case 1:
                UnkPlayer_setBox1(player);
                break;
            case 2:
                UnkPlayer_setBox2(player);
                break;
            case 3:
                UnkPlayer_setBox3(player);
                break;
        }
    } else if (fn_80241284(player) || fn_80241230(player)) {
        UnkPlayer_setBoxAround(player);
    } else if (fn_80241338(player)) {
        switch (player->unk_0x3DC) {
            case 0:
                UnkPlayer_setBox3(player);
                break;
            case 1:
                UnkPlayer_setBox3(player);
                break;
            case 2:
                UnkPlayer_setBox1(player);
                break;
            case 3:
                UnkPlayer_setBox0(player);
                break;
        }
    } else if (fn_802412E0(player)) {
        switch (player->unk_0x3DC) {
            case 0:
                UnkPlayer_setBox1(player);
                break;
            case 1:
                UnkPlayer_setBox0(player);
                break;
            case 2:
                UnkPlayer_setBox3(player);
                break;
            case 3:
                UnkPlayer_setBox2(player);
                break;
        }
    }
}
