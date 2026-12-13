/* flash/display/Stage3D.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Stage3D_gvt = {
	.EventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.EventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.EventDispatcher_eventParent = (void *)EventDispatcher_eventParent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef Stage3D_gcRefs[] = {
	{(uint16_t)offsetof(Stage3D, _listeners), 1},
	{(uint16_t)offsetof(Stage3D, _dispatchTarget), 1},
	{(uint16_t)offsetof(Stage3D, context3D), 0},
};
const As3Class Stage3D_class = {
	"Stage3D", &EventDispatcher_class, (void *(*)(void))Stage3D_new,
	.gvt = &Stage3D_gvt,
	.gcRefs = Stage3D_gcRefs,
	.gcRefCount = 3,
};

Stage3D *Stage3D_new(void)
{
	if (!Stage3D_inited)
		Stage3D_static_init();
	Stage3D *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Stage3D_class;
	EventDispatcher_fields((EventDispatcher *)self);
	Stage3D_fields((Stage3D *)self);
	Stage3D_ctor(self);
	return self;
}

void Stage3D_ctor(Stage3D *self)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
}

/* ADAPTATION: the context is made and "context3DCreate" sent during the call. Flash Player */
/* makes it on its render thread and sends the event later; the software reference has none, */
/* and Starling only waits for the event. */
void Stage3D_requestContext3D(Stage3D *self, const char *renderMode, const char *profile)
{
	AS3_SELF(self);
	if (self->context3D != NULL) {
		return;
		/* Flash: a call after the context exists has no effect */
	}
	AS3_STORE_FIELD(Context3D *, self, self->context3D, Context3D_new(self));
	EventDispatcher_dispatchEvent((EventDispatcher *)self, Event_new("context3DCreate", false, false));
}

/* the profiles the device can give (Flash: a subset of the requested ones) */
void Stage3D_requestContext3DMatchingProfiles(Stage3D *self, As3List *profiles)
{
	AS3_SELF(self);
	Stage3D_requestContext3D((Stage3D *)self, NULL, NULL);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Stage3D_fields(Stage3D *self)
{
	self->x = 0;
	self->y = 0;
	self->visible = true;
}

bool Stage3D_inited;
void Stage3D_static_init(void)
{
	if (Stage3D_inited)
		return;
	Stage3D_inited = true;
	EventDispatcher_static_init();
}
