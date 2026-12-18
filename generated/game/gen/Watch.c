/* org/flixel/system/debug/Watch.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t Watch_MAX_LOG_LINES = 1024;
uint32_t Watch_LINE_HEIGHT = 15;

static const GameVT Watch_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.FlxWindow_destroy = (void *)Watch_destroy,
	.FlxWindow_updateSize = (void *)Watch_updateSize,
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
static const As3GcRef Watch_gcRefs[] = {
	{(uint16_t)offsetof(Watch, _listeners), 1},
	{(uint16_t)offsetof(Watch, _dispatchTarget), 1},
	{(uint16_t)offsetof(Watch, name), 0},
	{(uint16_t)offsetof(Watch, _mask), 0},
	{(uint16_t)offsetof(Watch, _maskOwner), 0},
	{(uint16_t)offsetof(Watch, _parent), 0},
	{(uint16_t)offsetof(Watch, loadedBy), 0},
	{(uint16_t)offsetof(Watch, blendMode), 0},
	{(uint16_t)offsetof(Watch, filters), 0},
	{(uint16_t)offsetof(Watch, scrollRect), 0},
	{(uint16_t)offsetof(Watch, opaqueBackground), 1},
	{(uint16_t)offsetof(Watch, accessibilityProperties), 1},
	{(uint16_t)offsetof(Watch, scale9Grid), 0},
	{(uint16_t)offsetof(Watch, _clipBd), 0},
	{(uint16_t)offsetof(Watch, _filterBd), 0},
	{(uint16_t)offsetof(Watch, _cacheBd), 0},
	{(uint16_t)offsetof(Watch, _ct), 0},
	{(uint16_t)offsetof(Watch, focusRect), 1},
	{(uint16_t)offsetof(Watch, contextMenu), 1},
	{(uint16_t)offsetof(Watch, _children), 0},
	{(uint16_t)offsetof(Watch, hitArea), 0},
	{(uint16_t)offsetof(Watch, soundTransform), 1},
	{(uint16_t)offsetof(Watch, _graphics), 0},
	{(uint16_t)offsetof(Watch, minSize), 0},
	{(uint16_t)offsetof(Watch, maxSize), 0},
	{(uint16_t)offsetof(Watch, _bounds), 0},
	{(uint16_t)offsetof(Watch, _background), 0},
	{(uint16_t)offsetof(Watch, _header), 0},
	{(uint16_t)offsetof(Watch, _shadow), 0},
	{(uint16_t)offsetof(Watch, _title), 0},
	{(uint16_t)offsetof(Watch, _handle), 0},
	{(uint16_t)offsetof(Watch, _drag), 0},
	{(uint16_t)offsetof(Watch, _names), 0},
	{(uint16_t)offsetof(Watch, _values), 0},
	{(uint16_t)offsetof(Watch, _watching), 0},
};
const As3Class Watch_class = {
	"Watch", &FlxWindow_class, NULL,
	.gvt = &Watch_gvt,
	.gcRefs = Watch_gcRefs,
	.gcRefCount = 35,
};

Watch *Watch_new(const char *Title, Number Width, Number Height, bool Resizable, Rectangle *Bounds, uint32_t BGColor, uint32_t TopColor)
{
	if (!Watch_inited)
		Watch_static_init();
	Watch *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Watch_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	Watch_ctor(self, Title, Width, Height, Resizable, Bounds, BGColor, TopColor);
	return self;
}

/**
 * Creates a new window object.  This Flash-based class is mainly (only?) used by <code>FlxDebugger</code>.
 *
 * @param Title			The name of the window, displayed in the header bar.
 * @param Width			The initial width of the window.
 * @param Height		The initial height of the window.
 * @param Resizable		Whether you can change the size of the window with a drag handle.
 * @param Bounds		A rectangle indicating the valid screen area for the window.
 * @param BGColor		What color the window background should be, default is gray and transparent.
 * @param TopColor		What color the window header bar should be, default is black and transparent.
 */
