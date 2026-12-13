/* flash/display/GraphicsEndFill.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class GraphicsEndFill_class = {
	"GraphicsEndFill", NULL, (void *(*)(void))GraphicsEndFill_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

GraphicsEndFill *GraphicsEndFill_new(void)
{
	GraphicsEndFill *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &GraphicsEndFill_class;
	GraphicsEndFill_fields((GraphicsEndFill *)self);
	GraphicsEndFill_ctor(self);
	return self;
}

void GraphicsEndFill_ctor(GraphicsEndFill *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void GraphicsEndFill_fields(GraphicsEndFill *self)
{
}

void GraphicsEndFill_static_init(void)
{
}
