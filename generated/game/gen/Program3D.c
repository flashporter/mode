/* flash/display3D/Program3D.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef Program3D_gcRefs[] = {
	{(uint16_t)offsetof(Program3D, vertexCode), 0},
	{(uint16_t)offsetof(Program3D, fragmentCode), 0},
};
const As3Class Program3D_class = {
	"Program3D", NULL, (void *(*)(void))Program3D_new,
	.gcRefs = Program3D_gcRefs,
	.gcRefCount = 2,
};

Program3D *Program3D_new(void)
{
	Program3D *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Program3D_class;
	Program3D_fields((Program3D *)self);
	Program3D_ctor(self);
	return self;
}

void Program3D_ctor(Program3D *self)
{
}

void Program3D_upload(Program3D *self, As3Bytes *vertexProgram, As3Bytes *fragmentProgram)
{
	AS3_SELF(self);
	/* the bytes are kept as they are: a program is uploaded once and not written after */
	AS3_STORE_FIELD(As3Bytes *, self, self->vertexCode, vertexProgram);
	AS3_STORE_FIELD(As3Bytes *, self, self->fragmentCode, fragmentProgram);
}

void Program3D_dispose(Program3D *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3Bytes *, self, self->vertexCode, NULL);
	AS3_STORE_FIELD(As3Bytes *, self, self->fragmentCode, NULL);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Program3D_fields(Program3D *self)
{
}

void Program3D_static_init(void)
{
}
