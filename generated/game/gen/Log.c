/* org/flixel/system/debug/Log.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t Log_MAX_LOG_LINES = 200;

static const GameVT Log_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.FlxWindow_destroy = (void *)Log_destroy,
	.FlxWindow_updateSize = (void *)Log_updateSize,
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
static const As3GcRef Log_gcRefs[] = {
	{(uint16_t)offsetof(Log, _listeners), 1},
	{(uint16_t)offsetof(Log, _dispatchTarget), 1},
	{(uint16_t)offsetof(Log, name), 0},
	{(uint16_t)offsetof(Log, _mask), 0},
	{(uint16_t)offsetof(Log, _maskOwner), 0},
	{(uint16_t)offsetof(Log, _parent), 0},
	{(uint16_t)offsetof(Log, loadedBy), 0},
	{(uint16_t)offsetof(Log, blendMode), 0},
	{(uint16_t)offsetof(Log, filters), 0},
	{(uint16_t)offsetof(Log, scrollRect), 0},
	{(uint16_t)offsetof(Log, opaqueBackground), 1},
	{(uint16_t)offsetof(Log, accessibilityProperties), 1},
	{(uint16_t)offsetof(Log, scale9Grid), 0},
	{(uint16_t)offsetof(Log, _clipBd), 0},
	{(uint16_t)offsetof(Log, _filterBd), 0},
	{(uint16_t)offsetof(Log, _cacheBd), 0},
	{(uint16_t)offsetof(Log, _ct), 0},
	{(uint16_t)offsetof(Log, focusRect), 1},
	{(uint16_t)offsetof(Log, contextMenu), 1},
	{(uint16_t)offsetof(Log, _children), 0},
	{(uint16_t)offsetof(Log, hitArea), 0},
	{(uint16_t)offsetof(Log, soundTransform), 1},
	{(uint16_t)offsetof(Log, _graphics), 0},
	{(uint16_t)offsetof(Log, minSize), 0},
	{(uint16_t)offsetof(Log, maxSize), 0},
	{(uint16_t)offsetof(Log, _bounds), 0},
	{(uint16_t)offsetof(Log, _background), 0},
	{(uint16_t)offsetof(Log, _header), 0},
	{(uint16_t)offsetof(Log, _shadow), 0},
	{(uint16_t)offsetof(Log, _title), 0},
	{(uint16_t)offsetof(Log, _handle), 0},
	{(uint16_t)offsetof(Log, _drag), 0},
	{(uint16_t)offsetof(Log, _text), 0},
	{(uint16_t)offsetof(Log, _lines), 0},
};
const As3Class Log_class = {
	"Log", &FlxWindow_class, NULL,
	.gvt = &Log_gvt,
	.gcRefs = Log_gcRefs,
	.gcRefCount = 34,
};

Log *Log_new(const char *Title, Number Width, Number Height, bool Resizable, Rectangle *Bounds, uint32_t BGColor, uint32_t TopColor)
{
	if (!Log_inited)
		Log_static_init();
	Log *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Log_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	Log_ctor(self, Title, Width, Height, Resizable, Bounds, BGColor, TopColor);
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
void Log_ctor(Log *self, const char *Title, Number Width, Number Height, bool Resizable, Rectangle *Bounds, uint32_t BGColor, uint32_t TopColor)
{
	TextField *_t1;
	TextFormat *_t2;
	SUPER(FlxWindow_ctor((FlxWindow *)self, Title, Width, Height, Resizable, Bounds, BGColor, TopColor));
	AS3_STORE_FIELD(TextField *, self, self->_text, TextField_new());
	AS3_NN(TextField *, self->_text)->x = 2;
	AS3_NN(TextField *, self->_text)->y = 15;
	TextField_set_multiline(self->_text, true);
	TextField_set_wordWrap(self->_text, true);
	AS3_NN(TextField *, self->_text)->selectable = true;
	_t1 = self->_text, TextField_set_defaultTextFormat(_t1, (_t2 = TextFormat_new("Courier", any_num(12), any_num(0xffffff), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL))));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_text);
	AS3_STORE_FIELD(As3List *, self, self->_lines, List_new());
}

/**
 * Clean up memory.
 */
void Log_destroy(Log *self)
{
	AS3_SELF(self);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_text);
	AS3_STORE_FIELD(TextField *, self, self->_text, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_lines, NULL);
	SUPER(FlxWindow_destroy((FlxWindow *)self));
}

/**
 * Adds a new line to the log window.
 *
 * @param Text		The line you want to add to the log window.
 */
void Log_add(Log *self, const char *Text)
{
	const char *newText = NULL;
	uint32_t i = 0;
	AS3_SELF(self);
	if ((int64_t)(List_length(AS3_NN(As3List *, self->_lines))) <= (int64_t)0) {
		TextField_set_text(self->_text, "");
	}
	List_push(AS3_NN(As3List *, self->_lines), any_str(Text));
	if (List_length(AS3_NN(As3List *, self->_lines)) > Log_MAX_LOG_LINES) {
		List_shift(AS3_NN(As3List *, self->_lines));
		newText = "";
		for (i = 0; i < List_length(AS3_NN(As3List *, self->_lines)); i++) {
			newText = AS3_CAT(newText, AS3_CAT(any_to_str(List_getU(self->_lines, i)), "\n"));
		}
		TextField_set_text(self->_text, newText);
	} else {
		TextField_appendText((TextField *)self->_text, AS3_CAT(Text, "\n"));
	}
	TextField_set_scrollV(self->_text, AS3_INT(V_DisplayObject_get_height(self->_text)));
}

/**
 * Adjusts the width and height of the text field accordingly.
 */
void Log_updateSize(Log *self)
{
	AS3_SELF(self);
	SUPER(FlxWindow_updateSize((FlxWindow *)self));
	V_DisplayObject_set_width(self->_text, (Number)(((int64_t)self->_width - 10)));
	V_DisplayObject_set_height(self->_text, (Number)(((int64_t)self->_height - 15)));
}

bool Log_inited;
void Log_static_init(void)
{
	if (Log_inited)
		return;
	Log_inited = true;
	FlxWindow_static_init();
}
