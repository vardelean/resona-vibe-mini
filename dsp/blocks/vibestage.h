/*@block
 * kind      vibestage
 * title     Vibe Stage
 * short     VST
 * category  Tone
 * legacy    no
 * summary   One Uni-Vibe phase stage: a photocell (LDR) that sees the lamp's light, and the
 *           original's transistor phase splitter. The cell responds fast when the light
 *           rises and slowly when it falls. Cell at full light is this stage's photocell
 *           resistance at full lamp brightness (the cells of an original differ: about
 *           12.7, 6.9, 7.7 and 6.2 kOhm at their brightest). Capacitor is the phasing capacitor (15 nF,
 *           220 nF, 470 pF, 4.7 nF in the original). The splitter's two legs have unequal
 *           gains (emitter 0.95, collector 1.1, as measured on an original); with the block
 *           capacitor they turn the ideal all-pass into a sweeping high shelf.
 *
 * in        in audio
 * in        light cv
 * out       out audio
 *
 * param     cap "Capacitor" CAP nF 0.1 500 15 hidden set_cap
 * param     cdc "Block capacitor" CDC uF 0.1 100 1 hidden set_cdc
 * param     rser "Series resistor" RSER kOhm 0 47 4.7 hidden set_rser
 * param     rbright "Cell at full light" RBRT kOhm 2 30 7 hidden set_rbright
 *
 * type      VibeStage
 * state     64
 */
#ifndef RESONA_BLOCK_VIBESTAGE_H
#define RESONA_BLOCK_VIBESTAGE_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

/* The stage, after Darabundit, Wedelich and Bischoff, "Digital Grey Box Model of the Uni-Vibe
 * Effects Pedal" (DAFx-19), eq. 9: with the collector leg (gain -beta, through Cp) and the
 * emitter leg (gain alpha, through C_DC and R' = LDR + R6) summed at the output,
 *
 *   H = (alpha + beta) * ke * LP(x) - beta * x,   LP = w0 / (w0 + s)
 *   ke = C_DC / (Cp + C_DC),  w0 = 1 / (R' * Cs),  Cs = Cp * C_DC / (Cp + C_DC)
 *
 * LP is a one-pole low-pass (topology-preserving, so its corner can move every sample). The LDR
 * and the corner run at control rate (every kEvery samples, 3 kHz); the low-pass gain is
 * interpolated per sample. The LDR is smoothed in the log domain: a CdS cell recovers by about
 * the same ratio per unit of time at any level. Constants match tools/control_path.py. */
struct VibeStage {
    static constexpr uint32_t kEvery = 16u;
    static constexpr float kRDark = 4.0e6f;            /* ohms in the dark */
    static constexpr float kRise = 0.004f;             /* s, light rising */
    static constexpr float kFall = 0.060f;             /* s, light falling */
    static constexpr float kAlpha = 0.95f;             /* emitter (non-inverting) leg gain */
    static constexpr float kBeta = 1.1f;               /* collector (inverting) leg gain */
    static constexpr float kStepRise = (float)kEvery / (kRate * kRise);   /* per control tick */
    static constexpr float kStepFall = (float)kEvery / (kRate * kFall);

    /* settings */
    float cp, cdc, rser;    /* farads, farads, ohms */
    float gbright;          /* siemens: the cell's conductance at light 1 (1 / R at full light) */
    /* derived from the settings */
    float cs, k_lp;         /* series capacitance; k_lp = (alpha + beta) ke */
    /* state */
    float lg;               /* ln of the LDR conductance */
    float gl, gl_step;      /* low-pass gain G = t / (1 + t) and its per-sample step */
    float s;                /* low-pass state */
    uint32_t tick;
    uint32_t primed;

    void init()
    {
        cp = 15e-9f; cdc = 1e-6f; rser = 4700.0f; gbright = 1.0f / 7000.0f;
        derive();
        reset();
    }
    void reset()
    {
        s = 0.0f; tick = 0u; primed = 0u;
        lg = resona_logf(1.0f / kRDark);
        gl = gain(lg); gl_step = 0.0f;
    }
    void set_cap(float nf) { cp = clampf(nf, 0.1f, 500.0f) * 1e-9f; derive(); }
    void set_cdc(float uf) { cdc = clampf(uf, 0.1f, 100.0f) * 1e-6f; derive(); }
    void set_rser(float kohm) { rser = clampf(kohm, 0.0f, 47.0f) * 1000.0f; }
    void set_rbright(float kohm) { gbright = 1.0f / (clampf(kohm, 2.0f, 30.0f) * 1000.0f); }

    void derive()
    {
        cs = cp * cdc / (cp + cdc);
        k_lp = (kAlpha + kBeta) * cdc / (cp + cdc);
    }

    /* The low-pass gain G = tan(w) / (1 + tan(w)) = sin w / (sin w + cos w), w = pi fc / rate,
     * fc = 1 / (2 pi R' Cs), R' = LDR + series resistor; fc from 1 Hz to 0.45 rate. */
    float gain(float ln_g) const
    {
        const float r = 1.0f / resona_expf(ln_g) + rser;
        const float fc = clampf(1.0f / (2.0f * RESONA_PI * r * cs), 1.0f, 0.45f * kRate);
        const float w = fc * (RESONA_PI / kRate);
        const float sn = resona_sinf(w), cn = resona_cosf(w);
        return sn / (sn + cn);
    }

    void control(float light)
    {
        /* gamma is 1: conductance proportional to light */
        const float l = light < 0.0f ? 0.0f : light;
        const float target = resona_logf(1.0f / kRDark + l * gbright);
        if (!primed) {
            /* first tick after reset: start where the light is */
            lg = target;
            gl = gain(lg);
            primed = 1u;
        } else {
            lg += (target - lg) * (target > lg ? kStepRise : kStepFall);
        }
        gl_step = (gain(lg) - gl) * (1.0f / (float)kEvery);
    }

    float process(float x, float light)
    {
        if (tick == 0u) control(light);
        tick = (tick + 1u) & (kEvery - 1u);
        gl += gl_step;
        /* one-pole low-pass, topology-preserving: v = G (x - s), lp = v + s, s' = lp + v */
        const float v = gl * (x - s);
        const float lp = v + s;
        s = flush(lp + v);
        /* H = (alpha + beta) ke LP - beta x */
        return k_lp * lp - kBeta * x;
    }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_VIBESTAGE_H */
