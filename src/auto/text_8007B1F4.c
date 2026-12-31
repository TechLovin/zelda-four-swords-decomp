/* Functions from 0x8007B1F4 to 0x8007B650, found by decomp-toolkit. */
#include "common.h"
typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;


extern void* fn_80086EDC(GlobalObject* object, s16 flag);
extern void dtor_80084580(void* ptr);
void* fn_8007B1F4(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_80086EDC(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

void fn_8007B418(void);
void fn_8007B248(void) {
    fn_8007B418();
}

