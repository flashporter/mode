/* org/flixel/system/debug/Perf.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Perf_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.FlxWindow_destroy = (void *)Perf_destroy,
	.FlxWindow_updateSize = (void *)FlxWindow_updateSize,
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
static const As3GcRef Perf_gcRefs[] = {
	{(uint16_t)offsetof(Perf, _listeners), 1},
	{(uint16_t)offsetof(Perf, _dispatchTarget), 1},
	{(uint16_t)offsetof(Perf, name), 0},
	{(uint16_t)offsetof(Perf, _mask), 0},
	{(uint16_t)offsetof(Perf, _maskOwner), 0},
	{(uint16_t)offsetof(Perf, _parent), 0},
	{(uint16_t)offsetof(Perf, loadedBy), 0},
	{(uint16_t)offsetof(Perf, blendMode), 0},
	{(uint16_t)offsetof(Perf, filters), 0},
	{(uint16_t)offsetof(Perf, scrollRect), 0},
	{(uint16_t)offsetof(Perf, opaqueBackground), 1},
	{(uint16_t)offsetof(Perf, accessibilityProperties), 1},
	{(uint16_t)offsetof(Perf, scale9Grid), 0},
	{(uint16_t)offsetof(Perf, _clipBd), 0},
	{(uint16_t)offsetof(Perf, _cacheBd), 0},
	{(uint16_t)offsetof(Perf, _ct), 0},
	{(uint16_t)offsetof(Perf, focusRect), 1},
	{(uint16_t)offsetof(Perf, contextMenu), 1},
	{(uint16_t)offsetof(Perf, _children), 0},
	{(uint16_t)offsetof(Perf, hitArea), 0},
	{(uint16_t)offsetof(Perf, soundTransform), 1},
	{(uint16_t)offsetof(Perf, _graphics), 0},
	{(uint16_t)offsetof(Perf, minSize), 0},
	{(uint16_t)offsetof(Perf, maxSize), 0},
	{(uint16_t)offsetof(Perf, _bounds), 0},
	{(uint16_t)offsetof(Perf, _background), 0},
	{(uint16_t)offsetof(Perf, _header), 0},
	{(uint16_t)offsetof(Perf, _shadow), 0},
	{(uint16_t)offsetof(Perf, _title), 0},
	{(uint16_t)offsetof(Perf, _handle), 0},
	{(uint16_t)offsetof(Perf, _drag), 0},
	{(uint16_t)offsetof(Perf, _text), 0},
	{(uint16_t)offsetof(Perf, _flixelUpdate), 0},
	{(uint16_t)offsetof(Perf, _flixelDraw), 0},
	{(uint16_t)offsetof(Perf, _flash), 0},
	{(uint16_t)offsetof(Perf, _activeObject), 0},
	{(uint16_t)offsetof(Perf, _visibleObject), 0},
};
const As3Class Perf_class = {
	"Perf", &FlxWindow_class, NULL,
	.gvt = &Perf_gvt,
	.gcRefs = Perf_gcRefs,
	.gcRefCount = 37,
};

Perf *Perf_new(const char *Title, Number Width, Number Height, bool Resizable, Rectangle *Bounds, uint32_t BGColor, uint32_t TopColor)
{
	if (!Perf_inited)
		Perf_static_init();
	Perf *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Perf_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	Perf_ctor(self, Title, Width, Height, Resizable, Bounds, BGColor, TopColor);
	return self;
}

/**
 * Creates flashPlayerFramerate new window object.  This Flash-based class is mainly (only?) used by <code>FlxDebugger</code>.
 *
 * @param Title			The name of the window, displayed in the header bar.
 * @param Width			The initial width of the window.
 * @param Height		The initial height of the window.
 * @param Resizable		Whether you can change the size of the window with flashPlayerFramerate drag handle.
 * @param Bounds		A rectangle indicating the valid screen area for the window.
 * @param BGColor		What color the window background should be, default is gray and transparent.
 * @param TopColor		What color the window header bar should be, default is black and transparent.
 */
