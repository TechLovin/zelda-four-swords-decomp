// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

/* JSystem's JASSeqParser: only a vtable */
typedef struct JASSeqParser {
    void* mVtable;
} JASSeqParser;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern void fn_80028974(GlobalObject* object);
extern void* fn_80021D0C(GlobalObject* object, s16 flag);
extern void* fn_80021CB8(GlobalObject* object, s16 flag);
extern void* fn_80021C64(GlobalObject* object, s16 flag);
extern void* fn_80033730(JASSeqParser* self, s16 flag); /* destructor */

static DestructorChain lbl_804B28E8;
static DestructorChain lbl_804B28F4;
static DestructorChain lbl_804B2900;
static DestructorChain lbl_804B290C;

extern u8 lbl_80493624[]; /* JASSeqParser's vtable */
extern JASSeqParser lbl_8053A380;
extern GlobalObject lbl_804B21AC;
extern GlobalObject lbl_804B21BC;
extern GlobalObject lbl_804B21CC;
extern s8 lbl_8053A2AC;
extern s8 lbl_8053A2AD;
extern s8 lbl_8053A2AE;

void fn_8003363C(void) {
    lbl_8053A380.mVtable = lbl_80493624;
    __register_global_object(&lbl_8053A380, fn_80033730, &lbl_804B28E8);
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_804B28F4);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_804B2900);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_804B290C);
        lbl_8053A2AE = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_8003363C_reference)(void) = fn_8003363C;
