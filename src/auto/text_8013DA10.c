// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct UnkMtx {
    /* 0x00 */ Mtx m;
} UnkMtx;

typedef struct UnkMtxPair {
    /* 0x00 */ UnkMtx mViewMtx;
    /* 0x30 */ UnkMtx mProjMtx;
} UnkMtxPair;

typedef struct UnkCamera {
    /* 0x00 */ u8 unk_0x00[0xE4];
    /* 0xE4 */ UnkMtxPair unk_0xE4;
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkClass_800EBF88 UnkClass_800EBF88;
typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

typedef struct UnkStruct_8013DB2C {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ UnkClass_800EBF88* unk_0x0C;
} UnkStruct_8013DB2C;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;

u8 fn_80134CC8(UnkStruct_8053AAF8* self);
void fn_8013B438(UnkStruct_8053AB10* self);
void fn_8005F50C(u8 updateEnable); /* GXSetAlphaUpdate */
void fn_800EBF88(UnkClass_800EBF88* self, UnkMtxPair* mtx, u8 arg2);

void fn_8013DA10(UnkStruct_8013DB2C* self) {
    if (!fn_80134CC8(lbl_8053AAF8)) {
        UnkCamera* camera = lbl_8053AB10->unk_0x24;
        UnkMtxPair mtx;

        mtx.mViewMtx = camera->unk_0xE4.mViewMtx;
        mtx.mProjMtx = camera->unk_0xE4.mProjMtx;
        fn_8013B438(lbl_8053AB10);
        fn_8005F50C(0);
        fn_800EBF88(self->unk_0x0C, &mtx, 9);
    }
}