void Perf_ctor(Perf *self, const char *Title, Number Width, Number Height, bool Resizable, Rectangle *Bounds, uint32_t BGColor, uint32_t TopColor)
{
	TextField *_t1;
	TextFormat *_t2;
	SUPER(FlxWindow_ctor((FlxWindow *)self, Title, Width, Height, Resizable, Bounds, BGColor, TopColor));
	FlxWindow_resize((FlxWindow *)self, 90, 66);
	self->_lastTime = 0;
	self->_updateTimer = 0;
	AS3_STORE_FIELD(TextField *, self, self->_text, TextField_new());
	V_DisplayObject_set_width(self->_text, (Number)(self->_width));
	AS3_NN(TextField *, self->_text)->x = 2;
	AS3_NN(TextField *, self->_text)->y = 15;
	TextField_set_multiline(self->_text, true);
	TextField_set_wordWrap(self->_text, true);
	AS3_NN(TextField *, self->_text)->selectable = true;
	_t1 = self->_text, TextField_set_defaultTextFormat(_t1, (_t2 = TextFormat_new("Courier", any_num(12), any_num(0xffffff), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL))));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_text);
	AS3_STORE_FIELD(As3List *, self, self->_flixelUpdate, List_newLength(32));
	self->_flixelUpdateMarker = 0;
	AS3_STORE_FIELD(As3List *, self, self->_flixelDraw, List_newLength(32));
	self->_flixelDrawMarker = 0;
	AS3_STORE_FIELD(As3List *, self, self->_flash, List_newLength(32));
	self->_flashMarker = 0;
	AS3_STORE_FIELD(As3List *, self, self->_activeObject, List_newLength(32));
	self->_objectMarker = 0;
	AS3_STORE_FIELD(As3List *, self, self->_visibleObject, List_newLength(32));
	self->_visibleObjectMarker = 0;
}

/**
 * Clean up memory.
 */
void Perf_destroy(Perf *self)
{
	AS3_SELF(self);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_text);
	AS3_STORE_FIELD(TextField *, self, self->_text, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_flixelUpdate, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_flixelDraw, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_flash, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_activeObject, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_visibleObject, NULL);
	SUPER(FlxWindow_destroy((FlxWindow *)self));
}

/**
 * Called each frame, but really only updates once every second or so, to save on performance.
 * Takes all the data in the accumulators and parses it into useful performance data.
 */
void Perf_update(Perf *self)
{
	int32_t time_ = 0;
	int32_t elapsed = 0;
	uint32_t updateEvery = 0;
	uint32_t i = 0;
	const char *output = NULL;
	Number flashPlayerFramerate = NAN;
	uint32_t updateTime = 0;
	uint32_t activeCount = 0;
	uint32_t te = 0;
	uint32_t drawTime = 0;
	uint32_t visibleCount = 0;
	As3List *_t1;
	uint32_t _t2;
	Number _t3;
	As3List *_t4;
	uint32_t _t5;
	uint32_t _t6;
	As3List *_t7;
	uint32_t _t8;
	uint32_t _t9;
	As3List *_t10;
	uint32_t _t11;
	uint32_t _t12;
	As3List *_t13;
	uint32_t _t14;
	uint32_t _t15;
	AS3_SELF(self);
	time_ = as3_getTimer();
	elapsed = (int32_t)(uint32_t)(((int64_t)time_ - self->_lastTime));
	updateEvery = 500;
	if ((int64_t)elapsed > (int64_t)updateEvery) {
		elapsed = (int32_t)(updateEvery);
	}
	self->_lastTime = time_;
	self->_updateTimer += elapsed;
	if ((int64_t)self->_updateTimer > (int64_t)updateEvery) {
		output = "";
		flashPlayerFramerate = 0;
		i = 0;
		while (i < self->_flashMarker) {
			flashPlayerFramerate = any_to_num((_t3 = flashPlayerFramerate, any_add(any_num(_t3), (_t1 = self->_flash, _t2 = i++, List_get(_t1, (int32_t)(_t2))))));
		}
		flashPlayerFramerate /= self->_flashMarker;
		output = AS3_CAT(output, AS3_CAT(as3_num_str(AS3_UINT(((Number)1 / (((Number)flashPlayerFramerate / 1000))))), "/", as3_num_str(FlxG_get_flashFramerate()), "fps\n"));
		output = AS3_CAT(output, AS3_CAT(as3_num_str(as3_str_num(as3_num_toFixed(((System_get_totalMemory() * 0.000000954)), 2))), "MB\n"));
		updateTime = 0;
		i = 0;
		while (i < self->_flixelUpdateMarker) {
			updateTime = AS3_UINT(any_to_num((_t6 = updateTime, any_add(any_num(_t6), (_t4 = self->_flixelUpdate, _t5 = i++, List_get(_t4, (int32_t)(_t5)))))));
		}
		activeCount = 0;
		te = 0;
		i = 0;
		while (i < self->_objectMarker) {
			activeCount = AS3_UINT(any_to_num(any_add(any_num(activeCount), List_get(self->_activeObject, (int32_t)(i)))));
			visibleCount = AS3_UINT(any_to_num((_t9 = visibleCount, any_add(any_num(_t9), (_t7 = self->_visibleObject, _t8 = i++, List_get(_t7, (int32_t)(_t8)))))));
		}
		activeCount = AS3_UINT(((Number)activeCount / self->_objectMarker));
		output = AS3_CAT(output, AS3_CAT("U:", as3_num_str(activeCount), " ", as3_num_str(AS3_UINT(((Number)updateTime / self->_flixelDrawMarker))), "ms\n"));
		drawTime = 0;
		i = 0;
		while (i < self->_flixelDrawMarker) {
			drawTime = AS3_UINT(any_to_num((_t12 = drawTime, any_add(any_num(_t12), (_t10 = self->_flixelDraw, _t11 = i++, List_get(_t10, (int32_t)(_t11)))))));
		}
		visibleCount = 0;
		i = 0;
		while (i < self->_visibleObjectMarker) {
			visibleCount = AS3_UINT(any_to_num((_t15 = visibleCount, any_add(any_num(_t15), (_t13 = self->_visibleObject, _t14 = i++, List_get(_t13, (int32_t)(_t14)))))));
		}
		visibleCount = AS3_UINT(((Number)visibleCount / self->_visibleObjectMarker));
		output = AS3_CAT(output, AS3_CAT("D:", as3_num_str(visibleCount), " ", as3_num_str(AS3_UINT(((Number)drawTime / self->_flixelDrawMarker))), "ms"));
		TextField_set_text(self->_text, output);
		self->_flixelUpdateMarker = 0;
		self->_flixelDrawMarker = 0;
		self->_flashMarker = 0;
		self->_objectMarker = 0;
		self->_visibleObjectMarker = 0;
		self->_updateTimer = (int32_t)(uint32_t)(((int64_t)self->_updateTimer - updateEvery));
	}
}

