// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

#pragma cplusplus on

// Passed by value: the callee gets a pointer to the caller's copy.
class SoundID {
public:
    SoundID(u32 id) { mId = id; }
    SoundID(const SoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
};

class UnkSound {
public:
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ u32 unk_0x4;

    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14(SoundID soundID);
};

class UnkActor {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
};

struct UnkClass_8029E888 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkSound* mSound;
    /* 0x08 */ u8 unk_0x08[0x18];
    /* 0x20 */ s32 mTileIndex;
    /* 0x24 */ u16 mTile;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8029E888* lbl_8053AC98;
extern const f32 lbl_80540790; /* 1.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
s32 fn_802D4C10(void* self, s32 layer, u16 index);
void* fn_802D6A9C(void);
void fn_802D782C(void* self, u8 value);
void fn_802D7D00(void* self, s32 layer, s32 index, u8 value);
s32 fn_802F9908(void* self, s32 layer, s32 index);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);
}

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void writeTile(s32 layer, s32 index, s32 tile) {
    fn_802D782C(fn_802D6A9C(), 1);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
}

static inline void updateSlot(s32 layer, s32 slot) {
    if (slot != -1) {
        fn_802D7D00(fn_802D6A9C(), layer, slot, 1);
    }
}

static inline void updateSlotAt(s32 layer, s32 index) {
    updateSlot(layer, fn_802D4C10(fn_802D6A9C(), layer, index));
}

/* the same code as fn_802A3948 */
static inline void setTile(UnkClass_8029E888* self, const Vec3f* pos, s32 layer, s32 tile) {
    UnkVec2_80226AE0 tilePos;

    Vec2_set(&tilePos, pos->x, pos->y);
    self->mTileIndex = fn_80226BC4(&tilePos, layer & 0xFE);
    writeTile(layer, self->mTileIndex, tile);
    updateSlotAt(layer, self->mTileIndex);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802A1050(UnkClass_8029E888* self, const Vec3f* pos) {
    UnkVec2_80226AE0 tilePos;
    UnkActor* actor;
    s32 id;

    Vec2_set(&tilePos, pos->x, pos->y);
    self->mTileIndex = fn_80226BC4(&tilePos, 0);
    self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, 0, self->mTileIndex);
    if (self->mTile == 0x69 || self->mTile == 0x68 || self->mTile == 0x75 || self->mTile == 0x6A ||
        self->mTile == 0x6B || self->mTile == 0x82 || self->mTile == 0x5F || self->mTile == 0x70 ||
        self->mTile == 0x71 || self->mTile == 0x72 || self->mTile == 0x73 || self->mTile == 0x40 ||
        self->mTile == 0x41 || self->mTile == 0x42 || self->mTile == 0x43 || self->mTile == 0x44 ||
        self->mTile == 0xE5) {
        switch (self->mTile) {
            case 0x72:
            case 0x73:
            case 0x82:
                if (self->mTile == 0x72 || self->mTile == 0x73) {
                    setTile(lbl_8053AC98, pos, 0, 0x7C);
                } else {
                    setTile(lbl_8053AC98, pos, 0, 0x83);
                }
                id = fn_801F9484(fn_801F856C(), 'STON', 0, pos, 0, -1, -1);
                actor = fn_801F666C(fn_801F856C(), id);
                if (actor != NULL) {
                    actor->unk_vt24();
                }
                break;
            case 0x5F:
                setTile(lbl_8053AC98, pos, 0, 0x83);
                id = fn_801F9484(fn_801F856C(), 'YASI', 0, pos, 0, -1, -1);
                actor = fn_801F666C(fn_801F856C(), id);
                if (actor != NULL) {
                    actor->unk_vt24();
                }
                break;
            case 0xE5:
                setTile(lbl_8053AC98, pos, 0, 0x9D);
                fn_8013CC50(0, pos, 0xF9, 1, 0, NULL, NULL, 1, lbl_80540790);
                fn_8013CC50(0, pos, 0xFA, 1, 0, NULL, NULL, 1, lbl_80540790);
                self->mSound->unk_vt14(0x50045);
                break;
        }
    }
}
#pragma cplusplus reset
