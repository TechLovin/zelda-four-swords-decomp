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

class JKRHeap;
struct JPAEmitterManager;
struct ResTIMG;

struct JPAResourceManager {
    /* 0x00 */ u8 unk_0x00[0x14];
}; // size 0x14

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10_0x34 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ const ResTIMG* unk_0x20;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ UnkStruct_8053AB10_0x34* unk_0x34;
};

struct UnkEntry_8013F584 {
    /* 0x0 */ u8 unk_0x0[0x10];
};

// Owns the particle managers (destructor: fn_8013F378).
struct UnkObject_8013F378 {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ JKRHeap* mHeap;
    /* 0x0008 */ JPAResourceManager* mResourceManager;
    /* 0x000C */ JPAEmitterManager* mEmitterManager;
    /* 0x0010 */ UnkEntry_8013F584 unk_0x0010[0x400];
    /* 0x4010 */ u8 unk_0x4010[0x100];
    /* 0x4110 */ u8 unk_0x4110[12];
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8049F178[];      /* vtable */

extern const char lbl_80465980[] = "jen_blue_tsume.bti";
extern const char lbl_80465994[] = "AK_dummyGenB00";
extern const char lbl_804659A4[] = "jen_green_tsume.bti";
extern const char lbl_804659B8[] = "AK_dummyGenG00";
extern const char lbl_804659C8[] = "jen_red_tsume.bti";
extern const char lbl_804659DC[] = "AK_dummyGenR00";
extern const char lbl_804659EC[] = "jen_purple_tsume.bti";
extern const char lbl_80465A04[] = "AK_dummyGenP00";
extern const char lbl_80465A14[] = "jen_8_3_tsume.bti";
extern const char lbl_80465A28[] = "AK_dummyGenS00";
extern const char lbl_80465A38[] = "particle.jpc";
extern const char lbl_80465A48[] = "***** particle.jpc load *****\n";
extern const char lbl_80465A68[] = "AK_kagerouSwap00";

void OSReport(const char* format, ...);
void fn_8013F584(void);                                                      /* empty entry constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                   /* operator new */
JKRHeap* fn_80084BAC(u32 size, JKRHeap* parent, bool errorFlag);             /* JKRSolidHeap::create */
s32 fn_80084D84(JKRHeap* self);                                              /* JKRSolidHeap::adjustSize */
JPAEmitterManager* fn_800EBA98(void* self, u32 ptclMax, u32 emtrMax, JKRHeap* heap, u8 groupMax, u8 resMax);
void fn_800EC2AC(JPAEmitterManager* self, JPAResourceManager* resMgr, u8 resMgrID);
JPAResourceManager* fn_800F3750(JPAResourceManager* self, const void* data, JKRHeap* heap);
const ResTIMG* fn_800F37E8(JPAResourceManager* self, const ResTIMG* img, const char* name); /* swapTexture */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkObject_8013F378* fn_8013F3E4(UnkObject_8013F378* self, JKRHeap* parent) {
    JPAResourceManager* resMgr;
    JPAEmitterManager* emitterMgr;

    self->vtable = lbl_8049F178;
    fn_80066FFC(self->unk_0x0010, (void*)fn_8013F584, NULL, sizeof(UnkEntry_8013F584), 0x400);
    self->mHeap = fn_80084BAC(-1, parent, false);

    resMgr = (JPAResourceManager*)fn_8008440C(sizeof(JPAResourceManager), self->mHeap, 0);
    if (resMgr != NULL) {
        resMgr = fn_800F3750(resMgr, lbl_8053AAF8->unk_0xA4->getResource('????', lbl_80465980 + 0xB8), self->mHeap);
    }
    self->mResourceManager = resMgr;
    OSReport(lbl_80465980 + 0xC8);

    emitterMgr = (JPAEmitterManager*)fn_8008440C(0x30, self->mHeap, 0);
    if (emitterMgr != NULL) {
        emitterMgr = fn_800EBA98(emitterMgr, 0x1C00, 0x200, self->mHeap, 11, 8);
    }
    self->mEmitterManager = emitterMgr;
    fn_800EC2AC(self->mEmitterManager, self->mResourceManager, 0);
    fn_800F37E8(self->mResourceManager, lbl_8053AB10->unk_0x34->unk_0x20, lbl_80465980 + 0xE8);
    fn_80084D84(self->mHeap);

    self->unk_0x4110[0] = 200;
    self->unk_0x4110[1] = 250;
    self->unk_0x4110[2] = 172;
    self->unk_0x4110[3] = 250;
    self->unk_0x4110[4] = 174;
    self->unk_0x4110[5] = 172;
    self->unk_0x4110[6] = 180;
    self->unk_0x4110[7] = 210;
    self->unk_0x4110[8] = 230;
    self->unk_0x4110[9] = 240;
    self->unk_0x4110[10] = 180;
    self->unk_0x4110[11] = 240;
    return self;
}
#pragma cplusplus reset
