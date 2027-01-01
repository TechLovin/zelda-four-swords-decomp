// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) { copy(this, &other); }

    static inline void copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
        f32 z = src->z;

        dst->z = z;
        *(__vec2x32float__*)&dst->x = xy;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

/* same actor as in text_802BAB80.c and text_802BAE78.c */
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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54(Vec3f pos, s32 arg1);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x98 - 0x8];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x198 - 0x9C];
    /* 0x198 */ s32 unk_0x198; // actor id
    /* 0x19C */ u8 unk_0x19C[0x254 - 0x19C];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x264 - 0x258];
    /* 0x264 */ s32 unk_0x264; // kind
    /* 0x268 */ u8 unk_0x268[0x27C - 0x268];
    /* 0x27C */ s32 mTileAttribute;
    /* 0x280 */ u8 unk_0x280[0x288 - 0x280];
    /* 0x288 */ u16 mTile;
    /* 0x28A */ u8 unk_0x28A[0x290 - 0x28A];
    /* 0x290 */ u8 unk_0x290;
    /* 0x291 */ u8 unk_0x291;
};

struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
};

struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
}; // size 0x784

struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; // index of the current list
    /* 0x001 */ u8 unk_0x1; // index of the other list
    /* 0x004 */ UnkList_8020D60C mLists[2];
}; // size 0xF0C

struct UnkScene {
    /* 0x000 */ u8 unk_0x000[0x170];
    /* 0x170 */ u8 unk_0x170;
    /* 0x171 */ u8 unk_0x171;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20; // tile layers
};

struct UnkTypeList {
    /* 0x0 */ u32 mTypes[5];
}; // size 0x14

extern "C" {
extern const u16 lbl_8046CB88[0x400];    // tile attributes
extern const UnkTypeList lbl_8046D398;   // { 'TOMI', 'IPOT', 'WDRY', 'ICEB', 'NULL' }
extern const f32 lbl_80540B50;           // 8.0f
extern UnkStruct_8053AB10* lbl_8053AB10;

BOOL fn_801EE3C0(u16 tile);
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, const Vec3f* pos, s32 id, const u32* ignoredTypes);
u16 fn_8022461C(const Vec3f& pos, s32 layer); // the tile attribute at a position
s32 fn_80226AE0(const Vec3f* pos, s32 layer); // the tile index at a position
void fn_80226CA8(s32 tileIndex, s32 layer, Vec3f* pos);
UnkScene* fn_802D6A9C(void);
s32 fn_802F9908(void* self, s32 layer, s32 index);
}

static inline u8 checkList(int layer, const Vec3f* pos, s32 id, const u32* ignoredTypes) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, ignoredTypes);
}

