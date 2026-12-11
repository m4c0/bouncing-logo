#include "g3d.h"

#include <math.h>

// #include "logo-common.shd.h"

// static g3d_buffer_t * g_buf_brd;
static g3d_pipeline_t * g_ppl;

int g3d_init(const g3d_init_t * t) {
  g_ppl = t->new_pipeline(t->ptr, "logo", 0, 0);
  if (!g_ppl) return 1;

  // g_buf = t->new_buffer(t->ptr, sizeof(glb_t));

  return 0;
}
void g3d_deinit(void) {
}

int g3d_frame(const g3d_frame_t * t) {
  // t->load_buffer(g_buf_brd, g_board, sizeof(brd_t) * 20 * 20);

  g3d_frame_render_t rnd = {
    .ptr       = t->ptr,
    .pipeline  = g_ppl,
    .buffers   = (g3d_buffer_t *[]) { 0 },
    .samplers  = (g3d_sampler_t *[]) { 0 },
    .textures  = (g3d_texture_t *[]) { 0 },
    .instances = 1,
  };
  t->render(&rnd);

  return 0;
}

void g3d_resize(unsigned sw, unsigned sh) {}

void g3d_mouse_move(int x, int y) {}
void g3d_mouse_down(int x, int y) {}
void g3d_mouse_up(int x, int y) {}
void g3d_mouse_cancel(int x, int y) {}

void g3d_key(g3d_key_t key, int down) {}

void g3d_scroll(float x, float y) {}

void g3d_zoom(float z) {}
