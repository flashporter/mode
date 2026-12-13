/* ReferenceError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef ReferenceError_gcRefs[] = {
	{(uint16_t)offsetof(ReferenceError, _dyn), 0},
	{(uint16_t)offsetof(ReferenceError, message), 0},
	{(uint16_t)offsetof(ReferenceError, name), 0},
};
const As3Class ReferenceError_class = {
	"ReferenceError", &Error_class, NULL,
	.gcRefs = ReferenceError_gcRefs,
	.gcRefCount = 3,
};

ReferenceError *ReferenceError_new(const char *message, int32_t id)
{
	ReferenceError *self = as3_alloc_class_obj(sizeof *self);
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
