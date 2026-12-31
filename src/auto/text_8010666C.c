// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

struct UnkActor_8010666C {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0xB8 - 0x94];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x230 - 0xBC];
    /* 0x230 */ void* unk_0x230; /* texture lbl_80539EC8 */
    /* 0x234 */ void* unk_0x234; /* texture lbl_80463FC4 ("black.bti") */
    /* 0x238 */ u8 unk_0x238[0x29C - 0x238];
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_80539EC8;
extern const char lbl_80463FC4[];
extern const f32 lbl_8053C284;
extern const f32 lbl_8053C288;
extern const f32 lbl_8053C28C;
extern const f32 lbl_8053C290;

void fn_801F5938(UnkActor_8010666C* self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8010666C(UnkActor_8010666C* self) {
    fn_801F5938(self);
    self->unk_0x230 = lbl_8053AAF8->unk_0xA4->getResource('????', lbl_80539EC8);
    self->unk_0x234 = lbl_8053AAF8->unk_0xA4->getResource('????', lbl_80463FC4);
    self->unk_0x29C = self->unk_0x090 & 0xF;
    self->unk_0x2A0 = (self->unk_0x090 >> 4) & 0xF;
    self->unk_0x060 = lbl_8053C284;
    self->unk_0x064 = lbl_8053C284;
    self->unk_0x068 = lbl_8053C288;
    self->unk_0x06C = lbl_8053C288;
    self->unk_0x060 = lbl_8053C28C;
    self->unk_0x064 = lbl_8053C28C;
    self->unk_0x068 = lbl_8053C290;
    self->unk_0x06C = lbl_8053C290;
    self->unk_0x0B8 = 1;
}
#pragma cplusplus reset
