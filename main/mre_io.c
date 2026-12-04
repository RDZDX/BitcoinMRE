#include "vmstdlib.h"
#include "mre_io.h"
#include "share.h"

//extern VMINT layer_handle[1];
//extern VMINT layer_hdl[1];
//extern VMINT g_mre_drv;

VMINT g_mre_drv = -1;

VMINT mre_get_drv(void) { return g_mre_drv; }

void mre_set_drv(void) {
    VMINT drv;
//    vm_log_debug("Entering mre_set_drv function");
    if ((drv = vm_get_removable_driver()) < 0) {
        drv = vm_get_system_driver();
    }
    g_mre_drv = drv;
//    vm_log_debug("Exiting mre_set_drv function");
}
