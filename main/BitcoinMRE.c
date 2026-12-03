#include "BitcoinMRE.h"

extern VMINT layer_handle[1];
extern VMINT layer_hdl[1];
extern VMINT g_mre_drv;

void vm_main(void) {
    VMINT drv;

#ifdef MRE_LOG_ON /* if loging is on */
    VMCHAR log_file[MRE_STR_SIZE_MAX] = {0};

    mre_set_drv();

    if ((drv = vm_get_removable_driver()) < 0) {
        drv = mre_get_drv();
    }
    sprintf(log_file, "%c:\\mre.log", drv);
//    vm_log_init(log_file, VM_DEBUG_LEVEL);
#endif

    mre_set_drv();
//    vm_log_debug("vm_main function starts");
    layer_hdl[0] = -1;
    vm_mul_lang_set_lang(VM_LANG_ENG);

    // For Nuklear Testing:
    vm_reg_sysevt_callback(nk_mre_handle_sys_event);  // looks at implementation event handler (does thesame thing)
    vm_reg_keyboard_callback(nk_mre_handle_key_event);  // Keyboard callback
    vm_reg_pen_callback(nk_mre_handle_penevt);  // Pen callback - not really needed
}
