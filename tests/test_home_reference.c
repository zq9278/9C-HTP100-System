#include <assert.h>
#include "home_reference.h"
int main(void)
{
    assert(!HomeReference_Triggered(0x101));
    assert(HomeReference_Triggered(0x409));
    assert(HomeReference_Triggered(0x402));
    assert(HomeReference_Triggered(0x420));
    assert(!HomeReference_Triggered(0x701)); /* Zero without right limit is not home. */
    assert(!HomeReference_Triggered(0x401));
    return 0;
}
