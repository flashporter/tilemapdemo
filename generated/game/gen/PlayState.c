/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

typedef struct PlayState_create_env PlayState_create_env;
struct PlayState_create_env {
	void *up;
	PlayState *self;
};
static void PlayState_fn1(PlayState_create_env *_penv);
static Any PlayState_fn1_thunk(void *_penv, int argc, const Any *argv);
static void PlayState_fn2(PlayState_create_env *_penv);
static Any PlayState_fn2_thunk(void *_penv, int argc, const Any *argv);
typedef struct PlayState_fn3_env PlayState_fn3_env;
struct PlayState_fn3_env {
	PlayState_create_env *up;
	PlayState *self;
};
static void PlayState_fn4(PlayState_fn3_env *_penv);
static Any PlayState_fn4_thunk(void *_penv, int argc, const Any *argv);
static void PlayState_fn3(PlayState_create_env *_penv);
static Any PlayState_fn3_thunk(void *_penv, int argc, const Any *argv);

const char PlayState_auto_tiles[] = "auto_tiles.png";
const char PlayState_alt_tiles[] = "alt_tiles.png";
const char PlayState_empty_tiles[] = "empty_tiles.png";
const char PlayState_default_auto[] = "default_auto.txt";
const char PlayState_default_alt[] = "default_alt.txt";
const char PlayState_default_empty[] = "default_empty.txt";
const char PlayState_ImgSpaceman[] = "spaceman.png";
static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)PlayState_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, collisionMap), 0},
	{(uint16_t)offsetof(PlayState, highlightBox), 0},
	{(uint16_t)offsetof(PlayState, player), 0},
	{(uint16_t)offsetof(PlayState, autoAltBtn), 0},
	{(uint16_t)offsetof(PlayState, resetBtn), 0},
	{(uint16_t)offsetof(PlayState, quitBtn), 0},
	{(uint16_t)offsetof(PlayState, helperTxt), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, (void *(*)(void))PlayState_new,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 10,
};

PlayState *PlayState_new(void)
{
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	self->TILE_WIDTH = 16;
	self->TILE_HEIGHT = 16;
	PlayState_ctor(self);
	return self;
}

