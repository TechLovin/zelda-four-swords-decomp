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

typedef struct UnkStruct_801EA344 {
    u8 unk_0x0[0xF4];
    GXTexObj mTexObj; // 0xF4
    u8 unk_0x114[0x40];
    GXTlutObj mTlutObj; // 0x154
} UnkStruct_801EA344;

extern void fn_8005DC74(GXTexObj* obj, s32 id);     // GXLoadTexObj
extern void fn_8005DD00(GXTlutObj* obj, u32 index); // GXLoadTlut

void fn_801EA344(UnkStruct_801EA344* self) {
    fn_8005DD00(&self->mTlutObj, 0);
    fn_8005DC74(&self->mTexObj, 0);
}
