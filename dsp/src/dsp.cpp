// dsp.cpp: the algorithm of Vibe Mini, built from blocks.
//
// dsp_process() runs the blocks in signal order: each `const float x_out = d.x.process(...)`
// is one block, and its inputs are the values computed above it. Change a call, add your
// own maths between them, or write a new block in blocks/. No malloc, no new, no C library
// math (use <resona/math.h>), and no waiting.
#include "dsp.h"

#include <resona/math.h>

void dsp_init(Dsp &d)
{
    d.vibelfo1.init();
    d.vibelfo1.set_skew(12.0f);  // skew (fixed)
    d.vibelamp1.init();
    d.vibestage1.init();
    d.vibestage1.set_cap(15.0f);  // capacitor (fixed)
    d.vibestage1.set_cdc(1.0f);  // block capacitor (fixed)
    d.vibestage1.set_rser(4.7f);  // series resistor (fixed)
    d.vibestage1.set_rbright(10.6f);  // cell at full light (fixed)
    d.vibestage2.init();
    d.vibestage2.set_cap(220.0f);  // capacitor (fixed)
    d.vibestage2.set_cdc(1.0f);  // block capacitor (fixed)
    d.vibestage2.set_rser(4.7f);  // series resistor (fixed)
    d.vibestage2.set_rbright(5.74f);  // cell at full light (fixed)
    d.vibestage3.init();
    d.vibestage3.set_cap(0.47f);  // capacitor (fixed)
    d.vibestage3.set_cdc(1.0f);  // block capacitor (fixed)
    d.vibestage3.set_rser(4.7f);  // series resistor (fixed)
    d.vibestage3.set_rbright(6.43f);  // cell at full light (fixed)
    d.vibestage4.init();
    d.vibestage4.set_cap(4.7f);  // capacitor (fixed)
    d.vibestage4.set_cdc(1.0f);  // block capacitor (fixed)
    d.vibestage4.set_rser(4.7f);  // series resistor (fixed)
    d.vibestage4.set_rbright(5.2f);  // cell at full light (fixed)
    d.vibemix1.init();
}

void dsp_reset(Dsp &d)
{
    d.vibelfo1.reset();
    d.vibelamp1.reset();
    d.vibestage1.reset();
    d.vibestage2.reset();
    d.vibestage3.reset();
    d.vibestage4.reset();
    d.vibemix1.reset();
}

void dsp_param(Dsp &d, uint32_t index, float value)
{
    switch (index) {
    case P_SPEED:
        d.vibelfo1.set_speed(value);
        break;
    case P_INTENSITY:
        d.vibelamp1.set_intensity(value);
        break;
    case P_BIAS:
        d.vibelamp1.set_bias(value);
        break;
    case P_LAMP_LAG:
        d.vibelamp1.set_lag(value);
        break;
    case P_DEPTH:
        d.vibemix1.set_depth(value);
        break;
    case P_VOLUME:
        d.vibemix1.set_volume(value);
        break;
    default:
        (void)d;
        (void)value;
        break;
    }
}

void dsp_process(Dsp &d, const float *in, float *out, uint32_t frames)
{
    for (uint32_t i = 0; i < frames; ++i) {
        const float input_out = in[i];  // Input
        const float vibelfo1_out = d.vibelfo1.process();  // Vibe LFO
        const float vibelamp1_light = d.vibelamp1.process(vibelfo1_out);  // Vibe Lamp
        const float vibestage1_out = d.vibestage1.process(input_out, vibelamp1_light);  // Vibe Stage
        const float vibestage2_out = d.vibestage2.process(vibestage1_out, vibelamp1_light);  // Vibe Stage
        const float vibestage3_out = d.vibestage3.process(vibestage2_out, vibelamp1_light);  // Vibe Stage
        const float vibestage4_out = d.vibestage4.process(vibestage3_out, vibelamp1_light);  // Vibe Stage
        const float vibemix1_out = d.vibemix1.process(input_out, vibestage4_out);  // Vibe Mix
        out[i] = vibemix1_out;  // Output
    }
}