void PlayState_ctor(PlayState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState_create(PlayState *self)
{
	const char *_t1;
	Number _t2;
	Number _t3;
	AS3_SELF(self);
	PlayState_create_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	FlxG_set_framerate(50);
	FlxG_set_flashFramerate(50);
	/* Creates a new tilemap with no arguments */
	AS3_STORE_FIELD(FlxTilemap *, self, self->collisionMap, FlxTilemap_new());
	/*
	 * FlxTilemaps are created using strings of comma seperated values (csv)
	 * This string ends up looking something like this:
	 *
	 * 0,0,0,0,0,0,0,0,0,0,
	 * 0,0,0,0,0,0,0,0,0,0,
	 * 0,0,0,0,0,0,1,1,1,0,
	 * 0,0,1,1,1,0,0,0,0,0,
	 * ...
	 *
	 * Each '0' stands for an empty tile, and each '1' stands for
	 * a solid tile
	 *
	 * When using the auto map generation, the '1's are converted into the corresponding frame
	 * in the tileset.
	 */
	/* Initializes the map using the generated string, the tile images, and the tile size */
	_t1 = as3_obj_str(Embed_bytes(PlayState_default_auto)), FlxTilemap_loadMap((FlxTilemap *)self->collisionMap, _t1, PlayState_auto_tiles, self->TILE_WIDTH, self->TILE_HEIGHT, FlxTilemap_AUTO, 0, 1, 1);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->collisionMap);
	AS3_STORE_FIELD(FlxObject *, self, self->highlightBox, FlxObject_new(0, 0, (Number)(self->TILE_WIDTH), (Number)(self->TILE_HEIGHT)));
	PlayState_setupPlayer((PlayState *)self);
	/* When switching between modes here, the map is reloaded with it's own data, so the positions of tiles are kept the same */
	/* Notice that different tilesets are used when the auto mode is switched */
	AS3_STORE_FIELD(FlxButton *, self, self->autoAltBtn, FlxButton_new(4, (Number)(((int64_t)FlxG_height - 24)), "AUTO", any_fn4(_env, (void *)PlayState_fn1, PlayState_fn1_thunk, 0)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->autoAltBtn);
	AS3_STORE_FIELD(FlxButton *, self, self->resetBtn, FlxButton_new((8 + AS3_NN(FlxButton *, self->autoAltBtn)->width), (Number)(((int64_t)FlxG_height - 24)), "Reset", any_fn4(_env, (void *)PlayState_fn2, PlayState_fn2_thunk, 0)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->resetBtn);
	AS3_STORE_FIELD(FlxButton *, self, self->quitBtn, FlxButton_new(((FlxG_width - AS3_NN(FlxButton *, self->resetBtn)->width) - 4), (Number)(((int64_t)FlxG_height - 24)), "Quit", any_fn4(_env, (void *)PlayState_fn3, PlayState_fn3_thunk, 0)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->quitBtn);
	AS3_STORE_FIELD(FlxText *, self, self->helperTxt, (_t2 = (12 + (AS3_NN(FlxButton *, self->autoAltBtn)->width * 2)), _t3 = (Number)(((int64_t)FlxG_height - 30)), FlxText_new(_t2, _t3, 150, NativeText_lang("PlayState.create#7", "Click to place tiles\nShift-Click to remove tiles\nArrow keys to move"), true)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->helperTxt);
}

void PlayState_update(PlayState *self)
{
	FlxObject *_t1;
	FlxObject *_t2;
	AS3_SELF(self);
	/* Tilemaps can be collided just like any other FlxObject, and flixel */
	/* automatically collides each individual tile with the object. */
	FlxG_collide((FlxBasic *)self->player, (FlxBasic *)self->collisionMap, any_obj(NULL));
	_t1 = self->highlightBox, AS3_NN(FlxObject *, _t1)->x = (as3_floor(((Number)(AS3_NN(Mouse *, FlxG_mouse)->x) / self->TILE_WIDTH)) * self->TILE_WIDTH);
	_t2 = self->highlightBox, AS3_NN(FlxObject *, _t2)->y = (as3_floor(((Number)(AS3_NN(Mouse *, FlxG_mouse)->y) / self->TILE_HEIGHT)) * self->TILE_HEIGHT);
	if (Mouse_pressed((Mouse *)FlxG_mouse)) {
		/* FlxTilemaps can be manually edited at runtime as well. */
		/* Setting a tile to 0 removes it, and setting it to anything else will place a tile. */
		/* If auto map is on, the map will automatically update all surrounding tiles. */
		FlxTilemap_setTile((FlxTilemap *)self->collisionMap, AS3_UINT(((Number)(AS3_NN(Mouse *, FlxG_mouse)->x) / self->TILE_WIDTH)), AS3_UINT(((Number)(AS3_NN(Mouse *, FlxG_mouse)->y) / self->TILE_HEIGHT)), AS3_UINT((AS3_NN(Keyboard *, FlxG_keys)->SHIFT ? 0 : 1)), true);
	}
	PlayState_updatePlayer((PlayState *)self);
	SUPER(FlxGroup_update((FlxGroup *)self));
}

void PlayState_draw(PlayState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_draw((FlxGroup *)self));
	V_FlxBasic_drawDebug(self->highlightBox, NULL);
}

void PlayState_setupPlayer(PlayState *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(FlxSprite *, self, self->player, FlxSprite_new(64, 220, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self->player, PlayState_ImgSpaceman, true, true, 16, 0, false);
	/* bounding box tweaks */
	AS3_NN(FlxSprite *, self->player)->width = 14;
	AS3_NN(FlxSprite *, self->player)->height = 14;
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->offset)->x = 1;
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->offset)->y = 1;
	/* basic player physics */
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->drag)->x = 640;
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->acceleration)->y = 420;
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->maxVelocity)->x = 80;
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->maxVelocity)->y = 200;
	/* animations */
	FlxSprite_addAnimation((FlxSprite *)self->player, "idle", LIST(any_num(0)), 0, true);
	FlxSprite_addAnimation((FlxSprite *)self->player, "run", LIST(any_num(1), any_num(2), any_num(3), any_num(0)), 12, true);
	FlxSprite_addAnimation((FlxSprite *)self->player, "jump", LIST(any_num(4)), 0, true);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->player);
}

