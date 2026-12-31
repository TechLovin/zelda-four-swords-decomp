// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct UnkCamera {
    /* 0x00 */ u8 unk_0x00[0x80];
    /* 0x80 */ Mtx unk_0x80;
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ UnkCamera* unk_0x10;
} UnkStruct_8053AB10;

typedef struct UnkMtxPair {
    /* 0x00 */ Mtx mViewMtx;
    /* 0x30 */ Mtx mProjMtx;
} UnkMtxPair;

typedef struct UnkClass_800EBF88 UnkClass_800EBF88;
typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

typedef struct UnkStruct_8013D5D4 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ UnkClass_800EBF88* unk_0x0C;
} UnkStruct_8013D5D4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern const f32 lbl_8053CE00; /* 0.0f */
extern const f32 lbl_8053CE10; /* 0.5f */

u8 fn_80134CC8(UnkStruct_8053AAF8* self);
void fn_8013B490(UnkStruct_8053AB10* self);
void fn_80046898(Mtx mtx);                /* PSMTXIdentity */
void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */
/* C_MTXLightOrtho */
void fn_80046DFC(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void fn_800EBF88(UnkClass_800EBF88* self, UnkMtxPair* mtx, u8 arg2);

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline void initMtxPair(UnkMtxPair* pair) {
    fn_80046898(pair->mViewMtx);
    fn_80046898(pair->mProjMtx);
}

void fn_8013D5D4(UnkStruct_8013D5D4* self) {
    UnkMtxPair mtx;
    UnkMtxPair unused;

    initMtxPair(&mtx);
    fn_8013B490(lbl_8053AB10);
    initMtxPair(&unused);
    fn_800468C4(lbl_8053AB10->unk_0x10->unk_0x80, mtx.mViewMtx);
    fn_80046DFC(mtx.mProjMtx, lbl_8053CE00, getEfbHeight(lbl_8053A980), lbl_8053CE00, getFbWidth(lbl_8053A980),
                lbl_8053CE10, lbl_8053CE10, lbl_8053CE10, lbl_8053CE10);
    if (!fn_80134CC8(lbl_8053AAF8)) {
        fn_800EBF88(self->unk_0x0C, &mtx, 2);
    }
    fn_800EBF88(self->unk_0x0C, &mtx, 8);
    fn_800EBF88(self->unk_0x0C, &mtx, 10);
}
