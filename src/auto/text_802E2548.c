// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Actor that loads the enemy map of the current map cell.
typedef struct UnkActor_802E2548 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 mMapX;
    /* 0x238 */ s32 mMapY;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ void* mEnemyMap;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s16 unk_0x24C;
    /* 0x24E */ s16 unk_0x24E;
} UnkActor_802E2548;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x60 - 0xC];
    /* 0x60 */ u8 mMapNumbers[100]; // 10 per row, 0xFF: none
} UnkScene;

extern s32 lbl_804D4768[2][40];
extern s32 lbl_8053ACB0;
extern const char lbl_8046E9F8[]; // "d_enemy_map%s_%d%d.bin"

int fn_8006B334(char* str, const char* format, ...); /* sprintf */
UnkScene* fn_802D6A9C(void);
const char* fn_802D9C7C(UnkScene* self, s32 arg1, s32 arg2);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */

static inline s32 UnkScene_getMapNumber(UnkScene* self, s32 x, s32 y) {
    s32 number = self->mMapNumbers[x + y * 10];

    return number == 0xFF ? 0 : number;
}
