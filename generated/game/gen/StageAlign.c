/* flash/display/StageAlign.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *StageAlign_TOP = "T";
const char *StageAlign_BOTTOM = "B";
const char *StageAlign_LEFT = "L";
const char *StageAlign_RIGHT = "R";
const char *StageAlign_TOP_LEFT = "TL";
const char *StageAlign_TOP_RIGHT = "TR";
const char *StageAlign_BOTTOM_LEFT = "BL";
const char *StageAlign_BOTTOM_RIGHT = "BR";

const As3Class StageAlign_class = {
	"StageAlign", NULL, (void *(*)(void))StageAlign_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

StageAlign *StageAlign_new(void)
{
	StageAlign *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &StageAlign_class;
	StageAlign_fields((StageAlign *)self);
	StageAlign_ctor(self);
	return self;
}

void StageAlign_ctor(StageAlign *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void StageAlign_fields(StageAlign *self)
{
}

void StageAlign_static_init(void)
{
}
