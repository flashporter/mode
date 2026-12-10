/* URIError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class URIError_class = {
	"URIError", &Error_class, NULL,
};

URIError *URIError_new(const char *message, int32_t id)
{
	URIError *self = as3_alloc_obj(sizeof *self);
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
