#ifdef RGB_MATRIX_KEYREACTIVE_ENABLED
RGB_MATRIX_EFFECT(white_reactive)
#endif
RGB_MATRIX_EFFECT(solid_off)

// Step 2.
// Define effects inside the `RGB_MATRIX_CUSTOM_EFFECT_IMPLS` ifdef block
#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

#ifdef RGB_MATRIX_KEYREACTIVE_ENABLED
// Pure white backlight at rest; pressed keys flash the current Hue and fade back to white.
static hsv_t white_reactive_math(hsv_t hsv, uint16_t offset) {
    if (offset > 255) offset = 255;
    hsv.s = 255 - offset;
    return hsv;
}

static bool white_reactive(effect_params_t* params) {
    return effect_runner_reactive(params, &white_reactive_math);
}
#endif

// Keeps every LED off except the Caps Lock indicator drawn in rgb_matrix_indicators_user().
static bool solid_off(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, 0, 0, 0);
    }
    return rgb_matrix_check_finished_leds(led_max);
}
#endif
