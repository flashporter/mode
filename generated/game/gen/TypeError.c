/* TypeError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class TypeError_class = {
	"TypeError", &Error_class, NULL,
};

TypeError *TypeError_new(const char *message, int32_t id)
{
	TypeError *self = as3_alloc_obj(sizeof *self);
	self->klass = &TypeError_class;
	Error_fields((Error *)self);
	TypeError_fields((TypeError *)self);
	TypeError_ctor(self, message, id);
	return self;
}

void TypeError_ctor(TypeError *self, const char *message, int32_t id)
{
	SUPER(Error_ctor((Error *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "TypeError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TypeError_fields(TypeError *self)
{
}

void TypeError_static_init(void)
{
}