void Watch_ctor(Watch *self, const char *Title, Number Width, Number Height, bool Resizable, Rectangle *Bounds, uint32_t BGColor, uint32_t TopColor)
{
	SUPER(FlxWindow_ctor((FlxWindow *)self, Title, Width, Height, Resizable, Bounds, BGColor, TopColor));
	AS3_STORE_FIELD(Sprite *, self, self->_names, Sprite_new());
	AS3_NN(Sprite *, self->_names)->x = 2;
	AS3_NN(Sprite *, self->_names)->y = 15;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_names);
	AS3_STORE_FIELD(Sprite *, self, self->_values, Sprite_new());
	AS3_NN(Sprite *, self->_values)->x = 2;
	AS3_NN(Sprite *, self->_values)->y = 15;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_values);
	AS3_STORE_FIELD(As3List *, self, self->_watching, List_new());
	self->editing = false;
	Watch_removeAll((Watch *)self);
}

/**
 * Clean up memory.
 */
void Watch_destroy(Watch *self)
{
	int32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_names);
	AS3_STORE_FIELD(Sprite *, self, self->_names, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_values);
	AS3_STORE_FIELD(Sprite *, self, self->_values, NULL);
	i = 0;
	l = List_length(AS3_NN(As3List *, self->_watching));
	while ((int64_t)i < (int64_t)l) {
		WatchEntry_destroy((WatchEntry *)(AS3_AS(any_to_inst((_t1 = self->_watching, _t2 = i++, List_get(_t1, _t2))), WatchEntry)));
	}
	AS3_STORE_FIELD(As3List *, self, self->_watching, NULL);
	SUPER(FlxWindow_destroy((FlxWindow *)self));
}

/**
 * Add a new variable to the watch window.
 * Has some simple code in place to prevent
 * accidentally watching the same variable twice.
 *
 * @param AnyObject		The <code>Object</code> containing the variable you want to track, e.g. this or Player.velocity.
 * @param VariableName	The <code>String</code> name of the variable you want to track, e.g. "width" or "x".
 * @param DisplayName	Optional <code>String</code> that can be displayed in the watch window instead of the basic class-name information.
 */
void Watch_add(Watch *self, Any AnyObject, const char *VariableName, const char *DisplayName)
{
	WatchEntry *watchEntry = NULL;
	int32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	/* Don't add repeats */
	i = 0;
	l = List_length(AS3_NN(As3List *, self->_watching));
	while ((int64_t)i < (int64_t)l) {
		watchEntry = AS3_AS(any_to_inst((_t1 = self->_watching, _t2 = i++, List_get(_t1, _t2))), WatchEntry);
		if ((any_eq(AS3_NN(WatchEntry *, watchEntry)->object, AnyObject)) && (as3_streq(AS3_NN(WatchEntry *, watchEntry)->field, VariableName))) {
			return;
		}
	}
	/* Good, no repeats, add away! */
	watchEntry = WatchEntry_new(((Number)(List_length(AS3_NN(As3List *, self->_watching))) * Watch_LINE_HEIGHT), ((Number)self->_width / 2), (((Number)self->_width / 2) - 10), AnyObject, VariableName, DisplayName);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self->_names, (DisplayObject *)AS3_NN(WatchEntry *, watchEntry)->nameDisplay);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self->_values, (DisplayObject *)AS3_NN(WatchEntry *, watchEntry)->valueDisplay);
	List_push(AS3_NN(As3List *, self->_watching), any_obj(watchEntry));
}

/**
 * Remove a variable from the watch window.
 *
 * @param AnyObject		The <code>Object</code> containing the variable you want to remove, e.g. this or Player.velocity.
 * @param VariableName	The <code>String</code> name of the variable you want to remove, e.g. "width" or "x".  If left null, this will remove all variables of that object.
 */
void Watch_remove(Watch *self, Any AnyObject, const char *VariableName)
{
	WatchEntry *watchEntry = NULL;
	int32_t i = 0;
	uint32_t l = 0;
	AS3_SELF(self);
	/* splice out the requested object */
	i = (int32_t)(uint32_t)(((int64_t)(List_length(AS3_NN(As3List *, self->_watching))) - 1));
	while (i >= 0) {
		watchEntry = AS3_ITEM_TO(WatchEntry *, List_get(self->_watching, i), List_getObj(self->_watching, i), &WatchEntry_class);
		if ((any_eq(AS3_NN(WatchEntry *, watchEntry)->object, AnyObject)) && ((((VariableName == NULL)) || (as3_streq(AS3_NN(WatchEntry *, watchEntry)->field, VariableName))))) {
			List_spliceDrop(AS3_NN(As3List *, self->_watching), i, 1, NULL);
			DisplayObjectContainer_removeChild((DisplayObjectContainer *)self->_names, (DisplayObject *)AS3_NN(WatchEntry *, watchEntry)->nameDisplay);
			DisplayObjectContainer_removeChild((DisplayObjectContainer *)self->_values, (DisplayObject *)AS3_NN(WatchEntry *, watchEntry)->valueDisplay);
			WatchEntry_destroy((WatchEntry *)watchEntry);
		}
		i--;
	}
	watchEntry = NULL;
	/* reset the display heights of the remaining objects */
	i = 0;
	l = List_length(AS3_NN(As3List *, self->_watching));
	while ((int64_t)i < (int64_t)l) {
		WatchEntry_setY((WatchEntry *)(AS3_AS(any_to_inst(List_get(self->_watching, i)), WatchEntry)), ((Number)i * Watch_LINE_HEIGHT));
		i++;
	}
}

