/*@block
 * kind      vibemix
 * title     Vibe Mix
 * short     VMIX
 * category  Level
 * legacy    no
 * summary   The Uni-Vibe's output in Chorus mode: the dry and phase-shifted signals mixed
 *           evenly (the moving notches), 0.82 x (dry + wet) as in the original's mixer
 *           relative to its Vibrato level. Depth trims the shifted signal's level: the
 *           notches are deepest where dry and shifted are equally loud, and the measured
 *           stage gains make the shifted signal about 3 dB hotter at high frequencies.
 *           Volume is the output level.
 *
 * in        dry audio
 * in        wet audio
 * out       out audio
 *
 * param     depth "Depth" DEPTH dB -6 3 0 expose set_depth
 * param     volume "Volume" VOL dB -24 12 0 expose set_volume
 *
 * type      VibeMix
 * state     8
 */
#ifndef RESONA_BLOCK_VIBEMIX_H
#define RESONA_BLOCK_VIBEMIX_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

struct VibeMix {
    /* From the original's output mixer: Chorus is dry and wet each through 100k into the 100k
     * volume pot, (dry + wet) / 3; its Vibrato was 0.407 x wet. Kept relative to that level:
     * 0.333 / 0.407 = 0.82. */
    static constexpr float kChorus = 0.82f;

    float gain;
    float wet;          /* Depth: the shifted signal's level */

    void init() { gain = 1.0f; wet = 1.0f; }
    void reset() {}
    void set_depth(float db) { wet = resona_db_to_lin(clampf(db, -6.0f, 3.0f)); }
    void set_volume(float db) { gain = resona_db_to_lin(clampf(db, -24.0f, 12.0f)); }

    float process(float dry, float wet) { return gain * kChorus * (dry + this->wet * wet); }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_VIBEMIX_H */
