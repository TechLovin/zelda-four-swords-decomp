// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8029BD84 UnkActor_8029BD84;

extern const char lbl_8046C3E8[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_80540710;    /* 1.0f */

void fn_801F06F0(UnkActor_8029BD84* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_8029BD84(UnkActor_8029BD84* self) {
    fn_801F06F0(self, lbl_8046C3E8, 0x17E, lbl_80540710, lbl_80540710, NULL, 0);
}
