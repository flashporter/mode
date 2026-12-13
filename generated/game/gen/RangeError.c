/* RangeError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef RangeError_gcRefs[] = {
	{(uint16_t)offsetof(RangeError, _dyn), 0},
	{(uint16_t)offsetof(RangeError, message), 0},
	{(uint16_t)offsetof(RangeError, name), 0},
};
const As3Class RangeError_class = {
	"RangeError", &Error_class, NULL,
	.gcRefs = RangeError_gcRefs,
	.gcRefCount = 3,
};

RangeError *RangeError_new(const char *message, int32_t id)
{
	RangeError *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &RangeError_class;
	Error_fields((Error *)self);
	RangeError_fields((RangeError *)self);
	RangeError_ctor(self, message, id);
	return self;
}

void RangeError_ctor(RangeError *self, const char *message, int32_t id)
{
	SUPER(Error_ctor((Error *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "RangeError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void RangeError_fields(RangeError *self)
{
}

void RangeError_static_init(void)
{
}
