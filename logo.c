#include "g3d.h"

#include <math.h>

#include "logo-common.shd.h"

#define LSZ 0.125
#define SPD (LSZ * 0.1)

static g3d_buffer_t * g_buf;
static g3d_pipeline_t * g_ppl;
static logo_t g_data;
static float2 g_delta;

int g3d_init(const g3d_init_t * t) {
  g_ppl = t->new_pipeline(t->ptr, "logo", 1, 0);
  if (!g_ppl) return 1;

  g_buf = t->new_buffer(t->ptr, sizeof(logo_t));

  g_data = (logo_t) {
    .pos  = { 0, 0 },
    .size = { LSZ, LSZ },
  };
  g_delta = (float2){ SPD, SPD };

  return 0;
}
void g3d_deinit(void) {
}

int g3d_frame(const g3d_frame_t * t) {
  g_data.pos.x += g_delta.x;
  if (g_data.pos.x > 1) g_delta.x = -SPD;
  if (g_data.pos.x < -1) g_delta.x = SPD;
  g_data.pos.y += g_delta.y;
  if (g_data.pos.y > 1) g_delta.y = -SPD;
  if (g_data.pos.y < -1) g_delta.y = SPD;

  t->load_buffer(g_buf, &g_data, sizeof(logo_t));

  g3d_frame_render_t rnd = {
    .ptr       = t->ptr,
    .pipeline  = g_ppl,
    .buffers   = (g3d_buffer_t *[]) { g_buf, 0 },
    .samplers  = (g3d_sampler_t *[]) { 0 },
    .textures  = (g3d_texture_t *[]) { 0 },
    .instances = 1,
  };
  t->render(&rnd);

  return 0;
}

void g3d_resize(unsigned sw, unsigned sh) {
  float aspect = (float)sh / (float)sw;
  g_delta.x = SPD * aspect * (g_delta.x > 0 ? 1 : -1);
  g_data.size.x = LSZ * aspect;
}

void g3d_mouse_move(int x, int y) {}
void g3d_mouse_down(int x, int y) {}
void g3d_mouse_up(int x, int y) {}
void g3d_mouse_cancel(int x, int y) {}

void g3d_key(g3d_key_t key, int down) {}

void g3d_scroll(float x, float y) {}

void g3d_zoom(float z) {}
