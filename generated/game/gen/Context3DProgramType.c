/* flash/display3D/Context3DProgramType.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *Context3DProgramType_VERTEX = "vertex";
const char *Context3DProgramType_FRAGMENT = "fragment";

const As3Class Context3DProgramType_class = {
	"Context3DProgramType", NULL, (void *(*)(void))Context3DProgramType_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

Context3DProgramType *Context3DProgramType_new(void)
{
	Context3DProgramType *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Context3DProgramType_class;
	Context3DProgramType_fields((Context3DProgramType *)self);
	Context3DProgramType_ctor(self);
	return self;
}

void Context3DProgramType_ctor(Context3DProgramType *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Context3DProgramType_fields(Context3DProgramType *self)
{
}

void Context3DProgramType_static_init(void)
{
}
