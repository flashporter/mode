/* flash/display/LoaderInfo.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT LoaderInfo_gvt = {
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
static const As3GcRef LoaderInfo_gcRefs[] = {
	{(uint16_t)offsetof(LoaderInfo, _listeners), 1},
	{(uint16_t)offsetof(LoaderInfo, _dispatchTarget), 1},
	{(uint16_t)offsetof(LoaderInfo, url), 0},
	{(uint16_t)offsetof(LoaderInfo, loaderURL), 0},
	{(uint16_t)offsetof(LoaderInfo, contentType), 0},
	{(uint16_t)offsetof(LoaderInfo, parameters), 1},
	{(uint16_t)offsetof(LoaderInfo, content), 0},
	{(uint16_t)offsetof(LoaderInfo, loader), 1},
	{(uint16_t)offsetof(LoaderInfo, sharedEvents), 0},
	{(uint16_t)offsetof(LoaderInfo, applicationDomain), 1},
	{(uint16_t)offsetof(LoaderInfo, bytes), 1},
};
const As3Class LoaderInfo_class = {
	"LoaderInfo", &EventDispatcher_class, (void *(*)(void))LoaderInfo_new,
	.gvt = &LoaderInfo_gvt,
	.gcRefs = LoaderInfo_gcRefs,
	.gcRefCount = 11,
};

LoaderInfo *LoaderInfo_new(void)
{
	if (!LoaderInfo_inited)
		LoaderInfo_static_init();
	LoaderInfo *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &LoaderInfo_class;
	EventDispatcher_fields((EventDispatcher *)self);
	LoaderInfo_fields((LoaderInfo *)self);
	LoaderInfo_ctor(self);
	return self;
}

void LoaderInfo_ctor(LoaderInfo *self)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void LoaderInfo_fields(LoaderInfo *self)
{
	AS3_STORE_FIELD(const char *, self, self->url, "file:///game.swf");
	AS3_STORE_FIELD(const char *, self, self->loaderURL, "file:///game.swf");
	self->bytesLoaded = 1;
	self->bytesTotal = 1;
	AS3_STORE_FIELD(const char *, self, self->contentType, "application/x-shockwave-flash");
	self->frameRate = 30;
	self->width = 0;
	self->height = 0;
	self->swfVersion = 10;
	self->actionScriptVersion = 3;
	AS3_STORE_WB_ANY(self->parameters, any_obj(Dict_new()));
	self->loader = ANY_NULL;
	AS3_STORE_FIELD(EventDispatcher *, self, self->sharedEvents, EventDispatcher_new(NULL));
	self->applicationDomain = ANY_NULL;
	self->isURLInaccessible = false;
	self->childAllowsParent = true;
	self->parentAllowsChild = true;
	self->sameDomain = true;
	self->bytes = ANY_NULL;
}

bool LoaderInfo_inited;
void LoaderInfo_static_init(void)
{
	if (LoaderInfo_inited)
		return;
	LoaderInfo_inited = true;
	EventDispatcher_static_init();
}
