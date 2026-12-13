/* Error.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef Error_gcRefs[] = {
	{(uint16_t)offsetof(Error, _dyn), 0},
	{(uint16_t)offsetof(Error, message), 0},
	{(uint16_t)offsetof(Error, name), 0},
};
const As3Class Error_class = {
	"Error", NULL, NULL,
	.gcRefs = Error_gcRefs,
	.gcRefCount = 3,
};

Error *Error_new(const char *message, int32_t id)
{
	Error *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Error_class;
	Error_fields((Error *)self);
	Error_ctor(self, message, id);
	return self;
}

void Error_ctor(Error *self, const char *message, int32_t id)
{
	AS3_STORE_FIELD(const char *, self, self->message, message);
	self->_errorID = id;
}

int32_t Error_get_errorID(Error *self)
{
	AS3_SELF(self);
	return self->_errorID;
	return 0;
}

const char *Error_getStackTrace(Error *self)
{
	AS3_SELF(self);
	return NULL;
	return NULL;
}

const char *Error_toString(Error *self)
{
	AS3_SELF(self);
	return (as3_str_truthy(self->message) ? AS3_CAT(self->name, ": ", self->message) : self->name);
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Error_fields(Error *self)
{
	AS3_STORE_FIELD(const char *, self, self->name, "Error");
}

void Error_static_init(void)
{
}
