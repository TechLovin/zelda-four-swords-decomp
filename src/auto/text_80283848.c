// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x0344 */ Vec3f unk_0x344; // velocity
    /* 0x0350 */ u8 unk_0x350[0x3B4 - 0x350];
    /* 0x03B4 */ s32 unk_0x3B4; // layer
    /* 0x03B8 */ u8 unk_0x3B8[0x3FF - 0x3B8];
    /* 0x03FF */ u8 unk_0x3FF;
    /* 0x0400 */ u8 unk_0x400;
    /* 0x0401 */ u8 unk_0x401;
    /* 0x0402 */ u8 unk_0x402[0x410 - 0x402];
    /* 0x0410 */ f32 unk_0x410;
    /* 0x0414 */ Vec3f unk_0x414;
    /* 0x0420 */ u8 unk_0x420[0x42C - 0x420];
    /* 0x042C */ u8 unk_0x42C;
    /* 0x042D */ u8 unk_0x42D;
    /* 0x042E */ u8 unk_0x42E[0x430 - 0x42E];
    /* 0x0430 */ s32 unk_0x430;
    /* 0x0434 */ u8 unk_0x434[0x44C - 0x434];
    /* 0x044C */ s32 unk_0x44C;
    /* 0x0450 */ u8 unk_0x450[0x458 - 0x450];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xBE0 - 0x459];
    /* 0x0BE0 */ s32 unk_0xBE0;
    /* 0x0BE4 */ u8 unk_0xBE4[0x1248 - 0xBE4];
    /* 0x1248 */ s32 unk_0x1248;
} UnkPlayer;

extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_8054036C; /* 1.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);

void fn_80283848(UnkPlayer* player) {
    player->unk_0x458 = 0;
    player->unk_0x344.x = lbl_80540360;
    player->unk_0x344.y = lbl_80540360;
    player->unk_0x344.z = lbl_80540360;
    player->unk_0x414.x = lbl_80540360;
    player->unk_0x414.y = lbl_80540360;
    player->unk_0x414.z = lbl_80540360;
    player->unk_0x3FF = 0;
    player->unk_0x400 = 0;
    player->unk_0x401 = 0;
    player->unk_0x410 = lbl_80540360;
    player->unk_0x42C = 0;
    player->unk_0xBE0 = 0;
    player->unk_0x42D = 0;
    player->unk_0x430 = 0;
    if (player->unk_0x44C == 0 && player->unk_0x1248 != 0x1B && player->unk_0x1248 != 3 && player->unk_0x1248 != 0x1D) {
        fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x15B, 0, 1, NULL, NULL, 1, lbl_8054036C);
        fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x15C, -1, 0, NULL, NULL, 1, lbl_8054036C);
        fn_8024F0E8(player, 0x2003A);
        player->unk_0x44C = 5;
    }
}
