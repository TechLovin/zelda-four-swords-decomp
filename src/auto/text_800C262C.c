// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on

// Static initialiser of J3DDrawBuffer's sort and draw function tables.

// Pointer to member function, as the compiler lays it out.
typedef struct MemberFuncPtr {
    s32 thisDelta;
    s32 vtblOffset;
    void* func;
} MemberFuncPtr;

extern void fn_800C1F90(void);
extern void fn_800C20F4(void);
extern void fn_800C22DC(void);
extern void fn_800C23F8(void);
extern void fn_800C2448(void);
extern void fn_800C249C(void);
extern void fn_800C2524(void);
extern void fn_800C25A8(void);

// Pointer-to-member constants (one object each), copied into the tables at startup.
static MemberFuncPtr lbl_8049A7F8 = { 0, -1, fn_800C1F90 };
static MemberFuncPtr lbl_8049A804 = { 0, -1, fn_800C20F4 };
static MemberFuncPtr lbl_8049A810 = { 0, -1, fn_800C22DC };
static MemberFuncPtr lbl_8049A81C = { 0, -1, fn_800C23F8 };
static MemberFuncPtr lbl_8049A828 = { 0, -1, fn_800C2448 };
static MemberFuncPtr lbl_8049A834 = { 0, -1, fn_800C249C };
static MemberFuncPtr lbl_8049A840[6] = { 0 }; /* J3DDrawBuffer::sortFuncTable */
static MemberFuncPtr lbl_8049A888 = { 0, -1, fn_800C2524 };
static MemberFuncPtr lbl_8049A894 = { 0, -1, fn_800C25A8 };
static MemberFuncPtr lbl_8049A8A0[2] = { 0 }; /* J3DDrawBuffer::drawFuncTable */

void fn_800C262C(void) {
    lbl_8049A840[0] = lbl_8049A7F8;
    lbl_8049A840[1] = lbl_8049A804;
    lbl_8049A840[2] = lbl_8049A810;
    lbl_8049A840[3] = lbl_8049A81C;
    lbl_8049A840[4] = lbl_8049A828;
    lbl_8049A840[5] = lbl_8049A834;
    lbl_8049A8A0[0] = lbl_8049A888;
    lbl_8049A8A0[1] = lbl_8049A894;
}
__declspec(section ".ctors") extern void (*const fn_800C262C_reference)(void) = fn_800C262C;
