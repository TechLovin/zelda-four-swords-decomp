// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern void fn_80028974(GlobalObject* object);
extern void* fn_80021C64(GlobalObject* object, s16 flag);

extern DestructorChain lbl_804B2524;
extern GlobalObject lbl_804B21CC;
extern s8 lbl_8053A2AE;

void fn_8002A504(void) {
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_804B2524);
        lbl_8053A2AE = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_8002A504_reference)(void) = fn_8002A504;
