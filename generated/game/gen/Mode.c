/* Mode.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Mode_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef Mode_gcRefs[] = {
	{(uint16_t)offsetof(Mode, _listeners), 1},
	{(uint16_t)offsetof(Mode, _dispatchTarget), 1},
	{(uint16_t)offsetof(Mode, name), 0},
	{(uint16_t)offsetof(Mode, _mask), 0},
	{(uint16_t)offsetof(Mode, _maskOwner), 0},
	{(uint16_t)offsetof(Mode, _parent), 0},
	{(uint16_t)offsetof(Mode, loadedBy), 0},
	{(uint16_t)offsetof(Mode, blendMode), 0},
	{(uint16_t)offsetof(Mode, filters), 0},
	{(uint16_t)offsetof(Mode, scrollRect), 0},
	{(uint16_t)offsetof(Mode, opaqueBackground), 1},
	{(uint16_t)offsetof(Mode, accessibilityProperties), 1},
	{(uint16_t)offsetof(Mode, scale9Grid), 0},
	{(uint16_t)offsetof(Mode, _clipBd), 0},
	{(uint16_t)offsetof(Mode, _filterBd), 0},
	{(uint16_t)offsetof(Mode, _cacheBd), 0},
	{(uint16_t)offsetof(Mode, _ct), 0},
	{(uint16_t)offsetof(Mode, focusRect), 1},
	{(uint16_t)offsetof(Mode, contextMenu), 1},
	{(uint16_t)offsetof(Mode, _children), 0},
	{(uint16_t)offsetof(Mode, hitArea), 0},
	{(uint16_t)offsetof(Mode, soundTransform), 1},
	{(uint16_t)offsetof(Mode, _graphics), 0},
	{(uint16_t)offsetof(Mode, _state), 0},
	{(uint16_t)offsetof(Mode, _mouse), 0},
	{(uint16_t)offsetof(Mode, _iState), 0},
	{(uint16_t)offsetof(Mode, _requestedState), 0},
	{(uint16_t)offsetof(Mode, _focus), 0},
	{(uint16_t)offsetof(Mode, _soundTray), 0},
	{(uint16_t)offsetof(Mode, _soundTrayBars), 0},
	{(uint16_t)offsetof(Mode, _debugger), 0},
	{(uint16_t)offsetof(Mode, _replay), 0},
	{(uint16_t)offsetof(Mode, _replayCancelKeys), 0},
	{(uint16_t)offsetof(Mode, _replayCallback), 1},
};
const As3Class Mode_class = {
	"Mode", &FlxGame_class, (void *(*)(void))Mode_new,
	.gvt = &Mode_gvt,
	.gcRefs = Mode_gcRefs,
	.gcRefCount = 34,
};

Mode *Mode_new(void)
{
	if (!Mode_inited)
		Mode_static_init();
	Mode *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Mode_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	Mode_ctor(self);
	return self;
}

void Mode_ctor(Mode *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 320, 240, &MenuState_class, 2, 50, 50, false));
	self->forceDebugger = true;
}

bool Mode_inited;
void Mode_static_init(void)
{
	if (Mode_inited)
		return;
	Mode_inited = true;
	FlxGame_static_init();
}
