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
        widget, 64, 1, AlignCenter, AlignTop, FontKeyboard, "[YRM100] UHF RFID, fork 1.0.2");
    widget_add_text_scroll_element(
        widget,
        0,
        12,
        128,
        38,
        "\e*Flipper        Module pad\n"
        "pin 1  5V   -> VCC  5 blue\n"
        "pin 8  GND  -> GND  1 red\n"
        "pin 9  3V3  -> EN   2 black\n"
        "pin 13 TX   -> RXD  3 yellow\n"
        "pin 14 RX   <- TXD  4 green\n"
        "EN must be over 1.5V.\n"
        "10k from EN to 3V3 is a\n"
        "safe pull-up.\n"
        "3V3 is not VCC. 5V powers.\n"
        "The app switches OTG on.\n"
        "5V can also come from an\n"
        "external USB supply, GND\n"
        "common. Never 5V on I/O.\n\n"
        "DEFAULTS applied every start:\n"
        "115200, CN1, 12 dBm,\n"
        "antenna internal.\n"
        "CN1 keeps 920-925 MHz,\n"
        "inside the Thai band.\n"
        "12 dBm is enough in hand.\n"
        "20 dBm and 5V only to reach.\n\n"
        "No module found?\n"
        "1 meter pads: GND 0V, VCC 5V,\n"
        "  EN over 1.5V\n"
        "2 TX 13 -> module RXD, and\n"
        "  RX 14 <- module TXD\n"
        "3 use the stock harness and\n"
        "  the PIN1->5 marking\n"
        "4 baud is auto-detected\n\n");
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
