// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

const char lbl_80475F58[] = "w_kumo.bmd";
const char lbl_80475F64[] = "w_kumo.btk";
const char lbl_80475F70[] = "w_kumo1.bmd";
const char lbl_80475F7C[] = "w_kumo1.btk";
const char lbl_80475F88[] = "w_kumo1.brk";
const char lbl_80475F94[] = "w_kumo2.bmd";
const char lbl_80475FA0[] = "w_kumo2.btk";
const char lbl_80475FAC[] = "w_kumo2.brk";
const char lbl_80475FB8[] = "w_kumo3.bmd";
const char lbl_80475FC4[] = "w_kumo3.btk";
const char lbl_80475FD0[] = "w_kumo3.brk";
const char lbl_80475FDC[] = "w_kumo4.bmd";
const char lbl_80475FE8[] = "w_kumo4.btk";
const char lbl_80475FF4[] = "w_kumo4.brk";
const char lbl_80476000[] = "w_kumo5.bmd";
const s16 lbl_8047600C[8] = { 0, 1, 2, 0, 1, 2, -1, 0 };
const s32 lbl_8047601C[9] = { 0, 1, 2, 1, 6, 3, 4, 5, 4 };
const char lbl_80476040[] = "enemy_both2_sob.bin";
const char lbl_80476054[] = "gb_ch_obj_base_sch.szs";
const char lbl_8047606C[] = "gb_ch_obj_tr_schE.szs";
const char lbl_80476084[] = "cu_cl_obj_base_scl.szs";
const char lbl_8047609C[] = "player_sch.szs";
const char lbl_804760AC[] = "gals_sch.szs";

#pragma cplusplus on
/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_802F9714 {
    /* 0x0000 */ u8 unk_0x0000[0x2364];
    /* 0x2364 */ u8 unk_0x2364;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_802F9714* unk_0x20;
};

struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ u32 unk_0x58; // sound ID of the current music
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x242];
    /* 0x242 */ u8 unk_0x242; // object graphics are loaded
    /* 0x243 */ u8 unk_0x243[0x249 - 0x243];
    /* 0x249 */ u8 unk_0x249;
}; // only the start is known

struct UnkStruct_8016ED88_Entry {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ u8 unk_0x04[0x10];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u8 unk_0x18[0x4];
}; // size 0x1C

struct UnkStruct_8016ED88 {
    /* 0x00 */ UnkStruct_8016ED88_Entry entries[4];
}; // size 0x70

