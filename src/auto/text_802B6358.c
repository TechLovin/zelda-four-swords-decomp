// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
typedef struct UnkActor_802B6358 UnkActor_802B6358;
extern const char lbl_8046CAB8[];
extern const f32 lbl_80540A3C;
void fn_801F06F0(UnkActor_802B6358* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
void fn_802B6358(UnkActor_802B6358* self) {
    fn_801F06F0(self, lbl_8046CAB8, 0x29, lbl_80540A3C, lbl_80540A3C, NULL, 0);
}