extern "C" u8 fn_802BA558(UnkActor* self, int layer, const Vec3f* pos) {
    u32 ignoredTypes[5] = { 'TOMI', 'IPOT', 'WDRY', 'ICEB', 'NULL' };
    Vec3f tilePos;

    if (self->unk_0x264 != 1) {
        ignoredTypes[3] = 'NULL';
    }
    if (checkList(layer, pos, self->unk_0x198, ignoredTypes) == TRUE) {
        return TRUE;
    }

    if (self->unk_0x264 != 3 && self->unk_0x264 != 4) {
        if (self->unk_0x254 == 0) {
            s32 index = fn_80226AE0(pos, self->mLayer);
            u32 tileIndex = index;

            self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, index);
            if ((u8)fn_801EE3C0(self->mTile) == TRUE) {
                fn_80226CA8(index, self->mLayer, &tilePos);
                tilePos.x += lbl_80540B50;
                tilePos.y += lbl_80540B50;
                self->unkVirtual_0x54(tilePos, 0);
                self->unk_0x254 = 5;
                self->unk_0x291 = 1;
                return TRUE;
            }
            self->unk_0x291 = 0;

            if (self->mTile >= 0x140 && self->mTile <= 0x15F) {
                self->unk_0x254 = 0x10;
                if (self->unk_0x290 == 0) {
                    self->unk_0x290 = 1;
                } else {
                    self->unk_0x290 = 0;
                }
                return FALSE;
            }
            if (self->mTile == 0x3EB || self->mTile == 0x34 || self->mTile == 0x33) {
                fn_80226CA8(tileIndex, self->mLayer, &tilePos);
                tilePos.x += lbl_80540B50;
                tilePos.y += lbl_80540B50;
                self->unkVirtual_0x54(tilePos, 1);
                return FALSE;
            }

            self->mTileAttribute = lbl_8046CB88[self->mTile];
            if (!(self->mTileAttribute == 0 || self->mTileAttribute == 0x61 || self->mTileAttribute == 2 ||
                  self->mTileAttribute == 3 || self->mTileAttribute == 4 || self->mTileAttribute == 5 ||
                  self->mTileAttribute == 6 || self->mTileAttribute == 7 || self->mTileAttribute == 0x50 ||
                  self->mTileAttribute == 0x27 || self->mTileAttribute == 0x28 || self->mTileAttribute == 0x29 ||
                  self->mTileAttribute == 0x2A || self->mTileAttribute == 0x2B || self->mTileAttribute == 0x2C ||
                  self->mTileAttribute == 0x2D || self->mTileAttribute == 0x2E || self->mTileAttribute == 0x2F ||
                  self->mTileAttribute == 0x20 || self->mTileAttribute == 0xC || self->mTileAttribute == 0xD ||
                  self->mTileAttribute == 0xE || self->mTileAttribute == 0x39 || self->mTileAttribute == 0x3A ||
                  self->mTileAttribute == 0x3B || self->mTileAttribute == 0x23 || self->mTileAttribute == 0x24 ||
                  (self->mTileAttribute >= 4 && self->mTileAttribute <= 7) ||
                  (self->mTileAttribute >= 0x18 && self->mTileAttribute <= 0x1F))) {
                if (self->mTileAttribute == 0x10 || self->mTileAttribute == 0x11 || self->mTileAttribute == 0x12 ||
                    self->mTileAttribute == 0x13 || self->mTileAttribute == 0x14 || self->mTileAttribute == 0x15 ||
                    self->mTileAttribute == 0x16 || self->mTileAttribute == 0x17) {
                    self->unk_0x254 = 0x10;
                    if (self->unk_0x290 == 0) {
                        self->unk_0x290 = 1;
                    } else {
                        self->unk_0x290 = 0;
                    }
                    return FALSE;
                }
                if (self->mTile == 0x3A || self->mTile == 0x8B || self->mTile == 0x8C || self->mTile == 0x8D ||
                    self->mTile == 0x8E || self->mTile == 0x3D) {
                    return FALSE;
                }
                if (self->mTileAttribute == 0x25) {
                    return fn_802D6A9C()->unk_0x171 == 0;
                }
                if (self->mTileAttribute == 0x26) {
                    return fn_802D6A9C()->unk_0x171 == 1;
                }
                if (self->mTileAttribute != 0x22 || fn_802D6A9C()->unk_0x170 == 1) {
                    if (self->unk_0x290 == 0) {
                        return TRUE;
                    }
                    return FALSE;
                }
            }
        }
        return FALSE;
    }

    if (self->unk_0x254 > 0) {
        return FALSE;
    }

    Vec3f checkPos(*pos);
    s32 attribute = fn_8022461C(checkPos, layer);
    if (attribute != 0 && !(attribute >= 0x28 && attribute <= 0x2B)) {
        switch (self->mDirection) {
            case 2:
                if (attribute != 0x40) {
                    return TRUE;
                }
                break;
            case 3:
                if (attribute != 0x41) {
                    return TRUE;
                }
                break;
            case 0:
                if (attribute != 0x42) {
                    return TRUE;
                }
                break;
            case 1:
                if (attribute != 0x43) {
                    return TRUE;
                }
                break;
        }
    }
    return FALSE;
}
