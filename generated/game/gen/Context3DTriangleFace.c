/* flash/display3D/Context3DTriangleFace.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *Context3DTriangleFace_NONE = "none";
const char *Context3DTriangleFace_FRONT = "front";
const char *Context3DTriangleFace_BACK = "back";
const char *Context3DTriangleFace_FRONT_AND_BACK = "frontAndBack";

const As3Class Context3DTriangleFace_class = {
	"Context3DTriangleFace", NULL, (void *(*)(void))Context3DTriangleFace_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

Context3DTriangleFace *Context3DTriangleFace_new(void)
{
	Context3DTriangleFace *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Context3DTriangleFace_class;
	Context3DTriangleFace_fields((Context3DTriangleFace *)self);
	Context3DTriangleFace_ctor(self);
	return self;
}

void Context3DTriangleFace_ctor(Context3DTriangleFace *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Context3DTriangleFace_fields(Context3DTriangleFace *self)
{
}

void Context3DTriangleFace_static_init(void)
{
}
