// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;
typedef struct UnkStruct_80440EE8 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
} UnkStruct_80440EE8;

typedef struct UnkStruct_803B7B90 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ s32 unk_0xC;
} UnkStruct_803B7B90;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;


extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543DFC;
void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(s32, s32, f32, f32);
void fn_80452308(UnkStruct_80440EE8* arg0) {
    fn_8013B490(lbl_8053AB10);
    fn_8009D340(arg0->unk_0x04, lbl_8053AB10->unk_0x10, lbl_80543DFC, lbl_80543DFC);
}

void fn_80453830(UnkStruct_803B7B90* self) {
    self->unk_0x0 = -1;
    self->unk_0x4 = -1;
    self->unk_0x8 = -1;
    self->unk_0xC = -1;
}

void fn_80453874(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}