void PlayState_updatePlayer(PlayState *self)
{
	AS3_SELF(self);
	PlayState_wrap((PlayState *)self, (FlxObject *)self->player);
	/* MOVEMENT */
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->acceleration)->x = 0;
	if (AS3_NN(Keyboard *, FlxG_keys)->LEFT) {
		FlxSprite_set_facing(self->player, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT)));
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->acceleration)->x -= AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->drag)->x;
	} else if (AS3_NN(Keyboard *, FlxG_keys)->RIGHT) {
		FlxSprite_set_facing(self->player, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)));
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->acceleration)->x += AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->drag)->x;
	}
	if (Input_justPressed((Input *)FlxG_keys, "UP") && (AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->velocity)->y == 0)) {
		AS3_NN(FlxSprite *, self->player)->y -= 1;
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->velocity)->y = (-200);
	}
	/* ANIMATION */
	if (AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->velocity)->y != 0) {
		FlxSprite_play((FlxSprite *)self->player, "jump", false);
	} else if (AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->player)->velocity)->x == 0) {
		FlxSprite_play((FlxSprite *)self->player, "idle", false);
	} else {
		FlxSprite_play((FlxSprite *)self->player, "run", false);
	}
}

void PlayState_wrap(PlayState *self, FlxObject *obj)
{
	AS3_SELF(self);
	AS3_NN(FlxObject *, obj)->x = (as3_mod((((AS3_NN(FlxObject *, obj)->x + ((Number)(AS3_NN(FlxObject *, obj)->width) / 2)) + FlxG_width)), FlxG_width) - ((Number)(AS3_NN(FlxObject *, obj)->width) / 2));
	AS3_NN(FlxObject *, obj)->y = (as3_mod(((AS3_NN(FlxObject *, obj)->y + ((Number)(AS3_NN(FlxObject *, obj)->height) / 2))), FlxG_height) - ((Number)(AS3_NN(FlxObject *, obj)->height) / 2));
}

void PlayState_static_init(void)
{
}

static void PlayState_fn1(PlayState_create_env *_penv)
{
	(void)_penv;
	int _s1;
	uint32_t _t2;
	As3List *_t3;
	const char *_t4;
	As3List *_t5;
	const char *_t6;
	As3List *_t7;
	const char *_t8;
	PlayState *self = _penv->self;
	(void)self;
	_t2 = AS3_NN(FlxTilemap *, self->collisionMap)->auto_;
	_s1 = (_t2 == FlxTilemap_AUTO) ? 0 : (_t2 == FlxTilemap_ALT) ? 1 : (_t2 == FlxTilemap_OFF) ? 2 : -1;
	switch (_s1) {
	case 0:
		_t4 = (_t3 = FlxTilemap_getData((FlxTilemap *)self->collisionMap, true), ((FlxTilemap_inited ? (void)0 : FlxTilemap_static_init()), FlxTilemap_arrayToCSV(_t3, (int32_t)(AS3_NN(FlxTilemap *, self->collisionMap)->widthInTiles), false))), FlxTilemap_loadMap((FlxTilemap *)self->collisionMap, _t4, PlayState_alt_tiles, self->TILE_WIDTH, self->TILE_HEIGHT, FlxTilemap_ALT, 0, 1, 1);
		FlxText_set_text(AS3_NN(FlxButton *, self->autoAltBtn)->label, "ALT");
		break;
	case 1:
		_t6 = (_t5 = FlxTilemap_getData((FlxTilemap *)self->collisionMap, true), ((FlxTilemap_inited ? (void)0 : FlxTilemap_static_init()), FlxTilemap_arrayToCSV(_t5, (int32_t)(AS3_NN(FlxTilemap *, self->collisionMap)->widthInTiles), false))), FlxTilemap_loadMap((FlxTilemap *)self->collisionMap, _t6, PlayState_empty_tiles, self->TILE_WIDTH, self->TILE_HEIGHT, FlxTilemap_OFF, 0, 1, 1);
		FlxText_set_text(AS3_NN(FlxButton *, self->autoAltBtn)->label, "OFF");
		break;
	case 2:
		_t8 = (_t7 = FlxTilemap_getData((FlxTilemap *)self->collisionMap, true), ((FlxTilemap_inited ? (void)0 : FlxTilemap_static_init()), FlxTilemap_arrayToCSV(_t7, (int32_t)(AS3_NN(FlxTilemap *, self->collisionMap)->widthInTiles), false))), FlxTilemap_loadMap((FlxTilemap *)self->collisionMap, _t8, PlayState_auto_tiles, self->TILE_WIDTH, self->TILE_HEIGHT, FlxTilemap_AUTO, 0, 1, 1);
		FlxText_set_text(AS3_NN(FlxButton *, self->autoAltBtn)->label, "AUTO");
		break;
		;
	}
}

