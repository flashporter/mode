/* flash/display3D/Context3DVertexBufferFormat.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *Context3DVertexBufferFormat_FLOAT_1 = "float1";
const char *Context3DVertexBufferFormat_FLOAT_2 = "float2";
const char *Context3DVertexBufferFormat_FLOAT_3 = "float3";
const char *Context3DVertexBufferFormat_FLOAT_4 = "float4";
const char *Context3DVertexBufferFormat_BYTES_4 = "bytes4";

const As3Class Context3DVertexBufferFormat_class = {
	"Context3DVertexBufferFormat", NULL, (void *(*)(void))Context3DVertexBufferFormat_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

Context3DVertexBufferFormat *Context3DVertexBufferFormat_new(void)
{
	Context3DVertexBufferFormat *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Context3DVertexBufferFormat_class;
	Context3DVertexBufferFormat_fields((Context3DVertexBufferFormat *)self);
	Context3DVertexBufferFormat_ctor(self);
	return self;
}

void Context3DVertexBufferFormat_ctor(Context3DVertexBufferFormat *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Context3DVertexBufferFormat_fields(Context3DVertexBufferFormat *self)
{
}

void Context3DVertexBufferFormat_static_init(void)
{
}
