/* flash/events/NetStatusEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *NetStatusEvent_NET_STATUS = "netStatus";

static const GameVT NetStatusEvent_gvt = {
	.Event_clone = (void *)NetStatusEvent_clone,
};
static const As3GcRef NetStatusEvent_gcRefs[] = {
	{(uint16_t)offsetof(NetStatusEvent, type), 0},
	{(uint16_t)offsetof(NetStatusEvent, target), 1},
	{(uint16_t)offsetof(NetStatusEvent, currentTarget), 1},
	{(uint16_t)offsetof(NetStatusEvent, info), 1},
};
const As3Class NetStatusEvent_class = {
	"NetStatusEvent", &Event_class, NULL,
	.gvt = &NetStatusEvent_gvt,
	.gcRefs = NetStatusEvent_gcRefs,
	.gcRefCount = 4,
};

NetStatusEvent *NetStatusEvent_new(const char *type, bool bubbles, bool cancelable, Any info)
{
	NetStatusEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &NetStatusEvent_class;
	Event_fields((Event *)self);
	NetStatusEvent_fields((NetStatusEvent *)self);
	NetStatusEvent_ctor(self, type, bubbles, cancelable, info);
	return self;
}

void NetStatusEvent_ctor(NetStatusEvent *self, const char *type, bool bubbles, bool cancelable, Any info)
{
	SUPER(Event_ctor((Event *)self, type, bubbles, cancelable));
	AS3_STORE_WB_ANY(self->info, info);
}

Event *NetStatusEvent_clone(NetStatusEvent *self)
{
	AS3_SELF(self);
	return (Event *)NetStatusEvent_new(self->type, self->bubbles, self->cancelable, self->info);
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void NetStatusEvent_fields(NetStatusEvent *self)
{
	self->info = ANY_NULL;
}

void NetStatusEvent_static_init(void)
{
}
