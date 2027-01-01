// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

struct Vec3f {
    Vec3f(f32 _x, f32 _y, f32 _z) {
        x = _x;
        y = _y;
        z = _z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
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

// One entry of an enemy map, not aligned. A type of four spaces ends the list.
struct EnemyMapEntry {
    /* 0x0 */ u8 mType[4];
    /* 0x4 */ u8 mLayer;  // 0: layer 0, else layer 8 and up
    /* 0x5 */ u8 mColumn; // in tiles of 8
    /* 0x6 */ u8 mRow;
    /* 0x7 */ u8 mParams[4];
}; // size 0xB

// Actor that creates the enemies of the current map cell, set up by fn_802E2548.
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x90 - 0x8];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState; // 0: waiting for the enemies to be gone, 1: creating enemies, 2: start
    /* 0x234 */ s32 mMapX;
    /* 0x238 */ s32 mMapY;
    /* 0x23C */ s32 mDirection; // the side the enemies come from
    /* 0x240 */ s32 mLine;
    /* 0x244 */ u8* mEnemyMap;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u16 mPosition;
    /* 0x24E */ u16 mEndPosition;
};

extern "C" {
extern const u16 lbl_8046E9D8[4][4]; // tile of each line, by direction
extern s32 lbl_804D4768[80];         // ids of the created enemies, -1: none
extern s32 lbl_8053ACB0;             // number of created enemies
extern const f32 lbl_805411B8;       // 0.0f
extern const f32 lbl_805411BC;       // 8.0f

void fn_801F3668(UnkActor* self);
UnkActor* fn_801F666C(void* manager, s32 id);
s32 fn_801F7818(void* manager, u32 type, s32 layer, UnkActor** actors, s32 excludeId);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, u32 type, s32 layer, const Vec3f* pos, u32 params, s32 arg5, s32 arg6);
UnkScene* fn_802D6A9C(void);
void fn_802E20D8(UnkActor* self);
}

static inline u32 readU32(const u8* src) {
    return (src[0] << 24) | (src[1] << 16) | (src[2] << 8) | src[3];
}

static inline f32 tileToPos(u32 tile, f32 origin) {
    return lbl_805411BC * tile + origin;
}

static inline void UnkActor_start(UnkActor* self) {
    if (self != NULL) {
        self->mState = 1;
    }
}

void fn_802E20D8(UnkActor* self) {
    s32 offset;
    u8 isDone;
    u8 isFound;
    s32 layer;
    u32 type;
    u32 params;
    TBox2 box = fn_802D6A9C()->getLayerBox(self->mLayer);

    offset = 0;
    isDone = FALSE;
    switch (self->mState) {
        case 0:
            if (lbl_8053ACB0 != 0) {
                s32 id;
                s32 i;

                for (i = 0; i < 80; i++) {
                    id = lbl_804D4768[i];
                    if (id >= 0 && fn_801F666C(fn_801F856C(), id) == NULL) {
                        lbl_804D4768[i] = -1;
                        if (--lbl_8053ACB0 == 0) {
                            UnkActor* actors[1024];
                            s32 count = fn_801F7818(fn_801F856C(), 'GEN2', self->mLayer, actors, -1);

                            for (s32 j = 0; j < count; j++) {
                                if (actors[j] != NULL) {
                                    UnkActor_start(actors[j]);
                                }
                            }
                            self->mState = 1;
                            return;
                        }
                    }
                }
                break;
            }
            self->mState = 1;
            // fallthrough
        case 1:
            self->mLine = 0;
            do {
                while (TRUE) {
                    const EnemyMapEntry* entry = (const EnemyMapEntry*)(self->mEnemyMap + offset);

                    isFound = TRUE;
                    type = (entry->mType[0] << 24) | (entry->mType[1] << 16) | (entry->mType[2] << 8) | entry->mType[3];
                    if (type == '    ') {
                        offset = 0;
                        isFound = FALSE;
                        self->mPosition += 2;
                        self->mLine++;
                        if (self->mPosition == self->mEndPosition) {
                            isDone = TRUE;
                            if (self->mPosition == 64) {
                                fn_801F3668(self);
                            } else {
                                self->mEndPosition += 8;
                            }
                            break;
                        }
                    } else {
                        if (self->mDirection < 2) {
                            if (self->mPosition == entry->mRow) {
                                break;
                            }
                        } else {
                            if (self->mPosition == entry->mColumn) {
                                break;
                            }
                        }
                        offset += sizeof(EnemyMapEntry);
                    }
                }

                if (isFound == TRUE) {
                    const EnemyMapEntry* entry = (const EnemyMapEntry*)(self->mEnemyMap + offset);
                    u8 entryLayer = entry->mLayer;
                    u16 column = entry->mColumn;
                    u16 row = entry->mRow;
                    f32 x;
                    f32 y;

                    params = (entry->mParams[0] << 24) | (entry->mParams[1] << 16) | (entry->mParams[2] << 8) |
                             entry->mParams[3];
                    offset += sizeof(EnemyMapEntry);
                    if (entryLayer == 0) {
                        y = box.y0;
                        x = box.x0;
                        layer = 0;
                    } else {
                        x = y = lbl_805411B8;
                        layer = entryLayer + 7;
                    }

                    if (self->mDirection < 2) {
                        Vec3f pos(lbl_805411BC * (u32)column + x,
                                  lbl_805411BC * lbl_8046E9D8[self->mDirection][self->mLine] + y, lbl_805411B8);

                        lbl_804D4768[lbl_8053ACB0] = fn_801F9484(fn_801F856C(), type, layer, &pos, params, 0, -1);
                    } else {
                        Vec3f pos(lbl_805411BC * lbl_8046E9D8[self->mDirection][self->mLine] + x,
                                  lbl_805411BC * (u32)row + y, lbl_805411B8);

                        lbl_804D4768[lbl_8053ACB0] = fn_801F9484(fn_801F856C(), type, layer, &pos, params, 0, -1);
                    }

                    if (lbl_804D4768[lbl_8053ACB0] >= 0) {
                        lbl_8053ACB0++;
                        if (lbl_8053ACB0 >= 80) {
                            fn_801F3668(self);
                            break;
                        }
                    }
                } else {
                    break;
                }
            } while (isDone != TRUE);
            self->mState = 0;
            break;
        case 2:
            if ((self->mParams >> 27) == 0 || self->unkVirtual_0x34() == TRUE) {
                self->mState = 1;
            }
            break;
    }
}
