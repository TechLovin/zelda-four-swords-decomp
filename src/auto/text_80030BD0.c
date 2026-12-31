/* Functions from 0x80030BD0 to 0x80031844, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80030EA4 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05;
    /* 0x06 */ u8 unk_0x06[0x22];
    /* 0x28 */ s32* unk_0x28;
    /* 0x2C */ s32 unk_0x2C;
} UnkStruct_80030EA4;

extern u8 lbl_804919E4[];
extern u8 lbl_80491A88[];
extern s32 lbl_80539BD8[2];
extern char lbl_80491AD0[];

void* fn_80030C30(void* self, s16 flag);
char* fn_8006D9C0(char* dst, const char* src);
u32 strlen(const char* str);

/* Inlined base class constructor. */
static inline UnkStruct_80030EA4* UnkStruct_80030EA4_BaseInit(UnkStruct_80030EA4* self) {
    self->vtable = lbl_804919E4;
    return self;
}

/* Inlined constructor taking the initial field values. */
static inline UnkStruct_80030EA4* UnkStruct_80030EA4_Init(UnkStruct_80030EA4* self, u8 arg1, s32* arg2) {
    UnkStruct_80030EA4_BaseInit(self);
    self->vtable = lbl_80491A88;
    self->unk_0x05 = arg1;
    self->unk_0x28 = arg2;
    self->unk_0x2C = 0;
    return self;
}

UnkStruct_80030EA4* fn_80030EA4(UnkStruct_80030EA4* self) {
    UnkStruct_80030EA4_BaseInit(self);
    self->vtable = lbl_80491A88;
    self->unk_0x05 = 60;
    self->unk_0x28 = lbl_80539BD8;
    self->unk_0x2C = 0;
    return self;
}

s32 fn_80030EE0(void) {
    return 1;
}

void fn_80030EE8(void) {

}

void fn_80030EEC(void) {

}

void* fn_80030EF0(u8* self, s16 flag) {
    return fn_80030C30(self - 4, flag);
}

void fn_80030EF8(const char* path) {
    u32 len;

    fn_8006D9C0(lbl_80491AD0, path);
    len = strlen(lbl_80491AD0);
    if (lbl_80491AD0[len - 1] != '/') {
        lbl_80491AD0[len] = '/';
        lbl_80491AD0[len + 1] = '\0';
    }
}

