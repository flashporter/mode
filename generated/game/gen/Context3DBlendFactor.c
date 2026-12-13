/* flash/display3D/Context3DBlendFactor.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *Context3DBlendFactor_ZERO = "zero";
const char *Context3DBlendFactor_ONE = "one";
const char *Context3DBlendFactor_SOURCE_COLOR = "sourceColor";
const char *Context3DBlendFactor_ONE_MINUS_SOURCE_COLOR = "oneMinusSourceColor";
const char *Context3DBlendFactor_SOURCE_ALPHA = "sourceAlpha";
const char *Context3DBlendFactor_ONE_MINUS_SOURCE_ALPHA = "oneMinusSourceAlpha";
const char *Context3DBlendFactor_DESTINATION_ALPHA = "destinationAlpha";
const char *Context3DBlendFactor_ONE_MINUS_DESTINATION_ALPHA = "oneMinusDestinationAlpha";
const char *Context3DBlendFactor_DESTINATION_COLOR = "destinationColor";
const char *Context3DBlendFactor_ONE_MINUS_DESTINATION_COLOR = "oneMinusDestinationColor";

const As3Class Context3DBlendFactor_class = {
	"Context3DBlendFactor", NULL, (void *(*)(void))Context3DBlendFactor_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

Context3DBlendFactor *Context3DBlendFactor_new(void)
{
	Context3DBlendFactor *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Context3DBlendFactor_class;
	Context3DBlendFactor_fields((Context3DBlendFactor *)self);
	Context3DBlendFactor_ctor(self);
	return self;
}

void Context3DBlendFactor_ctor(Context3DBlendFactor *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Context3DBlendFactor_fields(Context3DBlendFactor *self)
{
}

void Context3DBlendFactor_static_init(void)
{
}