/**
 * Remove everything from the watch window.
 */
void Watch_removeAll(Watch *self)
{
	WatchEntry *watchEntry = NULL;
	int32_t i = 0;
	uint32_t l = 0;
	AS3_SELF(self);
	i = 0;
	l = List_length(AS3_NN(As3List *, self->_watching));
	while ((int64_t)i < (int64_t)l) {
		watchEntry = AS3_ANY_TO(WatchEntry *, List_pop(AS3_NN(As3List *, self->_watching)), &WatchEntry_class);
		DisplayObjectContainer_removeChild((DisplayObjectContainer *)self->_names, (DisplayObject *)AS3_NN(WatchEntry *, watchEntry)->nameDisplay);
		DisplayObjectContainer_removeChild((DisplayObjectContainer *)self->_values, (DisplayObject *)AS3_NN(WatchEntry *, watchEntry)->valueDisplay);
		WatchEntry_destroy((WatchEntry *)watchEntry);
		i++;
	}
	List_setLength(self->_watching, 0, ANY_UNDEF);
}

/**
 * Update all the entries in the watch window.
 */
void Watch_update(Watch *self)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	self->editing = false;
	i = 0;
	l = List_length(AS3_NN(As3List *, self->_watching));
	while (i < l) {
		if (!(WatchEntry_updateValue((WatchEntry *)(AS3_AS(any_to_inst((_t1 = self->_watching, _t2 = i++, List_getU(_t1, _t2))), WatchEntry))))) {
			self->editing = true;
		}
	}
}

/**
 * Force any watch entries currently being edited to submit their changes.
 */
void Watch_submit(Watch *self)
{
	uint32_t i = 0;
	uint32_t l = 0;
	WatchEntry *watchEntry = NULL;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	l = List_length(AS3_NN(As3List *, self->_watching));
	while (i < l) {
		watchEntry = AS3_AS(any_to_inst((_t1 = self->_watching, _t2 = i++, List_getU(_t1, _t2))), WatchEntry);
		if (AS3_NN(WatchEntry *, watchEntry)->editing) {
			WatchEntry_submit((WatchEntry *)watchEntry);
		}
	}
	self->editing = false;
}

/**
 * Update the Flash shapes to match the new size, and reposition the header, shadow, and handle accordingly.
 * Also adjusts the width of the entries and stuff, and makes sure there is room for all the entries.
 */
void Watch_updateSize(Watch *self)
{
	int32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	if (self->_height < (((Number)(List_length(AS3_NN(As3List *, self->_watching))) * Watch_LINE_HEIGHT) + 17)) {
		self->_height = AS3_UINT((((Number)(List_length(AS3_NN(As3List *, self->_watching))) * Watch_LINE_HEIGHT) + 17));
	}
	SUPER(FlxWindow_updateSize((FlxWindow *)self));
	AS3_NN(Sprite *, self->_values)->x = (((Number)self->_width / 2) + 2);
	i = 0;
	l = List_length(AS3_NN(As3List *, self->_watching));
	while ((int64_t)i < (int64_t)l) {
		WatchEntry_updateWidth((WatchEntry *)(AS3_AS(any_to_inst((_t1 = self->_watching, _t2 = i++, List_get(_t1, _t2))), WatchEntry)), ((Number)self->_width / 2), (((Number)self->_width / 2) - 10));
	}
}

bool Watch_inited;
void Watch_static_init(void)
{
	if (Watch_inited)
		return;
	Watch_inited = true;
	FlxWindow_static_init();
}
