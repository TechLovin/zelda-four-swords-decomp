// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

class UnkActor {
public:
    /* vtable pointer at 0x000 */
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 unk_vt34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x11C - 0x8];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x230 - 0x170];
    /* 0x230 */ s32 mOldTile;
    /* 0x234 */ s32 mNewTile;
    /* 0x238 */ s32 mPlaySound;
    /* 0x23C */ s32 mSpawnEffect;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20; /* tile layers */
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80541258; /* 1.0f */

s32 fn_802F9908(void* self, s32 layer, s32 index);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);
void fn_80226CA8(s32 tile, s32 layer, Vec3f* pos);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_802D6A9C(void);
void fn_802D7584(void* self, s32 index, u8 value);
}

static inline u16 getTile(s32 layer, s32 index) {
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer, index);
}

static inline void spawnEffect(s32 layer, const Vec3f* pos) {
    if (layer >= 8) {
        fn_801F9484(fn_801F856C(), 'KMRI', layer, pos, 0, -1, -1);
    } else {
        fn_8013CC50(layer, pos, 0x35C, 1, 0, 0, 0, 1, lbl_80541258);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802E79B0(UnkActor* self) {
    if (self->unk_vt34() == 1) {
        for (s32 i = 0; i < 0x400; i++) {
            u16 tile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, i);
            if (self->mOldTile == tile) {
                fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer, i, self->mNewTile);
                if (self->mSpawnEffect != 0) {
                    Vec3f pos;
                    fn_80226CA8(i, self->mLayer, &pos);
                    if (self->mLayer >= 8) {
                        fn_801F9484(fn_801F856C(), 'KMRI', self->mLayer, &pos, 0, -1, -1);
                    } else {
                        fn_8013CC50(self->mLayer, &pos, 0x35C, 1, 0, 0, 0, 1, lbl_80541258);
                    }
                }
                if (self->mPlaySound != 0) {
                    fn_801F0E34(self, 0x30003, 0);
                }
            }
        }
        fn_802D7584(fn_802D6A9C(), self->unk_0x16C, 1);
        self->unk_0x11C = 0;
    }
}
#pragma cplusplus reset
