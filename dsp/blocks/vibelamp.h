/*@block
 * kind      vibelamp
 * title     Vibe Lamp
 * short     LAMP
 * category  Modulation
 * legacy    no
 * summary   The incandescent bulb. The LFO drives it (Bias sets the resting glow, Intensity
 *           the swing; the driver cannot go below zero). A thermal model of the filament
 *           heats fast and cools slowly, so the light throbs instead of following a sine,
 *           and at high speeds the swing shrinks and rounds off. Lamp Lag scales the
 *           filament's thermal time (0.5x a quick bulb, 2x an old slow one). Output: light,
 *           0 (dark) to about 1 (full rated brightness).
 *
 * in        lfo cv
 * out       light cv
 *
 * param     intensity "Intensity" INT % 0 100 70 expose set_intensity
 * param     bias "Bias" BIAS % 0 100 45 expose set_bias
 * param     lag "Lamp lag" LAG x 0.5 2 1 expose set_lag
 *
 * type      VibeLamp
 * state     24
 */
#ifndef RESONA_BLOCK_VIBELAMP_H
#define RESONA_BLOCK_VIBELAMP_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

/* Normalised filament model (see dsp/docs/design/README.md, section 4.3, and
 * tools/control_path.py, which uses the same constants):
 *   r(th)  = (1 + A th) / (1 + A)          resistance rises with temperature
 *   P_in   = v^2 / r(th)                   so a cold filament draws more (fast heating)
 *   P_loss = C th + (1 - C) th^4           conduction plus radiation
 *   dth/dt = (P_in - P_loss) / tau
 *   light  = th^4 */
struct VibeLamp {
    static constexpr float kAlpha = 9.0f;          /* tungsten hot/cold resistance ratio - 1 */
    static constexpr float kCond = 0.3f;           /* share of loss by conduction */
    static constexpr float kTau = 0.030f;          /* thermal time constant, s, at Lamp lag 1x */
    static constexpr float kDriveMin = 0.10f;      /* Bias 0 % */
    static constexpr float kDriveMax = 0.45f;      /* Bias 100 % */
    static constexpr float kSwingMax = 0.50f;      /* Intensity 100 % */

    float th;       /* filament temperature, 0 (ambient) .. 1 (full rated drive) */
    float swing, bias, k;

    void init() { swing = 0.7f * kSwingMax; bias = kDriveMin + 0.45f * (kDriveMax - kDriveMin); k = 1.0f / (kTau * kRate); reset(); }
    /* Start warm at the resting glow, so the first cycle is like the rest. */
    void reset() { th = settle(bias); }
    void set_intensity(float percent) { swing = clampf(percent * 0.01f, 0.0f, 1.0f) * kSwingMax; }
    void set_bias(float percent) { bias = kDriveMin + clampf(percent * 0.01f, 0.0f, 1.0f) * (kDriveMax - kDriveMin); }
    void set_lag(float x) { k = 1.0f / (kTau * clampf(x, 0.5f, 2.0f) * kRate); }

    static float rate(float x, float v)
    {
        const float x2 = x * x;
        const float p_in = v * v * (1.0f + kAlpha) / (1.0f + kAlpha * x);
        const float p_out = kCond * x + (1.0f - kCond) * x2 * x2;
        return p_in - p_out;
    }
    /* The steady temperature for a constant drive: bisection, bounded. */
    static float settle(float v)
    {
        float lo = 0.0f, hi = 1.5f;
        for (int i = 0; i < 24; ++i) {
            const float mid = 0.5f * (lo + hi);
            if (rate(mid, v) > 0.0f) lo = mid; else hi = mid;
        }
        return 0.5f * (lo + hi);
    }

    float process(float lfo)
    {
        float v = bias + swing * clampf(lfo, -1.0f, 1.0f);
        v = v > 0.0f ? v : 0.0f;
        th = clampf(th + rate(th, v) * k, 0.0f, 1.5f);
        const float t2 = th * th;
        return t2 * t2;
    }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_VIBELAMP_H */
