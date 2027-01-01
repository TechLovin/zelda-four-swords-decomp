// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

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

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; // row of the offset tables
    /* 0x238 */ u8 unk_0x238[0x250 - 0x238];
    /* 0x250 */ s32 unk_0x250; // animation frame
    /* 0x254 */ s32 unk_0x254[4]; // negative: not drawn
    /* 0x264 */ Vec3f unk_0x264[4];
};

union UnkColor {
    struct {
        u8 r, g, b, a;
    } rgba;
    s32 value;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ s32 unk_0x14;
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
/*
 * Constants of the actor's file (.rodata 0x8046C658-0x8046C828), also used by text_802A4654.c.
 * Only the offsets and the file name are used here; the borders between the others are guesses.
 */
extern const s32 lbl_8046C658[7][4] = {
    /* x offsets */
    { -24, 40, -24, 40 }, { 0, 64, 0, 64 },    { 0, -48, 48, 0 },    { 0, 32, 64, 96 },
    { 0, 0, 0, 0 },       { 0, 48, 112, 160 }, { 80, -80, 80, -80 },
};
extern const s32 lbl_8046C6C8[7][4] = {
    /* y offsets */
    { -24, -24, 40, 40 }, { 0, 0, 64, 64 }, { 0, 48, 48, 96 },     { 0, 0, 0, 0 },
    { 0, 32, 64, 96 },    { 0, 48, 48, 0 }, { -32, -32, 80, -80 },
};
extern const s32 lbl_8046C738[7] = { 8, 0, 32, 32, 0, 48, 48 };
extern const s32 lbl_8046C754[7] = { 0, 0, 48, 72, 0, 0, 0 };
extern const f32 lbl_8046C770[6][2] = {
    { 0.0f, 32.0f }, { 0.0f, 48.0f }, { 0.0f, 72.0f }, { 0.0f, 32.0f }, { 48.0f, 0.0f }, { 48.0f, 8.0f },
};
extern const s32 lbl_8046C7A0[15] = { 30, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 8, 1, 1 };
extern const u16 lbl_8046C7DC[7][4] = {
    { 0x209, 0x20A, 0x20B, 0x20F }, { 0x210, 0x211, 0x206, 0x207 }, { 0x208, 0x20C, 0x20D, 0x20E },
    { 0x216, 0x217, 0x218, 0x219 }, { 0x21E, 0x21F, 0x220, 0x221 }, { 0x212, 0x213, 0x214, 0x215 },
    { 0x21A, 0x21B, 0x21C, 0x21D },
};
extern const char lbl_8046C814[] = "enemy_gc_sob.bin";

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_802F86CC(void* arg0, const Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
    self->mPaletteMap.unk_0x14 = 0;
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

static inline void drawSob(s32 layer, const Vec3f& pos, s32 index, UnkDrawParams* params) {
    if (layer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_8046C814);
        fn_802F86CC(lbl_8053AB10->unk_0x20, &pos, sob, index, 1.0f, 1.0f, params);
    }
}

static inline void drawSob(s32 layer, Vec3f* pos, s32 index, UnkDrawParams* params) {
    if (layer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_8046C814);
        fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, 1.0f, 1.0f, params);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802A4780(UnkActor* self) {
    s32 index;

    if (self->mState >= 2 && self->mState < 9) {
        UnkDrawParams params;

        UnkDrawParams_init(&params);
        for (s32 i = 0; i < 4; i++) {
            Vec3f pos;

            params.unk_0x1D = -1;
            index = self->unk_0x250 + 0x10D;
            pos.set(self->mPos.x + lbl_8046C658[self->unk_0x234][i], self->mPos.y + lbl_8046C6C8[self->unk_0x234][i],
                    self->mPos.z);
            drawSob(self->mLayer, &pos, index, &params);
        }
        for (s32 i = 0; i < 4; i++) {
            if (self->unk_0x254[i] >= 0) {
                Vec3f pos;

                params.unk_0x1D = -1;
                pos.set(self->unk_0x264[i].x, self->unk_0x264[i].y, self->unk_0x264[i].z);
                drawSob(self->mLayer, &pos, self->unk_0x250 + 0x10A, &params);
            }
        }
    }
}
#pragma cplusplus reset
