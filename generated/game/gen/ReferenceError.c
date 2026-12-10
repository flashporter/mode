/* ReferenceError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class ReferenceError_class = {
	"ReferenceError", &Error_class, NULL,
};

ReferenceError *ReferenceError_new(const char *message, int32_t id)
{
	ReferenceError *self = as3_alloc_obj(sizeof *self);
	self->klass = &ReferenceError_class;
	Error_fields((Error *)self);
	ReferenceError_fields((ReferenceError *)self);
	ReferenceError_ctor(self, message, id);
	return self;
}

void ReferenceError_ctor(ReferenceError *self, const char *message, int32_t id)
{
	SUPER(Error_ctor((Error *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "ReferenceError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void ReferenceError_fields(ReferenceError *self)
{
}

void ReferenceError_static_init(void)
{
}
