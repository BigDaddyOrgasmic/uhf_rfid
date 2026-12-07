#include "../uhf_app_i.h"

static void uhf_scene_about_info_widget_callback(GuiButtonType result, InputType type, void* ctx) {
    furi_assert(ctx);
    UHFApp* uhf_app = ctx;
    if(type == InputTypeShort) {
        view_dispatcher_send_custom_event(uhf_app->view_dispatcher, result);
    }
}

void uhf_scene_about_info_on_enter(void* ctx) {
    UHFApp* uhf_app = ctx;
    Widget* widget = uhf_app->widget;
    widget_reset(widget);
    widget_add_string_element(
        widget, 64, 1, AlignCenter, AlignTop, FontKeyboard, "[YRM100] UHF RFID, fork 1.0.1");
    widget_add_text_scroll_element(
        widget,
        0,
        12,
        128,
        38,
        "\e*Flipper        Module\n"
        "GPIO 13 TX  -> RXD\n"
        "GPIO 14 RX  <- TXD\n"
        "GND 8/11/18 -> GND\n"
        "pin 1  5V   -> VCC\n"
        "pin 9  3V3  -> 3V3 only\n"
        "               if it reads 0V\n"
        "No EN pad on the Flipper.\n"
        "Strap EN to VCC if the\n"
        "module has one.\n"
        "3V3 is not a second VCC.\n"
        "5V needs the USB cable in.\n\n"
        "DEFAULTS applied every start:\n"
        "115200, CN1, 12 dBm,\n"
        "antenna internal.\n"
        "CN1 keeps 920-925 MHz,\n"
        "inside the Thai band.\n"
        "12 dBm is enough in hand.\n"
        "20 dBm and 5V only to reach.\n\n"
        "No module found?\n"
        "1 check TX/RX crossover\n"
        "2 pin 1 to pin 8 = about 5V\n"
        "3 then the module VCC pads\n"
        "4 try baud 9600 or 19200");
    widget_add_button_element(
        widget, GuiButtonTypeLeft, "Wiring", uhf_scene_about_info_widget_callback, uhf_app);
    view_dispatcher_switch_to_view(uhf_app->view_dispatcher, UHFViewWidget);
}

bool uhf_scene_about_info_on_event(void* ctx, SceneManagerEvent event) {
    UHFApp* uhf_app = ctx;
    bool consumed = false;
    if(event.type == SceneManagerEventTypeCustom && event.event == GuiButtonTypeLeft) {
        consumed = scene_manager_previous_scene(uhf_app->scene_manager);
    }
    return consumed;
}

void uhf_scene_about_info_on_exit(void* ctx) {
    UHFApp* uhf_app = ctx;
    widget_reset(uhf_app->widget);
    UNUSED(uhf_app);
}
