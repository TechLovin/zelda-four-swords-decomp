// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class JKRHeap;
struct UnkObject_8013A538;
struct UnkStruct_8053AD68;
struct UnkObject_803A59E0;
struct UnkObject_803A8884;
struct UnkObject_8039027C;
struct UnkObject_803D0264;
struct UnkObject_803DFF40;

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[4];
    /* 0x04 */ UnkObject_8013A538* unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x14];
    /* 0x1C */ UnkStruct_8053AD68* unk_0x1C;
    /* 0x20 */ UnkObject_803A59E0* unk_0x20;
    /* 0x24 */ UnkObject_803D0264* unk_0x24;
    /* 0x28 */ UnkObject_803DFF40* unk_0x28;
    /* 0x2C */ UnkObject_803A8884* unk_0x2C;
    /* 0x30 */ UnkObject_8039027C* unk_0x30;
    /* 0x34 */ u8 unk_0x34[0x4B];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[7];
    /* 0x87 */ u8 unk_0x87;
    /* 0x88 */ u8 unk_0x88[0x10];
    /* 0x98 */ JKRHeap* mHeap;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ s32 unk_0x120;
    /* 0x124 */ s32 unk_0x124;
    /* 0x128 */ s32 unk_0x128;
    /* 0x12C */ s32 unk_0x12C;
    /* 0x130 */ u8 unk_0x130[0x224];
}; // size 0x354

struct UnkScene {
    void setStage(s32 area, s32 room) {
        unk_0x4 = area;
        unk_0x8 = room;
    }

    /* 0x0 */ u8 unk_0x0[4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AB10;

u8 fn_80083A94(JKRHeap* heap, u8 groupID);                 /* JKRHeap::changeGroupID */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment); /* operator new */
void fn_80139958(void);
void fn_8013A1A4(UnkObject_8013A538* self);
void fn_8013BE04(void* self);
UnkScene* fn_802D6A9C(void);

/* constructors */
void* fn_8013A538(void* self, JKRHeap* heap);
void* fn_8037A8D4(void* self);
void* fn_803A59E0(void* self);
void* fn_803A8884(void* self);
void* fn_8039027C(void* self);
void* fn_803D0264(void* self);
void* fn_803DFF40(void* self);
}

/* new (heap, 0) of a class whose constructor is only known by its address */
static inline void* createObject(JKRHeap* heap, u32 size, void* (*construct)(void*)) {
    void* object = fn_8008440C(size, heap, 0);
    if (object != NULL) {
        object = construct(object);
    }
    return object;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80135020(UnkStruct_8053AAF8* self, s32 arg1) {
    switch (arg1) {
        case 7:
            if (self->unk_0x04 == NULL) {
                void* object = fn_8008440C(0x38, self->mHeap, 0);
                if (object != NULL) {
                    object = fn_8013A538(object, self->mHeap);
                }
                self->unk_0x04 = (UnkObject_8013A538*)object;
                fn_8013BE04(lbl_8053AB10);
                if (lbl_8053AAF8->unk_0x7F != 0) {
                    s32 room = lbl_80529DEC.unk_0x11C;
                    s32 area = lbl_80529DEC.unk_0x118;
                    fn_802D6A9C()->setStage(area, room);
                } else {
                    s32 room = lbl_80529DEC.unk_0x12C;
                    s32 area = lbl_80529DEC.unk_0x128;
                    fn_802D6A9C()->setStage(area, room);
                }
                fn_8013A1A4(self->unk_0x04);
            }
            break;
        case 12:
            if (self->unk_0x1C == NULL) {
                u8 groupID = fn_80083A94(self->mHeap, 1);
                self->unk_0x1C = (UnkStruct_8053AD68*)createObject(self->mHeap, 0x20, fn_8037A8D4);
                fn_80083A94(self->mHeap, groupID);
                fn_80139958();
            }
            break;
        case 1:
            if (self->unk_0x20 == NULL) {
                u8 groupID = fn_80083A94(self->mHeap, 1);
                self->unk_0x20 = (UnkObject_803A59E0*)createObject(self->mHeap, 0x158, fn_803A59E0);
                fn_80083A94(self->mHeap, groupID);
                self->unk_0x87 = 0;
            }
            break;
        case 2:
        case 5:
            if (self->unk_0x28 == NULL) {
                u8 groupID = fn_80083A94(self->mHeap, 1);
                self->unk_0x28 = (UnkObject_803DFF40*)createObject(self->mHeap, 0x120, fn_803DFF40);
                fn_80083A94(self->mHeap, groupID);
            }
            break;
        case 3:
            if (self->unk_0x24 == NULL) {
                u8 groupID = fn_80083A94(self->mHeap, 1);
                self->unk_0x24 = (UnkObject_803D0264*)createObject(self->mHeap, 0x1AC, fn_803D0264);
                fn_80083A94(self->mHeap, groupID);
            }
            break;
        case 4:
            if (self->unk_0x2C == NULL) {
                u8 groupID = fn_80083A94(self->mHeap, 1);
                self->unk_0x2C = (UnkObject_803A8884*)createObject(self->mHeap, 0x10, fn_803A8884);
                fn_80083A94(self->mHeap, groupID);
            }
            break;
        case 6:
            if (self->unk_0x30 == NULL) {
                u8 groupID = fn_80083A94(self->mHeap, 1);
                self->unk_0x30 = (UnkObject_8039027C*)createObject(self->mHeap, 0x10, fn_8039027C);
                fn_80083A94(self->mHeap, groupID);
            }
            break;
        case 0:
        case 8:
        case 9:
        case 10:
        case 11:
            break;
    }
}
#pragma cplusplus reset
