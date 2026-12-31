// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj;

typedef struct GXTlutObj {
    u32 dummy[3];
} GXTlutObj;

typedef struct UnkStruct_801EA304 {
    u8 unk_0x0[0x114];
    GXTexObj mTexObj; // 0x114
    u8 unk_0x134[0x2C];
    GXTlutObj mTlutObj; // 0x160
} UnkStruct_801EA304;

extern void fn_8005DC74(GXTexObj* obj, s32 id);     // GXLoadTexObj
extern void fn_8005DD00(GXTlutObj* obj, u32 index); // GXLoadTlut

void fn_801EA304(UnkStruct_801EA304* self) {
    fn_8005DD00(&self->mTlutObj, 0);
    fn_8005DC74(&self->mTexObj, 0);
}
