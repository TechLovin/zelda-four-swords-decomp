// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkVec3_802E4C74 {
    f32 x;
    f32 y;
    f32 z;
} UnkVec3_802E4C74;

typedef struct UnkActor_802E4C74 {
    u8 unk_0x0[0x4];
    s32 mLayer;
} UnkActor_802E4C74;

extern const f32 lbl_8046F148[]; /* x offsets */
extern const f32 lbl_8046F188[]; /* y offsets */

s32 fn_80226850(UnkVec3_802E4C74* pos, s32 layer); /* the tile at a position */
BOOL fn_801EE3C0(u16 id);

BOOL fn_802E4C74(UnkActor_802E4C74* self, const UnkVec3_802E4C74* pos) {
    BOOL result = FALSE;
    s32 i;

    for (i = 0; i < 4; i++) {
        UnkVec3_802E4C74 tilePos;

        tilePos.x = pos->x + lbl_8046F148[i];
        tilePos.y = pos->y + lbl_8046F188[i];
        tilePos.z = pos->z;
        if ((u8)fn_801EE3C0(fn_80226850(&tilePos, self->mLayer)) == TRUE) {
            result = TRUE;
            break;
        }
    }
    return result;
}
