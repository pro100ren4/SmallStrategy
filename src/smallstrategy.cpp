#include "smallstrategy.h"

#include <cmath>

#define M_PI 3.14159265358979323846 

void r_draw_pixel(FrameBuffer *fb, int x, int y, Color c) {
  if (x < 0 || x >= fb->width || y < 0 || y >= fb->height)
    return;

  fb->pixels[y * fb->width + x] = c.data;
}

void r_clear(FrameBuffer *fb, Color c) {
  for (int y = 0; y < fb->height; ++y) {
    for (int x = 0; x < fb->width; ++x) {
      r_draw_pixel(fb, x, y, c);
    }
  }
}

void r_draw_circle(FrameBuffer *fb, int cx, int cy, int radius, Color c) {
  const int radius_sq = radius * radius;

  for (int y = -radius; y <= radius; ++y) {
    for (int x = -radius; x <= radius; ++x) {
      if (x * x + y * y <= radius_sq) {
        r_draw_pixel(fb, cx + x, cy + y, c);
      }
    }
  }
}

void render_gradient(FrameBuffer *fb) {
  Color color = {};
  color.a = 255;
  for (int y = 0; y < fb->height; ++y) {
    for (int x = 0; x < fb->width; ++x) {
      color.b = (uint8_t)(x * 255 / fb->width);
      color.r = (uint8_t)(y * 255 / fb->height);
      color.g = 40;

      r_draw_pixel(fb, x, y, color);
    }
  }
}

void fill_sound_buffer(SoundBuffer *sb) {

  // FIXME: Отладить вывод звука
  Assert(sb && sb->data != NULL && sb->capacity > 0);
  Assert(sb->capacity > sb->count);
  
  static int sample_index = 0;
  int volume = 1000;  
  int frequency = 440;  

  for (int i = 0; i < sb->count; i += 2) {
    // TODO: Заполнить буфер звуком
   
    f32 sine_value = volume * sinf(2 * M_PI * frequency * (f32)sample_index / 48000.f);

    sb->data[i + 0] = (i16)sine_value;
    sb->data[i + 1] = (i16)sine_value;

    sample_index++;
  }

}


void game_update_and_render(FrameBuffer *fb, SoundBuffer *sb, u64 time) { 
  // Background gradient.
  render_gradient(fb);
  fill_sound_buffer(sb);

}