/**
 * Keep track of how long updates take.
 *
 * @param Time	How long this update took.
 */
void Perf_flixelUpdate(Perf *self, int32_t Time)
{
	As3List *_t1;
	uint32_t _t2;
	int32_t _t3;
	AS3_SELF(self);
	_t1 = self->_flixelUpdate, _t2 = self->_flixelUpdateMarker++, _t3 = Time, List_set(_t1, (int32_t)(_t2), any_num(_t3));
}

/**
 * Keep track of how long renders take.
 *
 * @param	Time	How long this render took.
 */
void Perf_flixelDraw(Perf *self, int32_t Time)
{
	As3List *_t1;
	uint32_t _t2;
	int32_t _t3;
	AS3_SELF(self);
	_t1 = self->_flixelDraw, _t2 = self->_flixelDrawMarker++, _t3 = Time, List_set(_t1, (int32_t)(_t2), any_num(_t3));
}

/**
 * Keep track of how long the Flash player and browser take.
 *
 * @param Time	How long Flash/browser took.
 */
void Perf_flash(Perf *self, int32_t Time)
{
	As3List *_t1;
	uint32_t _t2;
	int32_t _t3;
	AS3_SELF(self);
	_t1 = self->_flash, _t2 = self->_flashMarker++, _t3 = Time, List_set(_t1, (int32_t)(_t2), any_num(_t3));
}

/**
 * Keep track of how many objects were updated.
 *
 * @param Count	How many objects were updated.
 */
void Perf_activeObjects(Perf *self, int32_t Count)
{
	As3List *_t1;
	uint32_t _t2;
	int32_t _t3;
	AS3_SELF(self);
	_t1 = self->_activeObject, _t2 = self->_objectMarker++, _t3 = Count, List_set(_t1, (int32_t)(_t2), any_num(_t3));
}

/**
 * Keep track of how many objects were updated.
 *
 * @param Count	How many objects were updated.
 */
void Perf_visibleObjects(Perf *self, int32_t Count)
{
	As3List *_t1;
	uint32_t _t2;
	int32_t _t3;
	AS3_SELF(self);
	_t1 = self->_visibleObject, _t2 = self->_visibleObjectMarker++, _t3 = Count, List_set(_t1, (int32_t)(_t2), any_num(_t3));
}

bool Perf_inited;
void Perf_static_init(void)
{
	if (Perf_inited)
		return;
	Perf_inited = true;
	FlxWindow_static_init();
}
