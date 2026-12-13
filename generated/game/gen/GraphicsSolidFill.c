/* flash/display/GraphicsSolidFill.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class GraphicsSolidFill_class = {
	"GraphicsSolidFill", NULL, NULL,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

GraphicsSolidFill *GraphicsSolidFill_new(uint32_t color, Number alpha)
{
	GraphicsSolidFill *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &GraphicsSolidFill_class;
	GraphicsSolidFill_fields((GraphicsSolidFill *)self);
	GraphicsSolidFill_ctor(self, color, alpha);
	return self;
}

void GraphicsSolidFill_ctor(GraphicsSolidFill *self, uint32_t color, Number alpha)
{
	self->color = color;
	self->alpha = alpha;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void GraphicsSolidFill_fields(GraphicsSolidFill *self)
{
	self->alpha = NAN;
}

void GraphicsSolidFill_static_init(void)
{
}
