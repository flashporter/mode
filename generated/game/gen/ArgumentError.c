/* ArgumentError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef ArgumentError_gcRefs[] = {
	{(uint16_t)offsetof(ArgumentError, _dyn), 0},
	{(uint16_t)offsetof(ArgumentError, message), 0},
	{(uint16_t)offsetof(ArgumentError, name), 0},
};
const As3Class ArgumentError_class = {
	"ArgumentError", &Error_class, NULL,
	.gcRefs = ArgumentError_gcRefs,
	.gcRefCount = 3,
};

ArgumentError *ArgumentError_new(const char *message, int32_t id)
{
	ArgumentError *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &ArgumentError_class;
	Error_fields((Error *)self);
	ArgumentError_fields((ArgumentError *)self);
	ArgumentError_ctor(self, message, id);
	return self;
}

void ArgumentError_ctor(ArgumentError *self, const char *message, int32_t id)
{
	SUPER(Error_ctor((Error *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "ArgumentError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void ArgumentError_fields(ArgumentError *self)
{
}

void ArgumentError_static_init(void)
{
}
