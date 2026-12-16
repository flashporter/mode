/* flash/errors/EOFError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef EOFError_gcRefs[] = {
	{(uint16_t)offsetof(EOFError, _dyn), 0},
	{(uint16_t)offsetof(EOFError, message), 0},
	{(uint16_t)offsetof(EOFError, name), 0},
};
const As3Class EOFError_class = {
	"EOFError", &IOError_class, NULL,
	.gcRefs = EOFError_gcRefs,
	.gcRefCount = 3,
};

EOFError *EOFError_new(const char *message, int32_t id)
{
	EOFError *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &EOFError_class;
	Error_fields((Error *)self);
	IOError_fields((IOError *)self);
	EOFError_fields((EOFError *)self);
	EOFError_ctor(self, message, id);
	return self;
}

void EOFError_ctor(EOFError *self, const char *message, int32_t id)
{
	SUPER(IOError_ctor((IOError *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "EOFError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void EOFError_fields(EOFError *self)
{
}

void EOFError_static_init(void)
{
}
