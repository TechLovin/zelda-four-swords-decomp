/* Functions from 0x801FF698 to 0x801FF744, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_801FF6F0 {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ Vec3f unk_0xC;
    /* 0x18 */ Vec3f unk_0x18;
    /* 0x24 */ Vec3f unk_0x24;
} UnkStruct_801FF6F0;

void fn_801FF698(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x16C) = arg1;
}

void fn_801FF6A0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x190) = arg1;
}

void fn_801FF6A8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xC0) = arg1;
}

void fn_801FF6B0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x18C) = arg1;
}

void fn_801FF6B8(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x1A8) = arg1;
}

void fn_801FF6C0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x118) = arg1;
}

void fn_801FF6C8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x114) = arg1;
}

void fn_801FF6D0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x90) = arg1;
}

void fn_801FF6D8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
}

void fn_801FF6E0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
}

void fn_801FF6E8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x1A0) = arg1;
}

void fn_801FF720(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x19C) = arg1;
}

void fn_801FF728(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x198) = arg1;
}

s32 fn_801FF730(s32 arg0) {
    return arg0 + 0xC;
}

void fn_801FF738(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x31) = 1;
}

