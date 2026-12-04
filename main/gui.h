#ifndef GUI_H
#define GUI_H

#include "vmsys.h"

#include "vmio.h"
#include "vmgraph.h"
#include "vmchset.h"
#include "vmstdlib.h"

typedef enum
{
    SCREEN_MAIN,
    SCREEN_CREATE_WALLET,
    SCREEN_LOAD_PSBT,
    SCREEN_SIGN_PSBT,
    SCREEN_SHOW_QR,
    SCREEN_ABOUT
}
gui_screen_t;

void gui_init(void);
void gui_draw(void);
void gui_handle_key(VMINT event, VMINT key);

#endif