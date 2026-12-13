/* flash/display/ShaderData.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef ShaderData_gcRefs[] = {
	{(uint16_t)offsetof(ShaderData, _dyn), 0},
};
const As3Class ShaderData_class = {
	"ShaderData", NULL, NULL,
	.gcRefs = ShaderData_gcRefs,
	.gcRefCount = 1,
};

ShaderData *ShaderData_new(As3Bytes *byteCode)
{
	ShaderData *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &ShaderData_class;
	ShaderData_fields((ShaderData *)self);
	ShaderData_ctor(self, byteCode);
	return self;
}

void ShaderData_ctor(ShaderData *self, As3Bytes *byteCode)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void ShaderData_fields(ShaderData *self)
{
}

void ShaderData_static_init(void)
{
}
