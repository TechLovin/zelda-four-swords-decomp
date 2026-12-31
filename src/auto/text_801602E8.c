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
class JUTPalette;
class JUTTexture;
struct ResTIMG;

struct UnkVec_801602E8 {
    f32 x, y, z;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char lbl_804661B0[]; /* "circle.bti" */
extern const char lbl_804661BC[]; /* "circle2.bti" */
extern u8 lbl_804A03A8[];         /* vtable */

void fn_8003B2CC(void);                                                      /* empty vector constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
s32 fn_80083A68(JKRHeap* heap);                                              /* JKRHeap::getTotalFreeSize */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                   /* operator new */
void fn_800923D8(JUTTexture* self, const ResTIMG* img, u8 tlutName);         /* JUTTexture::storeTIMG */
}

class JUTTexture {
public:
    JUTTexture(const ResTIMG* img) {
        mEmbPalette = 0;
        fn_800923D8(this, img, 0);
        mFlags &= 2;
    }

    void* operator new(u32 size, JKRHeap* heap, s32 alignment) { return fn_8008440C(size, heap, alignment); }

    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ JUTPalette* mEmbPalette;
    /* 0x2C */ u8 unk_0x2C[0x3B - 0x2C];
    /* 0x3B */ u8 mFlags;
    /* 0x3C */ u8 unk_0x3C[0x4];
}; // size 0x40

// Owns two JUTTextures (destructor: fn_80160278).
struct UnkStruct_80160278 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x80];
    /* 0x084 */ UnkVec_801602E8 unk_0x084[32];
    /* 0x204 */ u8 unk_0x204[0x8C];
    /* 0x290 */ JUTTexture* unk_0x290;
    /* 0x294 */ JUTTexture* unk_0x294;
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_80160278* fn_801602E8(UnkStruct_80160278* self, JKRHeap* heap) {
    self->vtable = lbl_804A03A8;
    fn_80066FFC(self->unk_0x084, (void*)fn_8003B2CC, NULL, sizeof(UnkVec_801602E8), 32);
    fn_80083A68(heap);
    self->unk_0x290 = new (heap, 0) JUTTexture((const ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', lbl_804661B0));
    self->unk_0x294 = new (heap, 0) JUTTexture((const ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', lbl_804661BC));
    return self;
}
#pragma cplusplus reset
