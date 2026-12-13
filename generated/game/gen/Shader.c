/* flash/display/Shader.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef Shader_gcRefs[] = {
	{(uint16_t)offsetof(Shader, data), 0},
	{(uint16_t)offsetof(Shader, precisionHint), 0},
	{(uint16_t)offsetof(Shader, _byteCode), 0},
};
const As3Class Shader_class = {
	"Shader", NULL, NULL,
	.gcRefs = Shader_gcRefs,
	.gcRefCount = 3,
};

Shader *Shader_new(As3Bytes *code)
{
	Shader *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Shader_class;
	Shader_fields((Shader *)self);
	Shader_ctor(self, code);
	return self;
}

void Shader_ctor(Shader *self, As3Bytes *code)
{
	AS3_STORE_FIELD(ShaderData *, self, self->data, ShaderData_new(code));
	AS3_STORE_FIELD(As3Bytes *, self, self->_byteCode, code);
}

void Shader_set_byteCode(Shader *self, As3Bytes *code)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3Bytes *, self, self->_byteCode, code);
	AS3_STORE_FIELD(ShaderData *, self, self->data, ShaderData_new(code));
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Shader_fields(Shader *self)
{
	AS3_STORE_FIELD(const char *, self, self->precisionHint, "full");
}

void Shader_static_init(void)
{
}
