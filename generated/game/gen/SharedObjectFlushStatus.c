/* flash/net/SharedObjectFlushStatus.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *SharedObjectFlushStatus_FLUSHED = "flushed";
const char *SharedObjectFlushStatus_PENDING = "pending";

const As3Class SharedObjectFlushStatus_class = {
	"SharedObjectFlushStatus", NULL, (void *(*)(void))SharedObjectFlushStatus_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

SharedObjectFlushStatus *SharedObjectFlushStatus_new(void)
{
	SharedObjectFlushStatus *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SharedObjectFlushStatus_class;
	SharedObjectFlushStatus_fields((SharedObjectFlushStatus *)self);
	SharedObjectFlushStatus_ctor(self);
	return self;
}

void SharedObjectFlushStatus_ctor(SharedObjectFlushStatus *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SharedObjectFlushStatus_fields(SharedObjectFlushStatus *self)
{
}

void SharedObjectFlushStatus_static_init(void)
{
}
