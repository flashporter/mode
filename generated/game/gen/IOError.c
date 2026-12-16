/* flash/errors/IOError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef IOError_gcRefs[] = {
	{(uint16_t)offsetof(IOError, _dyn), 0},
	{(uint16_t)offsetof(IOError, message), 0},
	{(uint16_t)offsetof(IOError, name), 0},
};
const As3Class IOError_class = {
	"IOError", &Error_class, NULL,
	.gcRefs = IOError_gcRefs,
	.gcRefCount = 3,
};

IOError *IOError_new(const char *message, int32_t id)
{
	IOError *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &IOError_class;
	Error_fields((Error *)self);
	IOError_fields((IOError *)self);
	IOError_ctor(self, message, id);
	return self;
}

void IOError_ctor(IOError *self, const char *message, int32_t id)
{
	SUPER(Error_ctor((Error *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "IOError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void IOError_fields(IOError *self)
{
}

void IOError_static_init(void)
{
}
