#ifndef VIEWBBC_BITMAP_FONT_H
#define VIEWBBC_BITMAP_FONT_H

#include <SDL3/SDL.h>

/* Bedstead 3.261 SAA5050-style 20-pixel bitmap font. */
#define VIEWBBC_BITMAP_FONT_WIDTH 12
#define VIEWBBC_BITMAP_FONT_HEIGHT 20

typedef enum {
    VIEWBBC_FONT_TELETEXT,
    VIEWBBC_FONT_BITMAP,
    VIEWBBC_FONT_BITMAP_SPACED,
    VIEWBBC_FONT_COUNT
} ViewBBCBitmapFont;

SDL_Texture *viewbbc_bitmap_font_create(SDL_Renderer *renderer, int smoothing);
bool viewbbc_bitmap_font_set_smoothing(SDL_Texture *font, int smoothing);
void viewbbc_bitmap_font_reset(SDL_Renderer *renderer, SDL_Texture **font, int smoothing);
void viewbbc_bitmap_font_draw(SDL_Renderer *renderer, SDL_Texture *font, ViewBBCBitmapFont face,
                              Uint32 ch, int reverse, const SDL_FRect *cell);

#endif
