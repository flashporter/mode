/* flash/display/InteractiveObject.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT InteractiveObject_gvt = {
	.DisplayObject_contentRect = (void *)DisplayObject_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)DisplayObject_renderContent,
	.DisplayObject_sigOf = (void *)DisplayObject_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObject_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)DisplayObject_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObject_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObject_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObject_renderTree,
	.DisplayObject_contentCacheKey = (void *)DisplayObject_contentCacheKey,
	.DisplayObject_pixelContent = (void *)DisplayObject_pixelContent,
	.DisplayObject_contentRecordable = (void *)DisplayObject_contentRecordable,
	.DisplayObject_drawContent = (void *)DisplayObject_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef InteractiveObject_gcRefs[] = {
	{(uint16_t)offsetof(InteractiveObject, _listeners), 1},
	{(uint16_t)offsetof(InteractiveObject, _dispatchTarget), 1},
	{(uint16_t)offsetof(InteractiveObject, name), 0},
	{(uint16_t)offsetof(InteractiveObject, _mask), 0},
	{(uint16_t)offsetof(InteractiveObject, _maskOwner), 0},
	{(uint16_t)offsetof(InteractiveObject, _parent), 0},
	{(uint16_t)offsetof(InteractiveObject, loadedBy), 0},
	{(uint16_t)offsetof(InteractiveObject, blendMode), 0},
	{(uint16_t)offsetof(InteractiveObject, filters), 0},
	{(uint16_t)offsetof(InteractiveObject, scrollRect), 0},
	{(uint16_t)offsetof(InteractiveObject, opaqueBackground), 1},
	{(uint16_t)offsetof(InteractiveObject, accessibilityProperties), 1},
	{(uint16_t)offsetof(InteractiveObject, scale9Grid), 0},
	{(uint16_t)offsetof(InteractiveObject, _clipBd), 0},
	{(uint16_t)offsetof(InteractiveObject, _filterBd), 0},
	{(uint16_t)offsetof(InteractiveObject, _cacheBd), 0},
	{(uint16_t)offsetof(InteractiveObject, _ct), 0},
	{(uint16_t)offsetof(InteractiveObject, focusRect), 1},
	{(uint16_t)offsetof(InteractiveObject, contextMenu), 1},
};
const As3Class InteractiveObject_class = {
	"InteractiveObject", &DisplayObject_class, (void *(*)(void))InteractiveObject_new,
	.gvt = &InteractiveObject_gvt,
	.gcRefs = InteractiveObject_gcRefs,
	.gcRefCount = 19,
};

InteractiveObject *InteractiveObject_new(void)
{
	if (!InteractiveObject_inited)
		InteractiveObject_static_init();
	InteractiveObject *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &InteractiveObject_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	InteractiveObject_ctor(self);
	return self;
}

void InteractiveObject_ctor(InteractiveObject *self)
{
	SUPER(DisplayObject_ctor((DisplayObject *)self));
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void InteractiveObject_fields(InteractiveObject *self)
{
	self->mouseEnabled = true;
	self->doubleClickEnabled = false;
	self->tabEnabled = false;
	self->tabIndex = (-1);
	self->focusRect = ANY_NULL;
	self->contextMenu = ANY_NULL;
	self->needsSoftKeyboard = false;
}

bool InteractiveObject_inited;
void InteractiveObject_static_init(void)
{
	if (InteractiveObject_inited)
		return;
	InteractiveObject_inited = true;
	DisplayObject_static_init();
}
