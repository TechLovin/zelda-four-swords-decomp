// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Same object as fn_8012B0D8's.
typedef struct UnkStruct_8012B0D8 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x198 - 0x8];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x250 - 0x234];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x404 - 0x254];
    /* 0x404 */ u8 unk_0x404;
} UnkStruct_8012B0D8;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x179];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;

u8 fn_8012A5EC(UnkStruct_8012B0D8* self);
void fn_8022FE80(s32 index, s32 arg1, s32 arg2, u8 arg3, u8 arg4);
u8 fn_803865B8(s32 player);
u8 fn_80388EEC(s32 playerIdx);
void* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_801183BC(void* self);
void* fn_802D6A9C(void);
void fn_802D9FF4(void* self, s32 arg1, s32 arg2);
void fn_80136798(void* self, s32 arg1, s32 arg2);
void* fn_80119DD0(void);
void fn_80119468(void* self, s32 arg1, s32 arg2);

void fn_8012A9A0(UnkStruct_8012B0D8* self) {
    fn_8012A5EC(self);
    if (!self->unk_0x404) {
        fn_8022FE80(0, self->unk_0x4, self->unk_0x198, 1, 0);
        if (fn_803865B8(0)) {
            fn_80388EEC(0);
            self->unk_0x250 = 40;
            self->unk_0x404 = TRUE;
        }
    } else if (self->unk_0x250 == 0) {
        UnkStruct_8053AB10_24* camera;

        fn_801183BC(fn_8011921C());
        camera = lbl_8053AB10->unk_0x24;
        camera->unk_0x17A = TRUE;
        camera->unk_0x179 = FALSE;
        fn_802D9FF4(fn_802D6A9C(), 0, 0);
        fn_80136798(lbl_8053AAF8, 0xD, 0);
        fn_80119468(fn_80119DD0(), 0, 1);
        self->unk_0x230++;
    }
}
