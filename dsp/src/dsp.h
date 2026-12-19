// dsp.h: what your algorithm remembers, and the entry points main.cpp calls.
#ifndef DSP_H
#define DSP_H

#include <stdint.h>

#include "params.h"
#include "blocks/vibelfo.h"
#include "blocks/vibelamp.h"
#include "blocks/vibestage.h"
#include "blocks/vibemix.h"
namespace resona { namespace blocks {
template<class Base> struct LabMod_vibelamp : Base {
float labmod_intensity_depth = 100.0f; void set_labmod_intensity_depth(float v) { labmod_intensity_depth=v; }
float labmod_intensity_min = 0.0f; void set_labmod_intensity_min(float v) { labmod_intensity_min=v; }
float labmod_intensity_max = 100.0f; void set_labmod_intensity_max(float v) { labmod_intensity_max=v; }
float labmod_intensity_anchor = 0.0f; void set_labmod_intensity_anchor(float v) { labmod_intensity_anchor=v; }
float labmod_intensity_span = 100.0f; void set_labmod_intensity_span(float v) { labmod_intensity_span=v; }
float labmod_intensity_base = 70.0f;
void set_intensity(float v) { labmod_intensity_base=v; Base::set_intensity(v); }
unsigned labmod_intensity_tick=0;
void apply_labmod_intensity(float cv) { if ((labmod_intensity_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_intensity_anchor<0.5f ? 0.f : (labmod_intensity_anchor<1.5f ? 1.f : -1.f);
float v=labmod_intensity_base + (cv+offset)*labmod_intensity_span*0.5f*(labmod_intensity_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 100.0f ? 100.0f : v); Base::set_intensity(v); } }
float labmod_bias_depth = 100.0f; void set_labmod_bias_depth(float v) { labmod_bias_depth=v; }
float labmod_bias_min = 0.0f; void set_labmod_bias_min(float v) { labmod_bias_min=v; }
float labmod_bias_max = 100.0f; void set_labmod_bias_max(float v) { labmod_bias_max=v; }
float labmod_bias_anchor = 0.0f; void set_labmod_bias_anchor(float v) { labmod_bias_anchor=v; }
float labmod_bias_span = 100.0f; void set_labmod_bias_span(float v) { labmod_bias_span=v; }
float labmod_bias_base = 45.0f;
void set_bias(float v) { labmod_bias_base=v; Base::set_bias(v); }
unsigned labmod_bias_tick=0;
void apply_labmod_bias(float cv) { if ((labmod_bias_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_bias_anchor<0.5f ? 0.f : (labmod_bias_anchor<1.5f ? 1.f : -1.f);
float v=labmod_bias_base + (cv+offset)*labmod_bias_span*0.5f*(labmod_bias_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 100.0f ? 100.0f : v); Base::set_bias(v); } }
float labmod_lag_depth = 100.0f; void set_labmod_lag_depth(float v) { labmod_lag_depth=v; }
float labmod_lag_min = 0.5f; void set_labmod_lag_min(float v) { labmod_lag_min=v; }
float labmod_lag_max = 2.0f; void set_labmod_lag_max(float v) { labmod_lag_max=v; }
float labmod_lag_anchor = 0.0f; void set_labmod_lag_anchor(float v) { labmod_lag_anchor=v; }
float labmod_lag_span = 1.5f; void set_labmod_lag_span(float v) { labmod_lag_span=v; }
float labmod_lag_base = 1.0f;
void set_lag(float v) { labmod_lag_base=v; Base::set_lag(v); }
unsigned labmod_lag_tick=0;
void apply_labmod_lag(float cv) { if ((labmod_lag_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_lag_anchor<0.5f ? 0.f : (labmod_lag_anchor<1.5f ? 1.f : -1.f);
float v=labmod_lag_base + (cv+offset)*labmod_lag_span*0.5f*(labmod_lag_depth*0.01f);
v=v < 0.5f ? 0.5f : (v > 2.0f ? 2.0f : v); Base::set_lag(v); } }
void init() { Base::init(); labmod_intensity_tick=0;labmod_bias_tick=0;labmod_lag_tick=0; labmod_intensity_base=70.0f;labmod_bias_base=45.0f;labmod_lag_base=1.0f; } void reset() { Base::reset(); labmod_intensity_tick=0;labmod_bias_tick=0;labmod_lag_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_vibelfo : Base {
float labmod_speed_depth = 100.0f; void set_labmod_speed_depth(float v) { labmod_speed_depth=v; }
float labmod_speed_min = 0.3f; void set_labmod_speed_min(float v) { labmod_speed_min=v; }
float labmod_speed_max = 12.0f; void set_labmod_speed_max(float v) { labmod_speed_max=v; }
float labmod_speed_anchor = 0.0f; void set_labmod_speed_anchor(float v) { labmod_speed_anchor=v; }
float labmod_speed_span = 5.321928f; void set_labmod_speed_span(float v) { labmod_speed_span=v; }
float labmod_speed_base = 4.0f;
void set_speed(float v) { labmod_speed_base=v; Base::set_speed(v); }
unsigned labmod_speed_tick=0;
void apply_labmod_speed(float cv) { if ((labmod_speed_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_speed_anchor<0.5f ? 0.f : (labmod_speed_anchor<1.5f ? 1.f : -1.f);
float v=labmod_speed_base * resona_exp2f((cv+offset)*labmod_speed_span*0.5f*(labmod_speed_depth*0.01f));
v=v < 0.3f ? 0.3f : (v > 12.0f ? 12.0f : v); Base::set_speed(v); } }
float labmod_skew_depth = 100.0f; void set_labmod_skew_depth(float v) { labmod_skew_depth=v; }
float labmod_skew_min = 0.0f; void set_labmod_skew_min(float v) { labmod_skew_min=v; }
float labmod_skew_max = 30.0f; void set_labmod_skew_max(float v) { labmod_skew_max=v; }
float labmod_skew_anchor = 0.0f; void set_labmod_skew_anchor(float v) { labmod_skew_anchor=v; }
float labmod_skew_span = 30.0f; void set_labmod_skew_span(float v) { labmod_skew_span=v; }
float labmod_skew_base = 12.0f;
void set_skew(float v) { labmod_skew_base=v; Base::set_skew(v); }
unsigned labmod_skew_tick=0;
void apply_labmod_skew(float cv) { if ((labmod_skew_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_skew_anchor<0.5f ? 0.f : (labmod_skew_anchor<1.5f ? 1.f : -1.f);
float v=labmod_skew_base + (cv+offset)*labmod_skew_span*0.5f*(labmod_skew_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 30.0f ? 30.0f : v); Base::set_skew(v); } }
void init() { Base::init(); labmod_speed_tick=0;labmod_skew_tick=0; labmod_speed_base=4.0f;labmod_skew_base=12.0f; } void reset() { Base::reset(); labmod_speed_tick=0;labmod_skew_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_vibemix : Base {
float labmod_depth_depth = 100.0f; void set_labmod_depth_depth(float v) { labmod_depth_depth=v; }
float labmod_depth_min = -6.0f; void set_labmod_depth_min(float v) { labmod_depth_min=v; }
float labmod_depth_max = 3.0f; void set_labmod_depth_max(float v) { labmod_depth_max=v; }
float labmod_depth_anchor = 0.0f; void set_labmod_depth_anchor(float v) { labmod_depth_anchor=v; }
float labmod_depth_span = 9.0f; void set_labmod_depth_span(float v) { labmod_depth_span=v; }
float labmod_depth_base = 0.0f;
void set_depth(float v) { labmod_depth_base=v; Base::set_depth(v); }
unsigned labmod_depth_tick=0;
void apply_labmod_depth(float cv) { if ((labmod_depth_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_depth_anchor<0.5f ? 0.f : (labmod_depth_anchor<1.5f ? 1.f : -1.f);
float v=labmod_depth_base + (cv+offset)*labmod_depth_span*0.5f*(labmod_depth_depth*0.01f);
v=v < -6.0f ? -6.0f : (v > 3.0f ? 3.0f : v); Base::set_depth(v); } }
float labmod_volume_depth = 100.0f; void set_labmod_volume_depth(float v) { labmod_volume_depth=v; }
float labmod_volume_min = -24.0f; void set_labmod_volume_min(float v) { labmod_volume_min=v; }
float labmod_volume_max = 12.0f; void set_labmod_volume_max(float v) { labmod_volume_max=v; }
float labmod_volume_anchor = 0.0f; void set_labmod_volume_anchor(float v) { labmod_volume_anchor=v; }
float labmod_volume_span = 36.0f; void set_labmod_volume_span(float v) { labmod_volume_span=v; }
float labmod_volume_base = 0.0f;
void set_volume(float v) { labmod_volume_base=v; Base::set_volume(v); }
unsigned labmod_volume_tick=0;
void apply_labmod_volume(float cv) { if ((labmod_volume_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_volume_anchor<0.5f ? 0.f : (labmod_volume_anchor<1.5f ? 1.f : -1.f);
float v=labmod_volume_base + (cv+offset)*labmod_volume_span*0.5f*(labmod_volume_depth*0.01f);
v=v < -24.0f ? -24.0f : (v > 12.0f ? 12.0f : v); Base::set_volume(v); } }
void init() { Base::init(); labmod_depth_tick=0;labmod_volume_tick=0; labmod_depth_base=0.0f;labmod_volume_base=0.0f; } void reset() { Base::reset(); labmod_depth_tick=0;labmod_volume_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_vibestage : Base {
float labmod_cap_depth = 100.0f; void set_labmod_cap_depth(float v) { labmod_cap_depth=v; }
float labmod_cap_min = 0.1f; void set_labmod_cap_min(float v) { labmod_cap_min=v; }
float labmod_cap_max = 500.0f; void set_labmod_cap_max(float v) { labmod_cap_max=v; }
float labmod_cap_anchor = 0.0f; void set_labmod_cap_anchor(float v) { labmod_cap_anchor=v; }
float labmod_cap_span = 12.287712f; void set_labmod_cap_span(float v) { labmod_cap_span=v; }
float labmod_cap_base = 15.0f;
void set_cap(float v) { labmod_cap_base=v; Base::set_cap(v); }
unsigned labmod_cap_tick=0;
void apply_labmod_cap(float cv) { if ((labmod_cap_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_cap_anchor<0.5f ? 0.f : (labmod_cap_anchor<1.5f ? 1.f : -1.f);
float v=labmod_cap_base * resona_exp2f((cv+offset)*labmod_cap_span*0.5f*(labmod_cap_depth*0.01f));
v=v < 0.1f ? 0.1f : (v > 500.0f ? 500.0f : v); Base::set_cap(v); } }
float labmod_cdc_depth = 100.0f; void set_labmod_cdc_depth(float v) { labmod_cdc_depth=v; }
float labmod_cdc_min = 0.1f; void set_labmod_cdc_min(float v) { labmod_cdc_min=v; }
float labmod_cdc_max = 100.0f; void set_labmod_cdc_max(float v) { labmod_cdc_max=v; }
float labmod_cdc_anchor = 0.0f; void set_labmod_cdc_anchor(float v) { labmod_cdc_anchor=v; }
float labmod_cdc_span = 9.965784f; void set_labmod_cdc_span(float v) { labmod_cdc_span=v; }
float labmod_cdc_base = 1.0f;
void set_cdc(float v) { labmod_cdc_base=v; Base::set_cdc(v); }
unsigned labmod_cdc_tick=0;
void apply_labmod_cdc(float cv) { if ((labmod_cdc_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_cdc_anchor<0.5f ? 0.f : (labmod_cdc_anchor<1.5f ? 1.f : -1.f);
float v=labmod_cdc_base * resona_exp2f((cv+offset)*labmod_cdc_span*0.5f*(labmod_cdc_depth*0.01f));
v=v < 0.1f ? 0.1f : (v > 100.0f ? 100.0f : v); Base::set_cdc(v); } }
float labmod_rser_depth = 100.0f; void set_labmod_rser_depth(float v) { labmod_rser_depth=v; }
float labmod_rser_min = 0.0f; void set_labmod_rser_min(float v) { labmod_rser_min=v; }
float labmod_rser_max = 47.0f; void set_labmod_rser_max(float v) { labmod_rser_max=v; }
float labmod_rser_anchor = 0.0f; void set_labmod_rser_anchor(float v) { labmod_rser_anchor=v; }
float labmod_rser_span = 47.0f; void set_labmod_rser_span(float v) { labmod_rser_span=v; }
float labmod_rser_base = 4.7f;
void set_rser(float v) { labmod_rser_base=v; Base::set_rser(v); }
unsigned labmod_rser_tick=0;
void apply_labmod_rser(float cv) { if ((labmod_rser_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_rser_anchor<0.5f ? 0.f : (labmod_rser_anchor<1.5f ? 1.f : -1.f);
float v=labmod_rser_base + (cv+offset)*labmod_rser_span*0.5f*(labmod_rser_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 47.0f ? 47.0f : v); Base::set_rser(v); } }
float labmod_rbright_depth = 100.0f; void set_labmod_rbright_depth(float v) { labmod_rbright_depth=v; }
float labmod_rbright_min = 2.0f; void set_labmod_rbright_min(float v) { labmod_rbright_min=v; }
float labmod_rbright_max = 30.0f; void set_labmod_rbright_max(float v) { labmod_rbright_max=v; }
float labmod_rbright_anchor = 0.0f; void set_labmod_rbright_anchor(float v) { labmod_rbright_anchor=v; }
float labmod_rbright_span = 28.0f; void set_labmod_rbright_span(float v) { labmod_rbright_span=v; }
float labmod_rbright_base = 7.0f;
void set_rbright(float v) { labmod_rbright_base=v; Base::set_rbright(v); }
unsigned labmod_rbright_tick=0;
void apply_labmod_rbright(float cv) { if ((labmod_rbright_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_rbright_anchor<0.5f ? 0.f : (labmod_rbright_anchor<1.5f ? 1.f : -1.f);
float v=labmod_rbright_base + (cv+offset)*labmod_rbright_span*0.5f*(labmod_rbright_depth*0.01f);
v=v < 2.0f ? 2.0f : (v > 30.0f ? 30.0f : v); Base::set_rbright(v); } }
void init() { Base::init(); labmod_cap_tick=0;labmod_cdc_tick=0;labmod_rser_tick=0;labmod_rbright_tick=0; labmod_cap_base=15.0f;labmod_cdc_base=1.0f;labmod_rser_base=4.7f;labmod_rbright_base=7.0f; } void reset() { Base::reset(); labmod_cap_tick=0;labmod_cdc_tick=0;labmod_rser_tick=0;labmod_rbright_tick=0; }
};
}}

// Everything the algorithm keeps between calls lives here: one member per block. A block is a
// struct in blocks/; open its file to read or change it.
struct Dsp {
    resona::blocks::VibeLfo vibelfo1;   // VIBE LFO 1
    resona::blocks::VibeLamp vibelamp1;   // VIBE LAMP 1
    resona::blocks::VibeStage vibestage1;   // VIBE STAGE 1
    resona::blocks::VibeStage vibestage2;   // VIBE STAGE 2
    resona::blocks::VibeStage vibestage3;   // VIBE STAGE 3
    resona::blocks::VibeStage vibestage4;   // VIBE STAGE 4
    resona::blocks::VibeMix vibemix1;   // VIBE MIX 1
};

void dsp_init(Dsp &d);                                  // once, when the module loads
void dsp_reset(Dsp &d);                                 // clear the signal history, keep the settings
void dsp_param(Dsp &d, uint32_t index, float value);    // a parameter changed (also once at start)
void dsp_process(Dsp &d, const float *in, float *out, uint32_t frames);

#endif
