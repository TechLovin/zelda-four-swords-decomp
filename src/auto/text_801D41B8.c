// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24C - 0x18];
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x560 - 0x250];
    /* 0x560 */ s32 unk_0x560; // palette, 4: default
    /* 0x564 */ u8 unk_0x564[0x56C - 0x564];
    /* 0x56C */ s32 unk_0x56C; // layer of unk_0x570
    /* 0x570 */ Vec3f unk_0x570;
};

union UnkColor {
    s32 value;
    GXColor color;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
};

// Optional draw parameters of fn_802F86CC.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s8 unk_0x1C;
    /* 0x1D */ s8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_80469488[]; /* "player_sob.bin" */
extern const s32 lbl_8053EE00;    /* 110, duration of the fade */

u8 fn_801CD2F8(s32 layer);
u16 fn_8022461C(Vec3f* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(Vec3f* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
void fn_801D41B8(UnkActor* self);
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14.value = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
    self->mPaletteMap.unk_0x14.value = 0;
    self->unk_0x18 = 0;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}

void fn_801D41B8(UnkActor* __restrict self) {
    Vec3f pos;
    s32 index;
    u8 alpha;
    u8 visible = FALSE;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (fn_801CD2F8(self->unk_0x56C)) {
        pos.x = self->mPos.x;
        pos.y = self->mPos.y;
        pos.z = self->mPos.z;
        index = 0x3E;
        alpha = 255.0f * self->mTimer * (1.0f / lbl_8053EE00);
    } else {
        pos.x = self->unk_0x570.x;
        pos.y = self->unk_0x570.y;
        pos.z = self->unk_0x570.z;
        index = 0x3F;
        alpha = 255.0f - 255.0f * self->mTimer * (1.0f / lbl_8053EE00);
    }
    if (fn_8022461C(&pos, 0) == 1) {
        switch (fn_80226850(&pos, 0)) {
            case 0x9B:
            case 0x9C:
                visible = TRUE;
                break;
        }
    }
    if (visible && alpha != 0) {
        UnkDrawParams params;

        UnkDrawParams_init(&params);
        params.unk_0x30 = 0xE;
        params.unk_0x2E = 0;
        params.mPaletteMap.unk_0x10.color.a = alpha;
        if (UnkScene_getUnk131DF(fn_802D6A9C(), self->mLayer)) {
            params.unk_0x1F = 0;
        }
        if (self->unk_0x560 != 4) {
            params.mPaletteMap.mEntries[7] = self->unk_0x560 + 0xC;
        }
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80469488);
        fn_802F86CC(lbl_8053AB10->unk_0x20, &pos, sob, index, 1.0f, 1.0f, &params);
    }
}
