// params.h: the parameters of Vibe Mini, in one place.
//
// To add one: put a name in the enum and a line in kParams, in the same order. The screen
// grows a knob for it, the host and the Lab app show it as a control, and dsp_param() in
// dsp.cpp is called whenever it changes. A module can have up to 12.
#ifndef PARAMS_H
#define PARAMS_H

#include <stdint.h>

#include <resona/module.h>

// One name per parameter, in the order of kParams. Keep P_COUNT last.
enum Param : uint32_t {
    P_SPEED,
    P_INTENSITY,
    P_BIAS,
    P_LAMP_LAG,
    P_DEPTH,
    P_VOLUME,
    P_COUNT,
};

// name (12 characters at most), minimum, maximum, default, unit
const resona_param kParams[P_COUNT] = {
    {"SPEED", 0.3f, 12.0f, 4.05f, "Hz"},
    {"INTENSITY", 0.0f, 100.0f, 46.0f, "%"},
    {"BIAS", 0.0f, 100.0f, 29.0f, "%"},
    {"LAMP LAG", 0.5f, 2.0f, 1.09f, "x"},
    {"DEPTH", -6.0f, 3.0f, -2.5f, "dB"},
    {"VOLUME", -24.0f, 12.0f, -2.1f, "dB"},
};

// Where each knob sits on the box screen: index 0-11 = slot 1-12, four to a page (ui.cpp places them).
#define P_SLOTS 1
const uint8_t kSlot[P_COUNT] = {0, 1, 4, 5, 2, 3};

#endif
