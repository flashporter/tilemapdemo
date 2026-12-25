/* Main.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Main_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)Sprite_contentBox,
	.DisplayObject_solidRect = (void *)Sprite_solidRect,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.DisplayObject_dropPictures = (void *)DisplayObject_dropPictures,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.DisplayObject_renderLayered = (void *)DisplayObjectContainer_renderLayered,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_addPoints = (void *)DisplayObjectContainer_addPoints,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObject_hitTestPoint,
	.DisplayObject_underChildren = (void *)DisplayObjectContainer_underChildren,
	.DisplayObject_mouseHitTest = (void *)DisplayObject_mouseHitTest,
	.DisplayObject_staticText = (void *)DisplayObject_staticText,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_contentDrawn = (void *)Sprite_contentDrawn,
	.DisplayObject_contentPolygons = (void *)Sprite_contentPolygons,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.DisplayObject_filterReach = (void *)DisplayObjectContainer_filterReach,
	.InteractiveObject_tabByItself = (void *)Sprite_tabByItself,
	.EventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef Main_gcRefs[] = {
	{(uint16_t)offsetof(Main, _listeners), 1},
	{(uint16_t)offsetof(Main, _dispatchTarget), 1},
	{(uint16_t)offsetof(Main, name), 0},
	{(uint16_t)offsetof(Main, _mask), 0},
	{(uint16_t)offsetof(Main, _maskOwner), 0},
	{(uint16_t)offsetof(Main, _parent), 0},
	{(uint16_t)offsetof(Main, loadedBy), 0},
	{(uint16_t)offsetof(Main, blendMode), 0},
	{(uint16_t)offsetof(Main, ownFilters), 0},
	{(uint16_t)offsetof(Main, scrollRect), 0},
	{(uint16_t)offsetof(Main, opaqueBackground), 1},
	{(uint16_t)offsetof(Main, accessibilityProperties), 1},
	{(uint16_t)offsetof(Main, scale9Grid), 0},
	{(uint16_t)offsetof(Main, _clipBd), 0},
	{(uint16_t)offsetof(Main, _filterBd), 0},
	{(uint16_t)offsetof(Main, _filterSrcBd), 0},
	{(uint16_t)offsetof(Main, _filterLocBd), 0},
	{(uint16_t)offsetof(Main, _cacheBd), 0},
	{(uint16_t)offsetof(Main, _ct), 0},
	{(uint16_t)offsetof(Main, _hitBox), 0},
	{(uint16_t)offsetof(Main, holder), 0},
	{(uint16_t)offsetof(Main, focusRect), 1},
	{(uint16_t)offsetof(Main, contextMenu), 1},
	{(uint16_t)offsetof(Main, accessibilityImplementation), 0},
	{(uint16_t)offsetof(Main, _children), 0},
	{(uint16_t)offsetof(Main, _outline), 0},
	{(uint16_t)offsetof(Main, _still), 0},
	{(uint16_t)offsetof(Main, hitArea), 0},
	{(uint16_t)offsetof(Main, _soundTransform), 0},
	{(uint16_t)offsetof(Main, _graphics), 0},
	{(uint16_t)offsetof(Main, _dropTarget), 0},
	{(uint16_t)offsetof(Main, _state), 0},
	{(uint16_t)offsetof(Main, _mouse), 0},
	{(uint16_t)offsetof(Main, _iState), 0},
	{(uint16_t)offsetof(Main, _requestedState), 0},
	{(uint16_t)offsetof(Main, _focus), 0},
	{(uint16_t)offsetof(Main, _soundTray), 0},
	{(uint16_t)offsetof(Main, _soundTrayBars), 0},
	{(uint16_t)offsetof(Main, _debugger), 0},
	{(uint16_t)offsetof(Main, _replay), 0},
	{(uint16_t)offsetof(Main, _replayCancelKeys), 0},
	{(uint16_t)offsetof(Main, _replayCallback), 1},
};
const As3Class Main_class = {
	"Main", &FlxGame_class, (void *(*)(void))Main_new,
	.gvt = &Main_gvt,
	.gcRefs = Main_gcRefs,
	.gcRefCount = 42,
};

Main *Main_new(void)
{
	if (!Main_inited)
		Main_static_init();
	Main *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Main_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	Main_ctor(self);
	return self;
}

void Main_ctor(Main *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 400, 300, &MenuState_class, 1, 20, 20, false));
}

bool Main_inited;
void Main_static_init(void)
{
	if (Main_inited)
		return;
	Main_inited = true;
	FlxGame_static_init();
}
