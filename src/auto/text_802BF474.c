// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

#pragma cplusplus on
/* same actor as in text_802BF7CC.c */
class UnkActor_802BF7CC {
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
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x88];
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x117];
    /* 0x234 */ s32 unk_0x234; /* what the actor does */
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mTimer;
    /* 0x24C */ s32 mTileIndex;
    /* 0x250 */ u64 unk_0x250; /* the low word is the tile's attribute slot */
    /* 0x258 */ u64 unk_0x258;
    /* 0x260 */ u8 unk_0x260;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540C30;
extern const f32 lbl_80540C34;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0D20(UnkActor_802BF7CC* actor, u32 soundId);
void fn_801F0E34(UnkActor_802BF7CC* actor, u32 soundId, s32 arg2);
void fn_801F3668(UnkActor_802BF7CC* actor);
void* fn_802D6A9C(void);
u16 fn_802D7B34(void* self, s32 layer, s32 slot);
void fn_802D7BE8(void* self, s32 layer, s32 slot, u32 value);
void fn_802F9974(void* self, s32 layer, s32 index, s32 tile);
}

const u16 lbl_8046D470[5] = { 0x20, 0x360, 0x370, 0x361, 0x371 };

/* upper tiles */
const u16 lbl_8046D47C[13] = { 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0xA0, 0xA1, 0xA2, 0xA3, 0xFFF };

/* lower tiles */
const u16 lbl_8046D498[13] = { 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0xB0, 0xB1, 0xB2, 0xB3, 0x100F };

/* upper and lower tile by attribute */
const u16 lbl_8046D4B4[15][2] = {
    { 0, 0 },       { 0, 0 },       { 0x18, 0x28 }, { 0x19, 0x29 }, { 0x1A, 0x2A },
    { 0x1B, 0x2B }, { 0x1C, 0x2C }, { 0x1D, 0x2D }, { 0x1E, 0x2E }, { 0x1F, 0x2F },
    { 0xA0, 0xB0 }, { 0xA1, 0xB1 }, { 0xA2, 0xB2 }, { 0xA3, 0xB3 }, { 0xFFF, 0x100F },
};

// Distance to the layer that holds the raised part of a tile.
static inline u8 getLayerOffset(int layer) {
    u8 offset = 8;

    if (layer < 8) {
        offset = 1;
    }
    return offset;
}

static inline u16 getTileAttribute(s32 layer, UnkActor_802BF7CC* self) {
    return fn_802D7B34(fn_802D6A9C(), layer + 1, self->unk_0x250);
}

static inline u16 getUpperTileAttribute(UnkActor_802BF7CC* self) {
    s32 layer = self->mLayer;

    return getTileAttribute(layer, self);
}

static inline void updateTileAttribute(UnkActor_802BF7CC* self, u32 tile) {
    if (tile < 0xA0) {
        fn_802D7BE8(fn_802D6A9C(), self->mLayer, self->unk_0x250, tile - 0x26);
    } else {
        fn_802D7BE8(fn_802D6A9C(), self->mLayer, self->unk_0x250, tile - 0xA6);
    }
}

// Puts the two halves of a raised tile on the upper layer, or takes the tile of its attribute if it has one.
static inline void raiseTile(UnkActor_802BF7CC* self) {
    s32 layer = self->mLayer;
    u8 layerOffset = getLayerOffset(layer);
    u16 attribute = fn_802D7B34(fn_802D6A9C(), layer + 1, self->unk_0x250);
    int index = self->mTileIndex;

    if (attribute == 0) {
        updateTileAttribute(self, lbl_8046D498[self->unk_0x240]);
        fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + layerOffset, index, lbl_8046D498[self->unk_0x240]);
        if ((index & 0x100) != ((index - 0x10) & 0x100)) {
            index -= 0x110;
        } else {
            index -= 0x10;
        }
        fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + layerOffset, index, lbl_8046D47C[self->unk_0x240]);
    } else {
        fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + layerOffset, index, lbl_8046D4B4[attribute][1]);
        if ((index & 0x100) != ((index - 0x10) & 0x100)) {
            index -= 0x110;
        } else {
            index -= 0x10;
        }
        fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + layerOffset, index, lbl_8046D4B4[attribute][0]);
    }
    fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer, self->mTileIndex, 0x17);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802BF474(UnkActor_802BF7CC* self) {
    if ((self->unk_0x90 >> 27) == 0 || self->unkVirtual_0x34() == TRUE) {
        if (self->mTimer == 0) {
            switch (self->unk_0x234) {
                case 0:
                    fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer, self->mTileIndex, 0x30);
                    break;
                case 1:
                    fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer, self->mTileIndex, lbl_8046D470[self->unk_0x23C]);
                    break;
                case 2: {
                    s32 layer = self->mLayer;
                    u8 layerOffset = getLayerOffset(layer);
                    u16 attribute = getTileAttribute(layer, self);
                    int index = self->mTileIndex;

                    if (attribute == 0) {
                        updateTileAttribute(self, lbl_8046D498[self->unk_0x240]);
                        fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + layerOffset, index,
                                    lbl_8046D498[self->unk_0x240]);
                        if ((index & 0x100) != ((index - 0x10) & 0x100)) {
                            index -= 0x110;
                        } else {
                            index -= 0x10;
                        }
                        fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + layerOffset, index,
                                    lbl_8046D47C[self->unk_0x240]);
                    } else {
                        fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + layerOffset, index,
                                    lbl_8046D4B4[attribute][1]);
                        if ((index & 0x100) != ((index - 0x10) & 0x100)) {
                            index -= 0x110;
                        } else {
                            index -= 0x10;
                        }
                        fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + layerOffset, index,
                                    lbl_8046D4B4[attribute][0]);
                    }
                    fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer, self->mTileIndex, 0x17);
                    break;
                }
                case 3:
                    switch (self->unk_0x244) {
                        case 0:
                        case 3:
                            fn_801F0D20(self, 3);
                            break;
                        case 1:
                            fn_801F0D20(self, 0x42);
                            break;
                        case 2:
                            fn_801F0D20(self, 6);
                            break;
                        case 4:
                            fn_801F0D20(self, 0x61);
                            break;
                        case 5:
                            fn_801F0D20(self, 0x61);
                            fn_801F3668(self);
                            break;
                    }
                    break;
            }
            if (self->unk_0x260) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x564, 0, 0, NULL, NULL, 1, lbl_80540C30);
                fn_8013CC50(self->mLayer, &self->mPos, 0x503, 1, 0, NULL, NULL, 1, lbl_80540C34);
                fn_801F0E34(self, 0x30003, 0);
            }
            self->unk_0x11C = FALSE;
        } else {
            self->mTimer--;
        }
    }
}
#pragma cplusplus reset
