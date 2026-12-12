#include "g3d.h"

#include <math.h>
#include <stdlib.h>

#include "logo-common.shd.h"

#define TXT_SZ 64

static g3d_buffer_t   * g_buf;
static g3d_pipeline_t * g_ppl;
static g3d_texture_t  * g_txt;
static g3d_sampler_t  * g_smp;
static logo_t g_data;
static float2 g_delta;

int g3d_init(const g3d_init_t * t) {
  g_ppl = t->new_pipeline(t->ptr, "logo", 1, 1);
  if (!g_ppl) return 1;

  g_buf = t->new_buffer(t->ptr, sizeof(logo_t));

  g_txt = t->new_texture(t->ptr, TXT_SZ, TXT_SZ);
  g_smp = t->new_sampler(t->ptr, 0);

  g_data = (logo_t) { 0 };
  g_delta = (float2) { 0 };

  return 0;
}
void g3d_deinit(void) {
}

int g3d_frame(const g3d_frame_t * t) {
  g_data.pos.x += g_delta.x;
  if (g_data.pos.x >  g_data.win_sz.x && g_delta.x > 0) g_delta.x = -g_delta.x;
  if (g_data.pos.x < -g_data.win_sz.x && g_delta.x < 0) g_delta.x = -g_delta.x;
  g_data.pos.y += g_delta.y;
  if (g_data.pos.y >  g_data.win_sz.y && g_delta.y > 0) g_delta.y = -g_delta.y;
  if (g_data.pos.y < -g_data.win_sz.y && g_delta.y < 0) g_delta.y = -g_delta.y;

  t->load_buffer(g_buf, &g_data, sizeof(logo_t));

  unsigned txt[TXT_SZ * TXT_SZ];
  for (int i = 0; i < TXT_SZ * TXT_SZ; i++) {
    txt[i] = rand() | 0xFF000000;
  }
  t->load_texture(g_txt, txt, TXT_SZ, TXT_SZ); 

  g3d_frame_render_t rnd = {
    .ptr       = t->ptr,
    .pipeline  = g_ppl,
    .buffers   = (g3d_buffer_t *[]) { g_buf, 0 },
    .samplers  = (g3d_sampler_t *[]) { g_smp, 0 },
    .textures  = (g3d_texture_t *[]) { g_txt, 0 },
    .instances = 1,
  };
  t->render(&rnd);

  return 0;
}

void g3d_resize(unsigned sw, unsigned sh) {
  g_data.win_sz = (float2) { sw, sh };
  g_data.size   = (float2) { sw / 10, sw / 10 };

  float spd = g_data.size.x * 0.1;
  g_delta.x = spd * (g_delta.x > 0 ? 1 : -1);
  g_delta.y = spd * (g_delta.y > 0 ? 1 : -1);
}

void g3d_mouse_move(int x, int y) {}
void g3d_mouse_down(int x, int y) {}
void g3d_mouse_up(int x, int y) {}
void g3d_mouse_cancel(int x, int y) {}

void g3d_key(g3d_key_t key, int down) {}

void g3d_scroll(float x, float y) {}

void g3d_zoom(float z) {}
