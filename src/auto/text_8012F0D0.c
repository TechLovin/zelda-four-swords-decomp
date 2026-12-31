// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0;

typedef struct UnkList_8012F0D0 {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ s32 mEntries[64];
} UnkList_8012F0D0; /* size = 0x104 */

typedef struct UnkActor_8012F0D0 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ UnkVec2_80226AE0 mPos;
    /* 0x014 */ u8 pad_0x14[0x234 - 0x14];
    /* 0x234 */ u16 mTile;
} UnkActor_8012F0D0;

void fn_801F5938(void);
s32 fn_80226850(UnkVec2_80226AE0* pos, s32 layer);                      /* the tile at a position */
UnkList_8012F0D0* fn_8012F554(void);                                    /* the list's singleton getter */
void fn_8012F530(UnkList_8012F0D0* self, UnkActor_8012F0D0* actor);     /* adds the actor's 0x198 */
#pragma exceptions on

void fn_8012F0D0(UnkActor_8012F0D0* self) {
    fn_801F5938();
    self->mTile = fn_80226850(&self->mPos, self->mLayer);
    fn_8012F530(fn_8012F554(), self);
}
