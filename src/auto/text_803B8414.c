// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

struct JUTColor : public GXColor {
    JUTColor(u32 color) { set(color); }
    void set(u32 color) { *(u32*)&r = color; }
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct ResTIMG;
class JKRHeap;
struct JPABaseEmitter;

class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

class J2DPicture {
public:
    J2DPicture(const ResTIMG* img); /* fn_80097800 */

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual void unkVirtual_0xC4();
    /* 0xC8 */ virtual void unkVirtual_0xC8();
    /* 0xCC */ virtual void unkVirtual_0xCC();
    /* 0xD0 */ virtual void unkVirtual_0xD0();
    /* 0xD4 */ virtual void unkVirtual_0xD4();
    /* 0xD8 */ virtual void unkVirtual_0xD8();
    /* 0xDC */ virtual void unkVirtual_0xDC();
    /* 0xE0 */ virtual void unkVirtual_0xE0();
    /* 0xE4 */ virtual void unkVirtual_0xE4();
    /* 0xE8 */ virtual void unkVirtual_0xE8();
    /* 0xEC */ virtual void unkVirtual_0xEC();
    /* 0xF0 */ virtual void unkVirtual_0xF0();
    /* 0xF4 */ virtual void unkVirtual_0xF4();
    /* 0xF8 */ virtual void unkVirtual_0xF8();
    /* 0xFC */ virtual void unkVirtual_0xFC();
    /* 0x100 */ virtual void unkVirtual_0x100();
    /* 0x104 */ virtual void unkVirtual_0x104();
    /* 0x108 */ virtual void unkVirtual_0x108();
    /* 0x10C */ virtual void unkVirtual_0x10C();
    /* 0x110 */ virtual void unkVirtual_0x110();
    /* 0x114 */ virtual void unkVirtual_0x114();
    /* 0x118 */ virtual void unkVirtual_0x118();
    /* 0x11C */ virtual void unkVirtual_0x11C();
    /* 0x120 */ virtual void unkVirtual_0x120();
    /* 0x124 */ virtual void unkVirtual_0x124();
    /* 0x128 */ virtual void unkVirtual_0x128();
    /* 0x12C */ virtual void unkVirtual_0x12C();
    /* 0x130 */ virtual bool setBlackWhite(JUTColor black, JUTColor white);

    /* 0x004 */ u8 unk_0x004[0x164];
}; // size 0x168

struct UnkSoundObject_804578F4;
struct UnkStruct_8045B46C;

extern "C" {
UnkSoundObject_804578F4* fn_804578F4(UnkSoundObject_804578F4* self, const Vec3f* pos, JKRHeap* heap, u8 numHandles);
UnkStruct_8045B46C* fn_8045B46C(UnkStruct_8045B46C* self, u8 arg1, const Vec3f* pos, JKRHeap* heap, u8 numHandles);
}

struct UnkSoundObject_804578F4 {
    UnkSoundObject_804578F4(const Vec3f* pos, JKRHeap* heap, u8 numHandles) { fn_804578F4(this, pos, heap, numHandles); }

    /* 0x00 */ u8 unk_0x00[0x5C];
}; // size 0x5C

/* Derived from UnkSoundObject_804578F4 */
struct UnkStruct_8045B46C {
    UnkStruct_8045B46C(u8 arg0, const Vec3f* pos, JKRHeap* heap, u8 numHandles) {
        fn_8045B46C(this, arg0, pos, heap, numHandles);
    }

    /* 0x00 */ u8 unk_0x00[0x5C];
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5D */ u8 unk_0x5D[3];
}; // size 0x60

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA8];
    /* 0xA8 */ JKRArchive* unk_0xA8;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ JKRHeap* unk_0x008;
    /* 0x00C */ u8 unk_0x00C[0x118 - 0xC];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
};

/* Destructor: fn_803B82FC */
struct UnkStruct_8053ADA8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ J2DPicture* mPicture;
    /* 0x008 */ u8 unk_0x008[0x1C - 0x8];
    /* 0x01C */ UnkStruct_8045B46C* unk_0x1C;
    /* 0x020 */ UnkSoundObject_804578F4* unk_0x20;
    /* 0x024 */ JPABaseEmitter* mEmitters[50];
    /* 0x0EC */ Vec3f unk_0xEC; /* position of the sound object at 0x20 */
    /* 0x0F8 */ Vec3f unk_0xF8[10];
    /* 0x170 */ s32 unk_0x170[10];
    /* 0x198 */ u8 unk_0x198[0x28C - 0x198];
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ u8 unk_0x294;
    /* 0x295 */ u8 unk_0x295;
    /* 0x296 */ u8 mAlpha;
};

extern "C" {
extern u8 lbl_804AFAB0[];         /* UnkStruct_8053ADA8 vtable */
extern const char lbl_80476520[]; /* "rock_24_20_4i_e.bfn" */
extern const char lbl_80476534[];
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053ADA8* lbl_8053ADA8; /* the instance */
extern const f32 lbl_80543440;           /* 0.0f */

void fn_8003B2CC(void);                                                      /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
s32 fn_80083A68(JKRHeap* heap);                                              /* JKRHeap::getTotalFreeSize */
void* fn_804030C4(u32 type, const char* name);                               /* gets a resource from the archive */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053ADA8* fn_803B8414(UnkStruct_8053ADA8* self) {
    self->vtable = lbl_804AFAB0;
    fn_80066FFC(self->unk_0xF8, (void*)fn_8003B2CC, 0, sizeof(Vec3f), 10);
    self->unk_0x28C = -1;
    self->unk_0x290 = -1;
    fn_80083A68(lbl_80529DEC.unk_0x008);
    lbl_8053ADA8 = self;
    lbl_8053AAF8->unk_0xA8->getResource('????', lbl_80476520);

    for (int i = 0; i < 50; i++) {
        self->mEmitters[i] = 0;
    }

    const ResTIMG* img = (const ResTIMG*)fn_804030C4('TIMG', lbl_80476534);
    self->mPicture = new J2DPicture(img);
    self->mPicture->setBlackWhite(JUTColor(0x000000FF), JUTColor(0));

    self->unk_0xEC.x = lbl_80543440;
    self->unk_0xEC.y = lbl_80543440;
    self->unk_0xEC.z = lbl_80543440;
    self->unk_0x1C = new UnkStruct_8045B46C(0, 0, 0, 8);
    self->unk_0x20 = new UnkSoundObject_804578F4(&self->unk_0xEC, 0, 8);

    for (int i = 0; i < 10; i++) {
        self->unk_0xF8[i].x = lbl_80543440;
        self->unk_0xF8[i].y = lbl_80543440;
        self->unk_0xF8[i].z = lbl_80543440;
        self->unk_0x170[i] = -1;
    }

    if (lbl_80529DEC.unk_0x118 == 9 && lbl_80529DEC.unk_0x11C == 3) {
        lbl_80529DEC.unk_0x118 = 7;
        lbl_80529DEC.unk_0x11C = 3;
    }
    return self;
}
#pragma cplusplus reset
