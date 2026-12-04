#include <string.h>

#include "gui.h"
#include "vmchset.h"
#include "vmgraph.h"

#define SCR_W scr_w
#define SCR_H scr_h

#define C_WHITE VM_COLOR_WHITE
#define C_BLACK VM_COLOR_BLACK
#define C_BLUE VM_COLOR_BLUE

static VMINT layer = -1;
static VMUINT8* buf = NULL;

static int scr_w;
static int scr_h;

static gui_screen_t current_screen;

static int menu_index;

static const char* main_menu[] = {"Create Wallet", 
                                  "Load PSBT",
                                  "Sign PSBT",
                                  "Show QR",
                                  "About",
                                  "Exit"};

#define MENU_COUNT (sizeof(main_menu) / sizeof(main_menu[0]))

static void draw_text(int x, int y, const char* text, VMUINT16 color) {
    VMWCHAR ws[128];

    vm_ascii_to_ucs2(ws, sizeof(ws), (VMSTR)text);
    vm_graphic_textout(buf, x, y, ws, vm_wstrlen(ws), color);
}

static void draw_main_screen(void) {
    int i;

    draw_text(10, 5, "BitcoinMRE", VM_COLOR_BLACK);

    for (i = 0; i < MENU_COUNT; i++) {
        int y = 35 + i * 20;

        if (i == menu_index) {
            vm_graphic_fill_rect(buf, 5, y - 2, 220, 18, VM_COLOR_BLUE, VM_COLOR_BLUE);
        }

        draw_text(10, y, main_menu[i], i == menu_index ? VM_COLOR_WHITE : VM_COLOR_BLACK);
    }
}

void gui_draw(void) {
    vm_graphic_fill_rect(buf, 0, 0, scr_w, scr_h, VM_COLOR_WHITE, VM_COLOR_WHITE);

    switch (current_screen) {
        case SCREEN_MAIN:
            draw_main_screen();
            break;

        case SCREEN_CREATE_WALLET:
            draw_text(10, 20, "Create Wallet", VM_COLOR_BLACK);
            break;

        case SCREEN_LOAD_PSBT:
            draw_text(10, 20, "Load PSBT", VM_COLOR_BLACK);
            break;

        case SCREEN_SIGN_PSBT:
            draw_text(10, 20, "Sign PSBT", VM_COLOR_BLACK);
            break;

        case SCREEN_SHOW_QR:
            draw_text(10, 20, "QR Screen", VM_COLOR_BLACK);
            break;

        case SCREEN_ABOUT:
            draw_text(10, 20, "BitcoinMRE v1.0", VM_COLOR_BLACK);
            break;
    }

    vm_graphic_flush_layer(&layer, 1);
}

void gui_handle_key(VMINT event, VMINT key)
{
    if (event != VM_KEY_EVENT_DOWN)
        return;

    if (current_screen == SCREEN_MAIN)
    {
        switch (key)
        {
            case VM_KEY_UP:

                if (menu_index > 0)
                    menu_index--;

                break;

            case VM_KEY_DOWN:

                if (menu_index < MENU_COUNT - 1)
                    menu_index++;

                break;

            case VM_KEY_OK:

                switch (menu_index)
                {
                    case 0:
                        current_screen = SCREEN_CREATE_WALLET;
                        break;

                    case 1:
                        current_screen = SCREEN_LOAD_PSBT;
                        break;

                    case 2:
                        current_screen = SCREEN_SIGN_PSBT;
                        break;

                    case 3:
                        current_screen = SCREEN_SHOW_QR;
                        break;

                    case 4:
                        current_screen = SCREEN_ABOUT;
                        break;

                    case 5:
                        vm_exit_app();
                        return;
                }

                break;
        }
    }
    else
    {
        if (key == VM_KEY_RIGHT_SOFTKEY)
        {
            current_screen = SCREEN_MAIN;
        }
    }

    gui_draw();
}

//void gui_init(void) {
//    scr_w = vm_graphic_get_screen_width();
//    scr_h = vm_graphic_get_screen_height();
//    layer = vm_graphic_create_layer(0, 0, scr_w, scr_h, -1);
//    buf = vm_graphic_get_layer_buffer(layer);
//    current_screen = SCREEN_MAIN;
//    menu_index = 0;
//    gui_draw();
//}

void gui_init(void) {
    scr_w = vm_graphic_get_screen_width();
    scr_h = vm_graphic_get_screen_height();

    layer = vm_graphic_create_layer(0, 0, scr_w, scr_h, -1);
    if (layer < 0)
        return;

    vm_graphic_active_layer(layer);
    vm_graphic_set_clip(0, 0, scr_w, scr_h);

    buf = vm_graphic_get_layer_buffer(layer);
    if (buf == NULL)
        return;

    current_screen = SCREEN_MAIN;
    menu_index = 0;
    gui_draw();
}
