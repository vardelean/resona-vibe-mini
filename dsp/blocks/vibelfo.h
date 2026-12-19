/*@block
 * kind      vibelfo
 * title     Vibe LFO
 * short     VLFO
 * category  Source
 * legacy    no
 * summary   The Uni-Vibe's oscillator: one slightly lopsided sine, -1 to 1, that drives the
 *           lamp. Speed changes glide (about 80 ms) so turning the knob never clicks.
 *           Skew bends the sine the way the original phase-shift oscillator does.
 *
 * out       out cv
 *
 * param     speed "Speed" SPEED Hz 0.3 12 4 expose set_speed
 * param     skew "Skew" SKEW % 0 30 12 hidden set_skew
 *
 * type      VibeLfo
 * state     24
 */
#ifndef RESONA_BLOCK_VIBELFO_H
#define RESONA_BLOCK_VIBELFO_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

struct VibeLfo {
    float phase;    /* cycles, [0, 1) */
    float hz;       /* the speed now (glides towards target) */
    float target;   /* the speed set */
    float skew;     /* 0 .. 0.3: phase warp amount */

    void init() { target = 4.0f; skew = 0.12f; reset(); }
    void reset() { phase = 0.0f; hz = target; }
    void set_speed(float v) { target = clampf(v, 0.3f, 12.0f); }
    void set_skew(float percent) { skew = clampf(percent * 0.01f, 0.0f, 0.3f); }

    float process()
    {
        /* glide: one pole, about 80 ms */
        hz += (target - hz) * (1.0f / (0.08f * kRate));
        phase += hz * (1.0f / kRate);
        if (phase >= 1.0f) phase -= 1.0f;
        /* p + skew * sin(2 pi p) / (2 pi): monotonic for skew < 1, so it stays in [0, 1) */
        float p = phase + skew * (1.0f / (2.0f * RESONA_PI)) * -sin_unit(phase);
        if (p >= 1.0f) p -= 1.0f;
        if (p < 0.0f) p += 1.0f;
        return -sin_unit(p);   /* sin_unit returns -sin(2 pi p) */
    }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_VIBELFO_H */
