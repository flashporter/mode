/* flash/display/StageScaleMode.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *StageScaleMode_EXACT_FIT = "exactFit";
const char *StageScaleMode_NO_BORDER = "noBorder";
const char *StageScaleMode_NO_SCALE = "noScale";
const char *StageScaleMode_SHOW_ALL = "showAll";

const As3Class StageScaleMode_class = {
	"StageScaleMode", NULL, (void *(*)(void))StageScaleMode_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

StageScaleMode *StageScaleMode_new(void)
{
	StageScaleMode *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &StageScaleMode_class;
	StageScaleMode_fields((StageScaleMode *)self);
	StageScaleMode_ctor(self);
	return self;
}

void StageScaleMode_ctor(StageScaleMode *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void StageScaleMode_fields(StageScaleMode *self)
{
}

void StageScaleMode_static_init(void)
{
}
