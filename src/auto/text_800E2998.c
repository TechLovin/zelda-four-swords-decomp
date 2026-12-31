// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on

// Static initialiser of the J3DShapeMtx classes' matrix load pipelines.

// Pointer to member function, as the compiler lays it out.
typedef struct MemberFuncPtr {
    s32 thisDelta;
    s32 vtblOffset;
    void* func;
} MemberFuncPtr;

extern void fn_800E1354(void);
extern void fn_800E1398(void);
extern void fn_800E13F8(void);
extern void fn_800E1444(void);
extern void fn_800E1A7C(void);
extern void fn_800E1B24(void);
extern void fn_800E1BD8(void);
extern void fn_800E1C80(void);
extern void fn_800E1D34(void);

// Pointer-to-member constants (one object each), copied into the tables at startup.
static MemberFuncPtr lbl_8049BAC0 = { 0, -1, fn_800E1354 };
static MemberFuncPtr lbl_8049BACC = { 0, -1, fn_800E1398 };
static MemberFuncPtr lbl_8049BAD8 = { 0, -1, fn_800E13F8 };
static MemberFuncPtr lbl_8049BAE4 = { 0, -1, fn_800E1444 };
static MemberFuncPtr lbl_8049BAF0[4] = { 0 }; /* J3DShapeMtx::sMtxLoadPipeline */
static MemberFuncPtr lbl_8049BB20 = { 0, -1, fn_800E1A7C };
static MemberFuncPtr lbl_8049BB2C = { 0, -1, fn_800E1B24 };
static MemberFuncPtr lbl_8049BB38 = { 0, -1, fn_800E1BD8 };
static MemberFuncPtr lbl_8049BB44 = { 0, -1, fn_800E1C80 };
static MemberFuncPtr lbl_8049BB50[4] = { 0 }; /* J3DShapeMtxConcatView::sMtxLoadPipeline */
static MemberFuncPtr lbl_8049BB80 = { 0, -1, fn_800E1D34 };
static MemberFuncPtr lbl_8049BB8C = { 0, -1, fn_800E1B24 };
static MemberFuncPtr lbl_8049BB98 = { 0, -1, fn_800E1BD8 };
static MemberFuncPtr lbl_8049BBA4 = { 0, -1, fn_800E1C80 };
static MemberFuncPtr lbl_8049BBB0[4] = { 0 }; /* J3DShapeMtxConcatView::sMtxLoadLODPipeline */

void fn_800E2998(void) {
    lbl_8049BAF0[0] = lbl_8049BAC0;
    lbl_8049BAF0[1] = lbl_8049BACC;
    lbl_8049BAF0[2] = lbl_8049BAD8;
    lbl_8049BAF0[3] = lbl_8049BAE4;
    lbl_8049BB50[0] = lbl_8049BB20;
    lbl_8049BB50[1] = lbl_8049BB2C;
    lbl_8049BB50[2] = lbl_8049BB38;
    lbl_8049BB50[3] = lbl_8049BB44;
    lbl_8049BBB0[0] = lbl_8049BB80;
    lbl_8049BBB0[1] = lbl_8049BB8C;
    lbl_8049BBB0[2] = lbl_8049BB98;
    lbl_8049BBB0[3] = lbl_8049BBA4;
}
__declspec(section ".ctors") extern void (*const fn_800E2998_reference)(void) = fn_800E2998;
