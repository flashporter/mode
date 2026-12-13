/* flash/events/ListenerEntry.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef ListenerEntry_gcRefs[] = {
	{(uint16_t)offsetof(ListenerEntry, listener), 1},
	{(uint16_t)offsetof(ListenerEntry, weak), 1},
};
const As3Class ListenerEntry_class = {
	"ListenerEntry", NULL, NULL,
	.gcRefs = ListenerEntry_gcRefs,
	.gcRefCount = 2,
};

ListenerEntry *ListenerEntry_new(Any listener, bool useCapture, int32_t priority, Any weak)
{
	ListenerEntry *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &ListenerEntry_class;
	ListenerEntry_fields((ListenerEntry *)self);
	ListenerEntry_ctor(self, listener, useCapture, priority, weak);
	return self;
}

void ListenerEntry_ctor(ListenerEntry *self, Any listener, bool useCapture, int32_t priority, Any weak)
{
	AS3_STORE_WB_ANY(self->listener, (!any_is_null(weak) ? any_obj(NULL) : listener));
	AS3_STORE_WB_ANY(self->weak, weak);
	self->useCapture = useCapture;
	self->priority = priority;
}

Any ListenerEntry_fn(ListenerEntry *self)
{
	AS3_SELF(self);
	return (!any_is_null(self->weak) ? NativeWeak_get(self->weak) : self->listener);
	return ANY_NULL;
}

bool ListenerEntry_matches(ListenerEntry *self, Any f)
{
	AS3_SELF(self);
	return (!any_is_null(self->weak) ? NativeWeak_same(self->weak, f) : any_eq(self->listener, f));
	return false;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void ListenerEntry_fields(ListenerEntry *self)
{
	self->listener = ANY_NULL;
	self->weak = ANY_UNDEF;
}

void ListenerEntry_static_init(void)
{
}