struct UnkStruct_803A5380 {
    /* 0x000 */ u8 unk_0x000[0x4C];
    /* 0x04C */ f32 unk_0x04C;
    /* 0x050 */ f32 unk_0x050;
    /* 0x054 */ s32 unk_0x054;
    /* 0x058 */ u8 unk_0x058[0x5C - 0x58];
    /* 0x05C */ s32 unk_0x05C;
    /* 0x060 */ s32 unk_0x060;
    /* 0x064 */ s32 unk_0x064;
    /* 0x068 */ s16 unk_0x068;
    /* 0x06A */ s16 unk_0x06A;
    /* 0x06C */ s16 unk_0x06C;
    /* 0x06E */ s16 unk_0x06E;
    /* 0x070 */ s16 unk_0x070;
    /* 0x072 */ s16 unk_0x072;
    /* 0x074 */ s16 unk_0x074;
    /* 0x076 */ s16 unk_0x076;
    /* 0x078 */ s16 unk_0x078;
    /* 0x07A */ s16 unk_0x07A;
    /* 0x07C */ s16 unk_0x07C;
    /* 0x07E */ s16 unk_0x07E;
    /* 0x080 */ s16 unk_0x080;
    /* 0x082 */ s16 unk_0x082;
    /* 0x084 */ s32 unk_0x084;
    /* 0x088 */ s32 unk_0x088;
    /* 0x08C */ u8 unk_0x08C;
    /* 0x090 */ UnkStruct_8016ED88 unk_0x090;
    /* 0x100 */ u8 unk_0x100[0x14C - 0x100];
    /* 0x14C */ u8 unk_0x14C;
    /* 0x14D */ u8 unk_0x14D;
    /* 0x14E */ u8 unk_0x14E[0x150 - 0x14E];
    /* 0x150 */ u8 unk_0x150;
    /* 0x154 */ s32 unk_0x154;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053AF80* lbl_8053AF80; // sound manager
extern const f32 lbl_805432E0;           /* 0.0f */

void fn_8016ED88(UnkStruct_8016ED88* self);
void fn_802F93F4(UnkStruct_802F9714* self, void* src, s32 offset, s32 index, s32 dstOffset, u32 size, u8 rotate);
void fn_802F9714(UnkStruct_802F9714* self, void* src, s32 offset, s32 index, s32 dstOffset, u32 size);
void fn_802FF798(UnkStruct_802F9714* self);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803A5380(UnkStruct_803A5380* self) {
    if (lbl_80529DEC.unk_0x242 == 0) {
        void* res;

        lbl_80529DEC.unk_0x242 = 1;
        fn_802FF798(lbl_8053AB10->unk_0x20);

        res = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_80476054);
        fn_802F9714(lbl_8053AB10->unk_0x20, res, 0, 0, 0, 0);
        res = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8047606C);
        fn_802F9714(lbl_8053AB10->unk_0x20, res, 0, 0, 0x7000, 0);
        res = lbl_8053AAF8->unk_0xA4->getResource('SCL ', lbl_80476084);
        fn_802F93F4(lbl_8053AB10->unk_0x20, res, 0, 0, 0, 0, 0);

        res = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8047609C);
        fn_802F9714(lbl_8053AB10->unk_0x20, res, 0, 2, 0x4000, 0);
        res = lbl_8053AAF8->unk_0xA4->getResource('SCL ', lbl_80476084);
        fn_802F93F4(lbl_8053AB10->unk_0x20, res, 0, 2, 0, 0, 0);

        res = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_804760AC);
        fn_802F9714(lbl_8053AB10->unk_0x20, res, 0, 3, 0, 0);
        res = lbl_8053AAF8->unk_0xA4->getResource('SCL ', lbl_80476084);
        fn_802F93F4(lbl_8053AB10->unk_0x20, res, 0, 3, 0, 0, 0);

        lbl_8053AB10->unk_0x20->unk_0x2364 = 1;
    }

    self->unk_0x154 = 1;
    self->unk_0x14C = 0;
    self->unk_0x050 = lbl_805432E0;
    self->unk_0x04C = lbl_805432E0;
    self->unk_0x06E = 0;
    self->unk_0x072 = 0;
    self->unk_0x07A = 0;
    self->unk_0x07E = 0;
    self->unk_0x14D = 0;
    self->unk_0x074 = 0;
    self->unk_0x076 = 0;
    self->unk_0x078 = 0;
    self->unk_0x060 = 0;
    self->unk_0x064 = 0;
    self->unk_0x06C = 0;
    self->unk_0x05C = 0;
    self->unk_0x07C = 0;
    self->unk_0x080 = 0;
    self->unk_0x082 = 60;
    self->unk_0x054 = 0;
    if (lbl_80529DEC.unk_0x249 != 0) {
        self->unk_0x068 = 0;
    } else {
        self->unk_0x068 = 255;
    }
    self->unk_0x06A = 0;
    self->unk_0x150 = 0;
    self->unk_0x084 = 120;
    self->unk_0x088 = 60;
    self->unk_0x08C = 1;
    fn_8016ED88(&self->unk_0x090);

    if (lbl_80529DEC.unk_0x249 != 0) {
        if (lbl_8053AF80->unk_0x58 != 0x01000006) {
            fn_80458FF0(lbl_8053AF80, 0x01000006, 0, 0);
        }
        self->unk_0x082 = 60;
    }
}
#pragma cplusplus reset