static Any PlayState_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	PlayState_fn1(_penv);
	return ANY_UNDEF;
}

static void PlayState_fn2(PlayState_create_env *_penv)
{
	(void)_penv;
	int _s1;
	uint32_t _t2;
	const char *_t3;
	const char *_t4;
	const char *_t5;
	PlayState *self = _penv->self;
	(void)self;
	_t2 = AS3_NN(FlxTilemap *, self->collisionMap)->auto_;
	_s1 = (_t2 == FlxTilemap_AUTO) ? 0 : (_t2 == FlxTilemap_ALT) ? 1 : (_t2 == FlxTilemap_OFF) ? 2 : -1;
	switch (_s1) {
	case 0:
		_t3 = as3_obj_str(Embed_bytes(PlayState_default_auto)), FlxTilemap_loadMap((FlxTilemap *)self->collisionMap, _t3, PlayState_auto_tiles, self->TILE_WIDTH, self->TILE_HEIGHT, FlxTilemap_AUTO, 0, 1, 1);
		AS3_NN(FlxSprite *, self->player)->x = 64;
		AS3_NN(FlxSprite *, self->player)->y = 220;
		break;
	case 1:
		_t4 = as3_obj_str(Embed_bytes(PlayState_default_alt)), FlxTilemap_loadMap((FlxTilemap *)self->collisionMap, _t4, PlayState_alt_tiles, self->TILE_WIDTH, self->TILE_HEIGHT, FlxTilemap_ALT, 0, 1, 1);
		AS3_NN(FlxSprite *, self->player)->x = 64;
		AS3_NN(FlxSprite *, self->player)->y = 128;
		break;
	case 2:
		_t5 = as3_obj_str(Embed_bytes(PlayState_default_empty)), FlxTilemap_loadMap((FlxTilemap *)self->collisionMap, _t5, PlayState_empty_tiles, self->TILE_WIDTH, self->TILE_HEIGHT, FlxTilemap_OFF, 0, 1, 1);
		AS3_NN(FlxSprite *, self->player)->x = 64;
		AS3_NN(FlxSprite *, self->player)->y = 64;
		break;
		;
	}
}

static Any PlayState_fn2_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	PlayState_fn2(_penv);
	return ANY_UNDEF;
}

static void PlayState_fn4(PlayState_fn3_env *_penv)
{
	(void)_penv;
	PlayState *self = _penv->self;
	(void)self;
	FlxG_switchState((FlxState *)MenuState_new());
}

static Any PlayState_fn4_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	PlayState_fn4(_penv);
	return ANY_UNDEF;
}

static void PlayState_fn3(PlayState_create_env *_penv)
{
	(void)_penv;
	PlayState *self = _penv->self;
	(void)self;
	PlayState_fn3_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = _penv;
	_env->self = self;
	FlxG_fade(0xff000000u, 0.22, any_fn4(_env, (void *)PlayState_fn4, PlayState_fn4_thunk, 0), false);
}

static Any PlayState_fn3_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	PlayState_fn3(_penv);
	return ANY_UNDEF;
}

