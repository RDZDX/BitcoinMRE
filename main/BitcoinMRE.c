#include "BitcoinMRE.h"

//extern VMINT layer_handle[1];
//extern VMINT layer_hdl[1];
//extern VMINT g_mre_drv;

//void nk_mre_handle_sys_event(VMINT message, VMINT param) {
//    switch (message) {
//        case VM_MSG_CREATE:
//            gui_init();
//            break;
//        case VM_MSG_ACTIVE:
//            break;
//        case VM_MSG_PAINT:
////            if (nk_gui_init_done == 0) {
////                if (layer_hdl[0] != -1) {
////                    vm_graphic_delete_layer(layer_hdl[0]);
////                    layer_hdl[0] = -1;
////                }
////                layer_hdl[0] = vm_graphic_create_layer(0, 0, vm_graphic_get_screen_width(),
////                                            vm_graphic_get_screen_height(), -1);
////                vm_graphic_active_layer(layer_hdl[0]);
////                vm_graphic_set_clip(0, 0, vm_graphic_get_screen_width(), vm_graphic_get_screen_height());

////                nk_gui_init_done++;
////                initiate_nk_gui();
////            } else {
////                update_gui();
////            }
//            gui_draw();
//            break;

//        case VM_MSG_HIDE:
//        case VM_MSG_INACTIVE:
////            if (layer_hdl[0] != -1) {
////                vm_graphic_delete_layer(layer_hdl[0]);
////                layer_hdl[0] = -1;
////            }
////            if (g_camera_preview) {
////                stop_preview();
////            }
//            break;

//        case VM_MSG_QUIT:
////            if (layer_hdl[0] != -1) {
////                vm_graphic_delete_layer(layer_hdl[0]);
////                layer_hdl[0] = -1;
////            }
////            clean_and_exit(0);
//            break;
//    }
//}

void nk_mre_handle_sys_event(VMINT message, VMINT param) {

	switch (message) {
	case VM_MSG_CREATE:
	case VM_MSG_ACTIVE:
                gui_init();
		break;

	case VM_MSG_PAINT:
//                draw_hello();
		break;

	case VM_MSG_INACTIVE:
//		if( layer_hdl[0] != -1 )
//			vm_graphic_delete_layer(layer_hdl[0]);

		break;
	case VM_MSG_QUIT:
//		if( layer_hdl[0] != -1 )
//			vm_graphic_delete_layer(layer_hdl[0]);
		break;
	}
}

//void nk_mre_handle_sys_event(VMINT message, VMINT param) { //#ifdef SUPPORT_BG

//	switch (message) {
//	case VM_MSG_CREATE:
//                gui_init();
//		break;
//	case VM_MSG_PAINT:
////		layer_hdl[0] = vm_graphic_create_layer(0, 0,
////			vm_graphic_get_screen_width(),
////			vm_graphic_get_screen_height(),
////			-1);
////		vm_graphic_set_clip(0, 0,
////			vm_graphic_get_screen_width(),
////			vm_graphic_get_screen_height());
////                draw_hello();
//		break;
//	case VM_MSG_HIDE:
////		if( layer_hdl[0] != -1 )
////		{
////			vm_graphic_delete_layer(layer_hdl[0]);
////			layer_hdl[0] = -1;
////		}
//		break;
//	case VM_MSG_QUIT:
////		if( layer_hdl[0] != -1 )
////		{
////			vm_graphic_delete_layer(layer_hdl[0]);
////			layer_hdl[0] = -1;
////		}
//		break;
//	}
//}

void vm_main(void) {

    VMINT drv;
    mre_set_drv();
    if ((drv = vm_get_removable_driver()) < 0)
    {
	drv = mre_get_drv(); 
    }
//    layer_hdl[0] = -1;
    vm_mul_lang_set_lang(VM_LANG_ENG);

    vm_reg_sysevt_callback(nk_mre_handle_sys_event);  // looks at implementation event handler (does thesame thing)
    vm_reg_keyboard_callback(gui_handle_key);

}
