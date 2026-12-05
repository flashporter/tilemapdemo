/* Tilemap Demo: the lower screen and the 3D depth.
   The upper screen shows the level alone, 1:1, around the player; the lower one is the drawing board: the whole level to draw
   on with the stylus, draw / erase (the original: Shift-click) and the three buttons.
   ADAPTATION: Flash has no second screen and no stereo picture. */
#include "platform/flash/port_hooks.h"

enum { CELL = 10, TILE = 16 };

/* the tile map is a wall behind the screen, the player walks in front of it */
/* as2c-base: fde51fde833c */
bool PortHooks_layer(void *object, float *depth)
{
	PlayState *s = PORT_STATE(PlayState);
	if (s == NULL) { /* the title screen: "click to test" is the lower screen's button */
		return !as3_is(object, &FlxText_class) || FlxText_get_size(object) >= 32;
	}
	if (as3_is(object, &FlxButton_class) || object == (void *)s->helperTxt) {
		return false;
	}
	if (as3_is(object, &FlxTilemap_class)) {
		*depth = 0.5f;
	} else if (object == (void *)s->player) {
		*depth = 0.3f;
	}
	return true;
}

/* the level as a picture of its own tiles, drawn again when one has changed; a faint grid to draw by */
static BitmapData *level(FlxTilemap *map)
{
	static BitmapData *pic, *full;
	static uint32_t was;
	uint32_t w = map->widthInTiles, h = map->heightInTiles, sum = w;
	for (uint32_t i = 0; i < w * h; i++) {
		sum = sum * 31 + FlxTilemap_getTile(map, i % w, i / w);
	}
	if (pic != NULL && sum == was) {
		return pic;
	}
	was = sum;
	if (pic == NULL) {
		pic = BitmapData_new((int)w * CELL, (int)h * CELL, false, 0xFF000000u);
		full = BitmapData_new((int)w * TILE, (int)h * TILE, false, 0xFF000000u);
	}
	BitmapData_fillRect(full, Rectangle_new(0, 0, full->width, full->height), 0xFF000000u);
	for (uint32_t y = 0; y < h; y++) {
		for (uint32_t x = 0; x < w; x++) {
			uint32_t tile = FlxTilemap_getTile(map, x, y);
			if (tile > 0 && map->_tiles != NULL) {
				int cols = map->_tiles->width / TILE, n = (int)tile - (int)map->_startingIndex;
				BitmapData_copyPixels(full, map->_tiles, Rectangle_new(n % cols * TILE, n / cols * TILE, TILE, TILE),
					Point_new(x * TILE, y * TILE), false);
			} else {
				BitmapData_fillRect(full, Rectangle_new(x * TILE + TILE / 2 - 1, y * TILE + TILE / 2 - 1, 2, 2), 0xFF4A4A4Au);
			}
		}
	}
	Matrix m = {(Number)CELL / TILE, 0, 0, (Number)CELL / TILE, 0, 0};
	BitmapData_draw(pic, full, &m, NULL, NULL, NULL, true);
	return pic;
}

/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	static bool erase;
	PlayState *s = PORT_STATE(PlayState);
	if (s == NULL || s->collisionMap == NULL || s->player == NULL) {
		erase = false;
		PortHooks_start(dst, "Tilemap Demo", "D-Pad: move and jump\nDraw on the map with the stylus.\nHold L: erase");
		return true;
	}
	PortHooks_rect(dst, 0, 0, 320, 240, 0xFF000000u);
	const int x0 = 5, y0 = 5;
	BitmapData *pic = level(s->collisionMap);
	int h = pic->height;
	PortHooks_rect(dst, x0 - 2, y0 - 2, pic->width + 4, h + 4, 0xFF747474u);
	BitmapData_copyPixels(dst, pic, Rectangle_new(0, 0, pic->width, h), Point_new(x0, y0), false);
	const Number k = (Number)CELL / TILE;
	PortHooks_rect(dst, x0 + (int)(s->player->x * k), y0 + (int)(s->player->y * k), 9, 9, 0xFFFFFFFFu);
	PortHooks_touchStage(x0, y0, pic->width, h, 0, 0, pic->width / k, h / k);
	const int bx = 262, bw = 54;
	PortHooks_text(dst, bx, 4, bw, "TILES", 8, 0xFFFFFFFFu, "center", NULL);
	PortHooks_button(dst, bx, 18, bw, 46, FlxText_get_text(s->autoAltBtn->label), NULL, false);
	PortHooks_button(dst, bx, 72, bw, 46, "Reset", NULL, false);
	PortHooks_button(dst, bx, 126, bw, 46, "Quit", NULL, false);
	if (PortHooks_button(dst, 5, 184, 122, 48, "#draw", "Draw", !erase)) {
		erase = false;
	}
	if (PortHooks_button(dst, 133, 184, 122, 48, "#erase", "Erase", erase)) {
		erase = true;
	}
	if (erase) {
		PortHooks_key(16); /* SHIFT */
	}
	PortHooks_text(dst, bx - 4, 198, bw + 10, "D-Pad:\nmove, jump", 8, 0xFFFFFFFFu, "center", NULL);
	return true;
}
