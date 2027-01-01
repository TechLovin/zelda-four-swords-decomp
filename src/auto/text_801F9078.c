// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
typedef struct JKRHeap JKRHeap;

struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

extern "C" {
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                        /* operator new */
void* fn_804578F4(void* self, const UnkVec3f* pos, JKRHeap* heap, u8 numHandles); /* constructor */
/* creates a JKRUnitHeap */
JKRHeap* fn_80085A10(u32 unitSize, u32 size, u32 alignment, JKRHeap* parent, bool errorFlag);
}

inline void* operator new(u32 size, JKRHeap* heap, s32 alignment) { return fn_8008440C(size, heap, alignment); }

/* sound object */
class UnkSoundObject_804578F4 {
public:
    UnkSoundObject_804578F4(const UnkVec3f* pos, JKRHeap* heap, u8 numHandles) {
        fn_804578F4(this, pos, heap, numHandles);
    }

    /* 0x00 */ u8 unk_0x00[0x5C];
}; // size 0x5C

/* The actor manager, destroyed by fn_801F8F6C */
struct UnkStruct_801F9078 {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ JKRHeap* mHeap;
    /* 0x0008 */ void* mActors[0x400];
    /* 0x1008 */ s32 mCount;
    /* 0x100C */ UnkSoundObject_804578F4* unk_0x100C[0x400]; /* one for each actor */
    /* 0x200C */ UnkSoundObject_804578F4* unk_0x200C;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
};

extern "C" {
extern u8 lbl_804A5800[0x10]; /* vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkVec3f lbl_804CABD8;
extern const f32 lbl_8053F828; /* 0.0f */

void fn_80456120(UnkSoundObject_804578F4* self);
void fn_801F62AC(UnkStruct_801F9078* self, JKRHeap* heap);
}

static inline bool isSmallHeapStage() {
    bool result = false;
    if ((lbl_80529DEC.unk_0x118 == 9 && lbl_80529DEC.unk_0x11C == 3) ||
        (lbl_80529DEC.unk_0x118 == 8 && lbl_80529DEC.unk_0x11C == 2)) {
        result = true;
    }
    return result;
}
#pragma cplusplus reset
