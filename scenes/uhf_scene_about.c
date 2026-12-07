#include "../uhf_app_i.h"

static void uhf_scene_about_widget_callback(GuiButtonType result, InputType type, void* ctx) {
    furi_assert(ctx);
    UHFApp* uhf_app = ctx;
    if(type == InputTypeShort) {
        view_dispatcher_send_custom_event(uhf_app->view_dispatcher, result);
    }
}

void uhf_scene_about_on_enter(void* ctx) {
    UHFApp* uhf_app = ctx;
    Widget* widget = uhf_app->widget;
    static const char* flipper_pins[] = {"13 TX", "14 RX", "GND", "5V"};
    static const char* module_pins[] = {"RXD", "TXD", "GND", "VCC"};

    widget_reset(widget);
    widget_add_string_element(
        widget, 64, 1, AlignCenter, AlignTop, FontKeyboard, "YRM100 wiring, power off");
    widget_add_rect_element(widget, 0, 12, 30, 38, 1, false);
    widget_add_rect_element(widget, 98, 12, 30, 38, 1, false);
    widget_add_string_element(
        widget, 15, 14, AlignCenter, AlignTop, FontKeyboard, "FLIPPER");
    widget_add_string_element(
        widget, 113, 14, AlignCenter, AlignTop, FontKeyboard, "MODULE");

    for(uint8_t i = 0; i < 4; i++) {
        uint8_t y = 15 + i * 9;
        widget_add_string_element(
            widget, 15, y, AlignCenter, AlignTop, FontKeyboard, flipper_pins[i]);
        widget_add_string_element(
            widget, 113, y, AlignCenter, AlignTop, FontKeyboard, module_pins[i]);
        widget_add_line_element(widget, 31, y + 7, 97, y + 7);
    }

    /* TX leaves the Flipper, RX enters it */
    widget_add_line_element(widget, 92, 20, 97, 23);
    widget_add_line_element(widget, 92, 26, 97, 23);
    widget_add_line_element(widget, 36, 29, 31, 32);
    widget_add_line_element(widget, 36, 35, 31, 32);

    widget_add_string_element(
        widget, 1, 50, AlignLeft, AlignTop, FontKeyboard, "9 3V3 -> EN 2");
    widget_add_string_element(
        widget, 1, 57, AlignLeft, AlignTop, FontKeyboard, "3V3 enables");
    widget_add_button_element(
        widget, GuiButtonTypeRight, "Details", uhf_scene_about_widget_callback, uhf_app);
    view_dispatcher_switch_to_view(uhf_app->view_dispatcher, UHFViewWidget);
}

bool uhf_scene_about_on_event(void* ctx, SceneManagerEvent event) {
    UHFApp* uhf_app = ctx;
    bool consumed = false;
    if(event.type == SceneManagerEventTypeCustom && event.event == GuiButtonTypeRight) {
        scene_manager_next_scene(uhf_app->scene_manager, UHFSceneAboutInfo);
        consumed = true;
    }
    return consumed;
}

void uhf_scene_about_on_exit(void* ctx) {
    UHFApp* uhf_app = ctx;
    widget_reset(uhf_app->widget);
    UNUSED(uhf_app);
}
