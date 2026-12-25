/* flash/display/BlendMode.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *BlendMode_ADD = "add";
const char *BlendMode_ALPHA = "alpha";
const char *BlendMode_DARKEN = "darken";
const char *BlendMode_DIFFERENCE = "difference";
const char *BlendMode_ERASE = "erase";
const char *BlendMode_HARDLIGHT = "hardlight";
const char *BlendMode_INVERT = "invert";
const char *BlendMode_LAYER = "layer";
const char *BlendMode_LIGHTEN = "lighten";
const char *BlendMode_MULTIPLY = "multiply";
const char *BlendMode_NORMAL = "normal";
const char *BlendMode_OVERLAY = "overlay";
const char *BlendMode_SCREEN = "screen";
const char *BlendMode_SHADER = "shader";
const char *BlendMode_SUBTRACT = "subtract";

const As3Class BlendMode_class = {
	"BlendMode", NULL, (void *(*)(void))BlendMode_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
	.qualified = "flash.display::BlendMode",
};

BlendMode *BlendMode_new(void)
{
	BlendMode *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &BlendMode_class;
	BlendMode_fields((BlendMode *)self);
	BlendMode_ctor(self);
	return self;
}

void BlendMode_ctor(BlendMode *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void BlendMode_fields(BlendMode *self)
{
}

void BlendMode_static_init(void)
{
}
