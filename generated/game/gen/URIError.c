/* URIError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef URIError_gcRefs[] = {
	{(uint16_t)offsetof(URIError, _dyn), 0},
	{(uint16_t)offsetof(URIError, message), 0},
	{(uint16_t)offsetof(URIError, name), 0},
};
const As3Class URIError_class = {
	"URIError", &Error_class, NULL,
	.gcRefs = URIError_gcRefs,
	.gcRefCount = 3,
};

URIError *URIError_new(const char *message, int32_t id)
{
	URIError *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &URIError_class;
	Error_fields((Error *)self);
	URIError_fields((URIError *)self);
	URIError_ctor(self, message, id);
	return self;
}

void URIError_ctor(URIError *self, const char *message, int32_t id)
{
	SUPER(Error_ctor((Error *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "URIError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void URIError_fields(URIError *self)
{
}

void URIError_static_init(void)
{
}
