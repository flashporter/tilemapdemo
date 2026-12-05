/* Tilemap Demo: a click on one of its buttons also puts a tile under the button (PlayState.update asks only for the mouse
   button). There it is hidden by the button.
   ADAPTATION: the buttons are on the lower screen (PortHooks.c), so that tile would be seen: it is not placed. */
#include "platform/flash/port_hooks.h"

static bool on_button(const FlxButton *b)
{
	return b != NULL && FlxG_mouse != NULL && FlxG_mouse->x >= b->x && FlxG_mouse->x < b->x + b->width &&
		FlxG_mouse->y >= b->y && FlxG_mouse->y < b->y + b->height;
}

/* as2c-base: 433f27f80d60 */
bool FlxTilemap_setTile(FlxTilemap *self, uint32_t X, uint32_t Y, uint32_t Tile, bool UpdateGraphics)
{
	PlayState *s = PORT_STATE(PlayState);
	if (s != NULL && self == s->collisionMap && (on_button(s->autoAltBtn) || on_button(s->resetBtn) || on_button(s->quitBtn))) {
		return false;
	}
	return FlxTilemap_setTile__base(self, X, Y, Tile, UpdateGraphics);
}
