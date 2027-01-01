// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* Only the virtual destructor (vtable slot 0x08) is known. */
class UnkClass_802558E4_0xBEC {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_802558E4_0xBEC();
};

/* Only the virtual destructor (vtable slot 0x30) is known. */
class UnkClass_802558E4_0x1250 {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* vtable pointer at 0x08 */
    /* 0x08 */ virtual void unk_vt_0x08();
    /* 0x0C */ virtual void unk_vt_0x0C();
    /* 0x10 */ virtual void unk_vt_0x10();
    /* 0x14 */ virtual void unk_vt_0x14();
    /* 0x18 */ virtual void unk_vt_0x18();
    /* 0x1C */ virtual void unk_vt_0x1C();
    /* 0x20 */ virtual void unk_vt_0x20();
    /* 0x24 */ virtual void unk_vt_0x24();
    /* 0x28 */ virtual void unk_vt_0x28();
    /* 0x2C */ virtual void unk_vt_0x2C();
    /* 0x30 */ virtual ~UnkClass_802558E4_0x1250();
};

/* JPA emitter callback, base destructor fn_800EF320 */
struct UnkCallback_80214F9C {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x10];
}; /* size = 0x14 */

/* Base destructor fn_800EB208 */
struct UnkCallback_8013C5C8 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xC];
}; /* size is a guess, at most 0x10 */

struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ u8 unk_0x0004[0xBEC - 0x4];
    /* 0x0BEC */ UnkClass_802558E4_0xBEC* unk_0x0BEC;
    /* 0x0BF0 */ UnkClass_802558E4_0xBEC* unk_0x0BF0;
    /* 0x0BF4 */ u8 unk_0x0BF4[0x1250 - 0xBF4];
    /* 0x1250 */ UnkClass_802558E4_0x1250* unk_0x1250;
    /* 0x1254 */ UnkClass_802558E4_0x1250* unk_0x1254;
    /* 0x1258 */ u8 unk_0x1258[0x1278 - 0x1258];
    /* 0x1278 */ UnkCallback_80214F9C unk_0x1278;
    /* 0x128C */ u8 unk_0x128C[0x1290 - 0x128C];
    /* 0x1290 */ UnkCallback_80214F9C unk_0x1290;
    /* 0x12A4 */ u8 unk_0x12A4[0x12D0 - 0x12A4];
    /* 0x12D0 */ UnkCallback_80214F9C unk_0x12D0;
    /* 0x12E4 */ u8 unk_0x12E4[0x12E8 - 0x12E4];
    /* 0x12E8 */ UnkCallback_80214F9C unk_0x12E8;
    /* 0x12FC */ u8 unk_0x12FC[0x130C - 0x12FC];
    /* 0x130C */ UnkCallback_80214F9C unk_0x130C;
    /* 0x1320 */ u8 unk_0x1320[0x1330 - 0x1320];
    /* 0x1330 */ UnkCallback_80214F9C unk_0x1330;
    /* 0x1344 */ u8 unk_0x1344[0x1398 - 0x1344];
    /* 0x1398 */ UnkCallback_8013C5C8 unk_0x1398;
    /* 0x13A8 */ UnkCallback_8013C5C8 unk_0x13A8;
}; /* only the start is known */

extern "C" {
extern void* lbl_8049F140[];
extern void* lbl_804A64A8[];
extern void* lbl_804A6F38[]; /* vtable */

void fn_80241E64(UnkPlayer* player);
void* fn_800EB208(void* self, s16 flag);
void* fn_800EF320(void* self, s16 flag);
void dtor_80084580(void* ptr); /* operator delete */
}

static inline void UnkCallback_80214F9C_dtor(UnkCallback_80214F9C* self) {
    if (self != NULL) {
        self->vtable = lbl_804A64A8;
        fn_800EF320(self, 0);
    }
}

static inline void UnkCallback_8013C5C8_dtor(UnkCallback_8013C5C8* self) {
    if (self != NULL) {
        self->vtable = lbl_8049F140;
        fn_800EB208(self, 0);
    }
}

/* destructor */
extern "C" UnkPlayer* fn_802558E4(UnkPlayer* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A6F38;
        fn_80241E64(self);
        delete self->unk_0x0BF0;
        delete self->unk_0x0BEC;
        delete self->unk_0x1254;
        delete self->unk_0x1250;
        UnkCallback_8013C5C8_dtor(&self->unk_0x13A8);
        UnkCallback_8013C5C8_dtor(&self->unk_0x1398);
        UnkCallback_80214F9C_dtor(&self->unk_0x1330);
        UnkCallback_80214F9C_dtor(&self->unk_0x130C);
        UnkCallback_80214F9C_dtor(&self->unk_0x12E8);
        UnkCallback_80214F9C_dtor(&self->unk_0x12D0);
        UnkCallback_80214F9C_dtor(&self->unk_0x1290);
        UnkCallback_80214F9C_dtor(&self->unk_0x1278);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus reset
#pragma exceptions reset
