#include "smallstrategy.h"

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846 
#endif


void framebuffer_draw_pixel(FrameBuffer *fb, int x, int y, Color c) {
  if (x < 0 || x >= fb->width || y < 0 || y >= fb->height)
    return;

  fb->pixels[y * fb->width + x] = c.data;
}

void framebuffer_draw_pixel(FrameBuffer *fb, int x, int y, u32 color) {
  if (x < 0 || x >= fb->width || y < 0 || y >= fb->height)
    return;

  fb->pixels[y * fb->width + x] = color;
}

void framebuffer_draw_rectangle(FrameBuffer *fb, int x0, int y0, int x1, int y1, Color c) {
  if (x0 < 0) x0 = 0;
  if (y0 < 0) y0 = 0;
  if (x1 >= fb->width) x1 = fb->width;
  if (y1 >= fb->height) y1 = fb->height;


  for (int y = y0; y < y1; y++) {
    for (int x = x0; x < x1; x++) {
      framebuffer_draw_pixel(fb, x, y, c);
    }
  }
}

void framebuffer_clear(FrameBuffer *fb, Color c) {
  for (int y = 0; y < fb->height; ++y) {
    for (int x = 0; x < fb->width; ++x) {
      framebuffer_draw_pixel(fb, x, y, c);
    }
  }
}

void framebuffer_draw_circle(FrameBuffer *fb, int cx, int cy, int radius, Color c) {
  const int radius_sq = radius * radius;

  for (int y = -radius; y <= radius; ++y) {
    for (int x = -radius; x <= radius; ++x) {
      if (x * x + y * y <= radius_sq) {
        framebuffer_draw_pixel(fb, cx + x, cy + y, c);
      }
    }
  }
}

void render_gradient(FrameBuffer *fb) {
  Color color = {};
  color.a = 255;

  for (int y = 0; y < fb->height; ++y) {
    for (int x = 0; x < fb->width; ++x) {
      color.r = (uint8_t)(y * 255 / fb->height);
      color.g = 80; 
      color.b = (uint8_t)(x * 255 / fb->width);

      framebuffer_draw_pixel(fb, x, y, color);
    }
  }
}

void fill_sound_buffer(GameSoundBuffer *sb) {

  Assert(sb && sb->data != NULL && sb->capacity > 0);
  Assert(sb->capacity > sb->count);
  
  static int sample_index = 0;
  // int volume = 1000;  
  // int frequency = 440;  

  for (int i = 0; i < sb->count; i += 1) {
    // NOTE: Пока мы не используем звук, т.к. он нуждается в значительной
    // доработке синхронизации звука...
#if 0
    f32 sine_value = volume * sinf(2 * M_PI * frequency * (f32)sample_index / 48000.f);
    sb->data[i + 0] = sine_value;
    sb->data[i + 1] = sine_value;
    sample_index++;
#endif
  }

}

void game_update_and_render(GameMemory *mem,
                            GameInput *input,
                            FrameBuffer *fb,
                            GameSoundBuffer *sb,
                            u64 time)
{

  render_gradient(fb);

  Color rect_color = {};
  rect_color.data = 0xFFFF0000;


  if (input->lmb.pressed) { 
    rect_color.data = 0xFF00FFFF;
    framebuffer_draw_rectangle(fb, 10, 10, 20, 20, rect_color);
  }
  if (input->rmb.pressed) { 
    rect_color.data = 0xFFFFFF00;
    framebuffer_draw_rectangle(fb, 25, 10, 35, 20, rect_color);
  }
  if (input->mmb.pressed) { 
    rect_color.data = 0xFFFFFFFF;
    framebuffer_draw_rectangle(fb, 30, 10, 40, 20, rect_color);
  }

  if (input->up.pressed) { 
    rect_color.data = 0xFFFFFFFF;
    framebuffer_draw_rectangle(fb, 10, 30, 20, 40, rect_color);
  }
  if (input->down.pressed) { 
    rect_color.data = 0xFFFFFFFF;
    framebuffer_draw_rectangle(fb, 30, 30, 40, 40, rect_color);
  }
  if (input->left.pressed) { 
    rect_color.data = 0xFFFFFFFF;
    framebuffer_draw_rectangle(fb, 50, 30, 60, 40, rect_color);
  }
  if (input->right.pressed) { 
    rect_color.data = 0xFFFFFFFF;
    framebuffer_draw_rectangle(fb, 70, 30, 80, 40, rect_color);
  }

  int tilemap[9][17] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1},
  }


  for (int tile_y = 0; tile_y < 9; tile_y++) { 
    for (int tile_x = 0; tile_x < 9; tile_x++) { 
      if (tilemap[tile_y][tile_x]) { 
      } else {
      }
    }
  }

  fill_sound_buffer(sb);
}
