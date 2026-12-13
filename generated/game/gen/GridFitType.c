/* flash/text/GridFitType.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *GridFitType_NONE = "none";
const char *GridFitType_PIXEL = "pixel";
const char *GridFitType_SUBPIXEL = "subpixel";

const As3Class GridFitType_class = {
	"GridFitType", NULL, (void *(*)(void))GridFitType_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

GridFitType *GridFitType_new(void)
{
	GridFitType *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &GridFitType_class;
	GridFitType_fields((GridFitType *)self);
	GridFitType_ctor(self);
	return self;
}

void GridFitType_ctor(GridFitType *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void GridFitType_fields(GridFitType *self)
{
}

void GridFitType_static_init(void)
{
}
