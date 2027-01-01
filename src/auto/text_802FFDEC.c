// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define ARRAY_HEADER_SIZE 16
#define GRID_POINT_COUNT (65 * 65)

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
class UnkClass_802FFBF8;
struct ResTIMG;

struct Vec2f {
    f32 x, y;
};

struct Vec3f {
    f32 x, y, z;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char lbl_804711D4[]; /* "filter%d.bti" */
extern const char lbl_804711E4[];
extern u8 lbl_804AA858[]; /* vtable */

void fn_8003B2CC(void);      /* empty Vec3f constructor */
void fn_8009711C(s32* arg0); /* sets it to -1 */
void fn_801546E4(void);      /* empty Vec2f constructor */
void fn_8030029C(void* self);
void fn_803003A8(void);
void fn_803003AC(void* self);
void fn_803004C0(void);
UnkClass_802FFBF8* fn_8043395C(void* self); /* constructor */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count); /* __construct_new_array */
int fn_8006B334(char* str, const char* format, ...);                         /* sprintf */
s32 fn_80083A68(JKRHeap* heap);                                              /* JKRHeap::getTotalFreeSize */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                   /* operator new */
void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment);                   /* operator new[] */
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

// Destructor: fn_802FFBF8.
struct UnkStruct_802FFBF8 {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ void* unk_0x0004[2];
    /* 0x000C */ void* unk_0x000C[3];
    /* 0x0018 */ void* unk_0x0018[3];
    /* 0x0024 */ void* unk_0x0024;
    /* 0x0028 */ void* unk_0x0028[4];
    /* 0x0038 */ void* unk_0x0038[4];
    /* 0x0048 */ void* unk_0x0048[16];
    /* 0x0088 */ void* unk_0x0088[4];
    /* 0x0098 */ void* unk_0x0098[12];
    /* 0x00C8 */ void* unk_0x00C8[12];
    /* 0x00F8 */ void* unk_0x00F8;
    /* 0x00FC */ UnkClass_802FFBF8* unk_0x00FC;
    /* 0x0100 */ Vec3f* unk_0x0100[2]; // grids of points, allocated with an array header
    /* 0x0108 */ s32* unk_0x0108[2];   // allocated with an array header
    /* 0x0110 */ Vec2f* unk_0x0110;    // allocated with an array header
    /* 0x0114 */ u8 unk_0x0114[0x11C - 0x114];
    /* 0x011C */ void* unk_0x011C[4];
    /* 0x012C */ u8 unk_0x012C[0x150 - 0x12C];
    /* 0x0150 */ u8 unk_0x0150[4][0x10];
    /* 0x0190 */ u8 unk_0x0190[4][0x10];
    /* 0x01D0 */ u8 unk_0x01D0[4][0x10];
    /* 0x0210 */ u8 unk_0x0210[0x238C - 0x210];
    /* 0x238C */ void* unk_0x238C;
    /* 0x2390 */ u8 unk_0x2390[0x8];
    /* 0x2398 */ u8 unk_0x2398[256][0x9C];
    /* 0xBF98 */ u8 unk_0xBF98[0x4];
    /* 0xBF9C */ u8 unk_0xBF9C[16][0x28];
    /* 0xC21C */ u8 unk_0xC21C[0x4];
    /* 0xC220 */ u8 unk_0xC220[32][0x88];
    /* 0xD320 */ u8 unk_0xD320[0x4];
    /* 0xD324 */ u8 unk_0xD324[32][0x88];
    /* 0xE424 */ u8 unk_0xE424[0x4];
    /* 0xE428 */ JUTTexture* unk_0xE428[10];
    /* 0xE450 */ u8 unk_0xE450[0x4];
    /* 0xE454 */ JUTTexture* unk_0xE454;
    /* 0xE458 */ u8 unk_0xE458[0xC];
}; // size 0xE464
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_802FFBF8* fn_802FFDEC(UnkStruct_802FFBF8* self, JKRHeap* heap) {
    self->vtable = lbl_804AA858;
    fn_80066FFC(self->unk_0x0150, (void*)fn_803004C0, NULL, sizeof(self->unk_0x0150[0]), 4);
    fn_80066FFC(self->unk_0x0190, (void*)fn_803004C0, NULL, sizeof(self->unk_0x0190[0]), 4);
    fn_80066FFC(self->unk_0x01D0, (void*)fn_803004C0, NULL, sizeof(self->unk_0x01D0[0]), 4);
    fn_80066FFC(self->unk_0x2398, (void*)fn_803003AC, NULL, sizeof(self->unk_0x2398[0]), 256);
    fn_80066FFC(self->unk_0xBF9C, (void*)fn_803003A8, NULL, sizeof(self->unk_0xBF9C[0]), 16);
    fn_80066FFC(self->unk_0xC220, (void*)fn_8030029C, NULL, sizeof(self->unk_0xC220[0]), 32);
    fn_80066FFC(self->unk_0xD324, (void*)fn_8030029C, NULL, sizeof(self->unk_0xD324[0]), 32);
    fn_80083A68(heap);

    for (s32 i = 0; i < 2; i++) {
        self->unk_0x0004[i] = fn_80084514(0x8000, heap, 0x20);
    }
    for (s32 i = 0; i < 3; i++) {
        self->unk_0x000C[i] = fn_80084514(0x200, heap, 0x20);
        self->unk_0x0018[i] = fn_80084514(0x200, heap, 0x20);
    }
    self->unk_0x0024 = fn_80084514(0x2000, heap, 0x20);
    for (s32 i = 0; i < 4; i++) {
        self->unk_0x0028[i] = fn_80084514(0x2000, heap, 0x20);
        self->unk_0x0038[i] = fn_80084514(0x2000, heap, 0x20);
    }
    for (s32 i = 0; i < 16; i++) {
        self->unk_0x0048[i] = fn_80084514(0x2000, heap, 0x20);
    }
    for (s32 i = 0; i < 4; i++) {
        self->unk_0x0088[i] = fn_80084514(0x8000, heap, 0x20);
    }
    for (s32 i = 0; i < 12; i++) {
        self->unk_0x0098[i] = fn_80084514(0x200, heap, 0x20);
        self->unk_0x00C8[i] = fn_80084514(0x200, heap, 0x20);
    }
    self->unk_0x00F8 = fn_80084514(0x8000, heap, 0x20);
    for (s32 i = 0; i < 2; i++) {
        self->unk_0x0100[i] =
            (Vec3f*)fn_800671B0(fn_80084514(GRID_POINT_COUNT * sizeof(Vec3f) + ARRAY_HEADER_SIZE, heap, 0),
                                (void*)fn_8003B2CC, NULL, sizeof(Vec3f), GRID_POINT_COUNT);
        self->unk_0x0108[i] =
            (s32*)fn_800671B0(fn_80084514(GRID_POINT_COUNT * sizeof(s32) + ARRAY_HEADER_SIZE, heap, 0),
                              (void*)fn_8009711C, NULL, sizeof(s32), GRID_POINT_COUNT);
    }
    self->unk_0x0110 = (Vec2f*)fn_800671B0(fn_80084514(0x1000 * sizeof(Vec2f) + ARRAY_HEADER_SIZE, heap, 0),
                                           (void*)fn_801546E4, NULL, sizeof(Vec2f), 0x1000);
    for (s32 i = 0; i < 4; i++) {
        self->unk_0x011C[i] = fn_8008440C(0x68, heap, 0);
    }
    for (s32 i = 0; i < 10; i++) {
        char name[32];
        fn_8006B334(name, lbl_804711D4, i == 0 ? 1 : i);
        self->unk_0xE428[i] =
            new (heap, 0) JUTTexture((const ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', name));
    }
    self->unk_0xE454 =
        new (heap, 0) JUTTexture((const ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', lbl_804711E4));

    UnkClass_802FFBF8* member = (UnkClass_802FFBF8*)fn_8008440C(0xB0, heap, 0);
    if (member != NULL) {
        member = fn_8043395C(member);
    }
    self->unk_0x00FC = member;
    self->unk_0x238C = fn_80084514(0x100, heap, 0x20);
    return self;
}
#pragma cplusplus reset
