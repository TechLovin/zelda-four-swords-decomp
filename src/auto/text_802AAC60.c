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

class UnkActor_802AAC60 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x11C - 0x4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238; /* timer */
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkActorManager_802AAC60 {
    /* 0x0000 */ u8 unk_0x0000[0x305C];
    /* 0x305C */ u8 unk_0x305C;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_8046C878[]; /* "bg_tenso_sch.bin" */

void fn_801F0D20(UnkActor_802AAC60* actor, s32 arg1);
void fn_801F0E34(UnkActor_802AAC60* actor, u32 soundId, s32 arg2);
UnkActorManager_802AAC60* fn_801F856C(void);
void* fn_802D6A9C(void);
void fn_802D7920(void* self, u8 value);
void fn_802FA160(void* arg0, void* sch, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void fn_802AAC60(UnkActor_802AAC60* self);
}

void fn_802AAC60(UnkActor_802AAC60* self) {
    switch (self->unk_0x230) {
        case 0:
            self->unk_0x238--;
            if (self->unk_0x238 == 0) {
                void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C878);
                fn_802FA160(lbl_8053AB10->unk_0x20, sch, 0, 0, 0x40, 0xC0);
                self->unk_0x230 = 1;
                fn_801F0E34(self, 0x30015, 0);
            }
            /* fallthrough */
        case 1:
            switch (self->unk_0x234) {
                case 0:
                    if (self->unkVirtual_0x34()) {
                        fn_801F0D20(self, 3);
                        self->unk_0x230 = 2;
                        self->unk_0x238 = 8;
                    }
                    break;
                case 1:
                default:
                    if (fn_801F856C()->unk_0x305C == 1) {
                        fn_801F0D20(self, 3);
                        self->unk_0x238 = 8;
                        self->unk_0x230 = 2;
                    }
                    break;
            }
            break;
        case 2:
            self->unk_0x238--;
            if (self->unk_0x238 == 0) {
                void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C878);
                fn_802FA160(lbl_8053AB10->unk_0x20, sch, 0xC0, 0, 0x40, 0xC0);
                self->unk_0x230 = 3;
                fn_801F0E34(self, 0x30016, 0);
                self->unk_0x238 = 2;
            }
            break;
        case 3:
            self->unk_0x238--;
            if (self->unk_0x238 == 0) {
                void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C878);
                fn_802FA160(lbl_8053AB10->unk_0x20, sch, 0x180, 0, 0x40, 0xC0);
                fn_802D7920(fn_802D6A9C(), 0);
                self->unk_0x11C = 0;
            }
            break;
        default:
            self->unk_0x11C = 0;
            break;
    }
}
