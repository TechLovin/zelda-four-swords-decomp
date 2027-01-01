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
    /* 0x60 */ u8 mMapNumbers[10][10]; // [y][x], 0xFF: none
} UnkScene;

extern s32 lbl_804D4768[16][5];
extern s32 lbl_8053ACB0;
extern const char lbl_8046E9F8[]; // "d_enemy_map%s_%d%d.bin"

int fn_8006B334(char* str, const char* format, ...); /* sprintf */
UnkScene* fn_802D6A9C(void);
const char* fn_802D9C7C(UnkScene* self, s32 arg1, s32 arg2);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */

static inline s32 getValidMapNumber(s32 number) {
    if (number == 0xFF) {
        number = 0;
    }
    return number;
}

void fn_802E2548(UnkActor_802E2548* self) {
    char path[40];
    const char* name;
    s32 mapNumber;
    s32 number;
    u32 type;
    s32 area;
    s32 x;
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 5; j++) {
            lbl_804D4768[i][j] = -1;
        }
    }
    lbl_8053ACB0 = 0;
    self->mMapX = (self->mParams >> 23) & 0xF;
    self->mMapY = (self->mParams >> 19) & 0xF;
    area = fn_802D6A9C()->unk_0x04;
    name = fn_802D9C7C(fn_802D6A9C(), area, fn_802D6A9C()->unk_0x08);
    x = self->mMapX;
    mapNumber = fn_802D6A9C()->mMapNumbers[self->mMapY][x];
    number = mapNumber;
    if (mapNumber == 0xFF) {
        number = 0;
    }
    type = 'B   ';
    fn_8006B334(path, lbl_8046E9F8, name, number / 10, number % 10);
    type += ((name[0] - ' ') << 16) + ((name[1] - ' ') << 8) + (name[2] - ' ');
    self->mEnemyMap = fn_804032E8(type, path);
    self->unk_0x248 = 0;
    self->unk_0x23C = (self->mParams >> 16) & 7;
    self->unk_0x24C = 0;
    self->unk_0x24E = 8;
    self->unk_0x240 = 0;
    self->unk_0x230 = 2;
}
