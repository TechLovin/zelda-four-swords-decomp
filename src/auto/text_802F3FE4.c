// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20; /* tile layers */
} UnkStruct_8053AB10;

typedef struct UnkActor_802F3FE4 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ s32 unk_0x090; /* spawn parameters: first flag index */
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mTileIndex;
} UnkActor_802F3FE4;

extern UnkStruct_8053AB10* lbl_8053AB10;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80226CA8(s32 tile, s32 layer, Vec3f* pos);
void* fn_802D6A9C(void);
u8 fn_802D76A8(void* scene, s32 index);
s32 fn_802F9908(void* arg0, s32 layer, s32 index);
void fn_802F9974(void* arg0, s32 layer, s32 index, s32 tile);

static inline u32 getTile(s32 layer, s32 index) {
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer, index) & 0x3FF;
}

static inline s32 UnkActor_802F3FE4_getParams(const UnkActor_802F3FE4* self) {
    return self->unk_0x090;
}

#pragma cplusplus on
extern "C" UnkStruct_8053AB10* lbl_8053AB10;
extern "C" void* fn_801F856C(void); /* actor manager */
extern "C" s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
extern "C" void fn_80226CA8(s32 tile, s32 layer, Vec3f* pos);
extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802D76A8(void* scene, s32 index);
extern "C" s32 fn_802F9908(void* arg0, s32 layer, s32 index);
extern "C" void fn_802F9974(void* arg0, s32 layer, s32 index, s32 tile);
extern "C" void fn_802F3FE4(UnkActor_802F3FE4* self) {
    Vec3f pos;
    s32 flag = self->unk_0x090;

    self->mTileIndex = 0;
    for (s32 y = 0; y < 32; y++) {
        for (s32 x = 0; x < 32; x++) {
            u32 tile = fn_802F9908(lbl_8053AB10->unk_0x20, 0, self->mTileIndex) & 0x3FF;

            if (tile == 0x41) {
                if (!fn_802D76A8(fn_802D6A9C(), flag)) {
                    fn_80226CA8(self->mTileIndex, 0, &pos);
                    fn_801F9484(fn_801F856C(), 'TBO2', 0, &pos, tile, flag, -1);
                } else {
                    fn_802F9974(lbl_8053AB10->unk_0x20, 0, self->mTileIndex, 0x12);
                }
                flag++;
            }
            self->mTileIndex++;
        }
    }

    for (s32 i = 0; i < 7; i++) {
        s32 layer = i + 8;

        self->mTileIndex = 0;
        for (s32 y = 0; y < 32; y++) {
            for (s32 x = 0; x < 32; x++) {
                u32 tile = fn_802F9908(lbl_8053AB10->unk_0x20, layer, self->mTileIndex) & 0x3FF;

                if (tile == 0x41) {
                    if (!fn_802D76A8(fn_802D6A9C(), flag)) {
                        fn_80226CA8(self->mTileIndex, layer, &pos);
                        fn_801F9484(fn_801F856C(), 'TBO2', layer, &pos, tile, flag, -1);
                    } else {
                        fn_802F9974(lbl_8053AB10->unk_0x20, layer, self->mTileIndex, 0x12);
                    }
                    flag++;
                }
                self->mTileIndex++;
            }
        }
    }
}
