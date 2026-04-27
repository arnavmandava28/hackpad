#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_MUTE, KC_MEDIA_PREV_TRACK, KC_MEDIA_NEXT_TRACK,
        KC_LCTL, KC_LSFT,             KC_ENT
    )
};

// Handle Rotary Encoder rotation
bool encoder_update_user(uint8_t index, bool clockwise) {
    if (index == 0) { // First encoder
        if (clockwise) {
            tap_code(KC_VOLU);
        } else {
            tap_code(KC_VOLD);
        }
    }
    return true;
}

// Handle OLED display
#ifdef OLED_ENABLE
bool oled_task_user(void) {
    oled_write_P(PSTR("Arnav Macropad\n"), false);
    oled_write_P(PSTR("RP2040 Active\n"), false);
    
    // Display current layer
    oled_write_P(PSTR("Layer: "), false);
    switch (get_highest_layer(layer_state)) {
        case 0:
            oled_write_P(PSTR("Default\n"), false);
            break;
        default:
            oled_write_P(PSTR("Custom\n"), false);
            break;
    }
    return false;
}
#endif
