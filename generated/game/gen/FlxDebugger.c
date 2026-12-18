/* org/flixel/system/FlxDebugger.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxDebugger_gvt = {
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
static const As3GcRef FlxDebugger_gcRefs[] = {
	{(uint16_t)offsetof(FlxDebugger, _listeners), 1},
	{(uint16_t)offsetof(FlxDebugger, _dispatchTarget), 1},
	{(uint16_t)offsetof(FlxDebugger, name), 0},
	{(uint16_t)offsetof(FlxDebugger, _mask), 0},
	{(uint16_t)offsetof(FlxDebugger, _maskOwner), 0},
	{(uint16_t)offsetof(FlxDebugger, _parent), 0},
	{(uint16_t)offsetof(FlxDebugger, loadedBy), 0},
	{(uint16_t)offsetof(FlxDebugger, blendMode), 0},
	{(uint16_t)offsetof(FlxDebugger, filters), 0},
	{(uint16_t)offsetof(FlxDebugger, scrollRect), 0},
	{(uint16_t)offsetof(FlxDebugger, opaqueBackground), 1},
	{(uint16_t)offsetof(FlxDebugger, accessibilityProperties), 1},
	{(uint16_t)offsetof(FlxDebugger, scale9Grid), 0},
	{(uint16_t)offsetof(FlxDebugger, _clipBd), 0},
	{(uint16_t)offsetof(FlxDebugger, _filterBd), 0},
	{(uint16_t)offsetof(FlxDebugger, _cacheBd), 0},
	{(uint16_t)offsetof(FlxDebugger, _ct), 0},
	{(uint16_t)offsetof(FlxDebugger, focusRect), 1},
	{(uint16_t)offsetof(FlxDebugger, contextMenu), 1},
	{(uint16_t)offsetof(FlxDebugger, _children), 0},
	{(uint16_t)offsetof(FlxDebugger, hitArea), 0},
	{(uint16_t)offsetof(FlxDebugger, soundTransform), 1},
	{(uint16_t)offsetof(FlxDebugger, _graphics), 0},
	{(uint16_t)offsetof(FlxDebugger, perf), 0},
	{(uint16_t)offsetof(FlxDebugger, log_), 0},
	{(uint16_t)offsetof(FlxDebugger, watch), 0},
	{(uint16_t)offsetof(FlxDebugger, vcr), 0},
	{(uint16_t)offsetof(FlxDebugger, vis), 0},
	{(uint16_t)offsetof(FlxDebugger, _screen), 0},
};
const As3Class FlxDebugger_class = {
	"FlxDebugger", &Sprite_class, NULL,
	.gvt = &FlxDebugger_gvt,
	.gcRefs = FlxDebugger_gcRefs,
	.gcRefCount = 29,
};

FlxDebugger *FlxDebugger_new(Number Width, Number Height)
{
	if (!FlxDebugger_inited)
		FlxDebugger_static_init();
	FlxDebugger *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxDebugger_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	FlxDebugger_ctor(self, Width, Height);
	return self;
}

/**
 * Instantiates the debugger overlay.
 *
 * @param Width		The width of the screen.
 * @param Height	The height of the screen.
 */
void FlxDebugger_ctor(FlxDebugger *self, Number Width, Number Height)
{
	TextField *txt = NULL;
	const char *str = NULL;
	Rectangle *screenBounds = NULL;
	TextField *_t1;
	TextFormat *_t2;
	SUPER(Sprite_ctor((Sprite *)self));
	self->visible = false;
	self->hasMouse = false;
	AS3_STORE_FIELD(Point *, self, self->_screen, Point_alloc(Width, Height));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)Bitmap_new(BitmapData_new(AS3_INT(Width), 15, true, AS3_UINT(0x7f000000)), "auto", false));
	txt = TextField_new();
	AS3_NN(TextField *, txt)->x = 2;
	V_DisplayObject_set_width(txt, 160);
	V_DisplayObject_set_height(txt, 16);
	AS3_NN(TextField *, txt)->selectable = false;
	TextField_set_multiline(txt, false);
	_t1 = txt, TextField_set_defaultTextFormat(_t1, (_t2 = TextFormat_new("Courier", any_num(12), any_num(0xffffff), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL))));
	str = FlxG_getLibraryName();
	if (FlxG_debug) {
		str = AS3_CAT(str, " [debug]");
	} else {
		str = AS3_CAT(str, " [release]");
	}
	TextField_set_text(txt, str);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)txt);
	self->_gutter = 8;
	screenBounds = Rectangle_alloc((Number)(self->_gutter), (15 + ((Number)self->_gutter / 2)), (self->_screen->x - ((Number)self->_gutter * 2)), ((self->_screen->y - (self->_gutter * 1.5)) - 15));
	AS3_STORE_FIELD(Log *, self, self->log_, Log_new("log", 0, 0, true, screenBounds, AS3_UINT(0x7f7f7f7f), AS3_UINT(0x7f000000)));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->log_);
	AS3_STORE_FIELD(Watch *, self, self->watch, Watch_new("watch", 0, 0, true, screenBounds, AS3_UINT(0x7f7f7f7f), AS3_UINT(0x7f000000)));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->watch);
	AS3_STORE_FIELD(Perf *, self, self->perf, Perf_new("stats", 0, 0, false, screenBounds, AS3_UINT(0x7f7f7f7f), AS3_UINT(0x7f000000)));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->perf);
	AS3_STORE_FIELD(VCR *, self, self->vcr, VCR_new());
	AS3_NN(VCR *, self->vcr)->x = ((Number)((Width - ((Number)(V_DisplayObject_get_width(self->vcr)) / 2))) / 2);
	AS3_NN(VCR *, self->vcr)->y = 2;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->vcr);
	AS3_STORE_FIELD(Vis *, self, self->vis, Vis_new());
	AS3_NN(Vis *, self->vis)->x = ((Width - V_DisplayObject_get_width(self->vis)) - 4);
	AS3_NN(Vis *, self->vis)->y = 2;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->vis);
	FlxDebugger_setLayout((FlxDebugger *)self, FlxG_DEBUGGER_STANDARD);
	/* Should help with fake mouse focus type behavior */
	V_EventDispatcher_addEventListener(self, MouseEvent_MOUSE_OVER, any_fn(self, (void *)FlxDebugger_onMouseOver), false, 0, false);
	V_EventDispatcher_addEventListener(self, MouseEvent_MOUSE_OUT, any_fn(self, (void *)FlxDebugger_onMouseOut), false, 0, false);
}

/**
 * Clean up memory.
 */
void FlxDebugger_destroy(FlxDebugger *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(Point *, self, self->_screen, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->log_);
	V_FlxWindow_destroy(self->log_);
	AS3_STORE_FIELD(Log *, self, self->log_, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->watch);
	V_FlxWindow_destroy(self->watch);
	AS3_STORE_FIELD(Watch *, self, self->watch, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->perf);
	V_FlxWindow_destroy(self->perf);
	AS3_STORE_FIELD(Perf *, self, self->perf, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->vcr);
	VCR_destroy((VCR *)self->vcr);
	AS3_STORE_FIELD(VCR *, self, self->vcr, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->vis);
	Vis_destroy((Vis *)self->vis);
	AS3_STORE_FIELD(Vis *, self, self->vis, NULL);
	V_EventDispatcher_removeEventListener(self, MouseEvent_MOUSE_OVER, any_fn(self, (void *)FlxDebugger_onMouseOver), false);
	V_EventDispatcher_removeEventListener(self, MouseEvent_MOUSE_OUT, any_fn(self, (void *)FlxDebugger_onMouseOut), false);
}

/**
 * Mouse handler that helps with fake "mouse focus" type behavior.
 *
 * @param	E	Flash mouse event.
 */
void FlxDebugger_onMouseOver(FlxDebugger *self, MouseEvent *E)
{
	AS3_SELF(self);
	self->hasMouse = true;
}

/**
 * Mouse handler that helps with fake "mouse focus" type behavior.
 *
 * @param	E	Flash mouse event.
 */
void FlxDebugger_onMouseOut(FlxDebugger *self, MouseEvent *E)
{
	AS3_SELF(self);
	self->hasMouse = false;
}

/**
 * Rearrange the debugger windows using one of the constants specified in FlxG.
 *
 * @param	Layout		The layout style for the debugger windows, e.g. <code>FlxG.DEBUGGER_MICRO</code>.
 */
void FlxDebugger_setLayout(FlxDebugger *self, uint32_t Layout)
{
	AS3_SELF(self);
	self->_layout = Layout;
	FlxDebugger_resetLayout((FlxDebugger *)self);
}

/**
 * Forces the debugger windows to reset to the last specified layout.
 * The default layout is <code>FlxG.DEBUGGER_STANDARD</code>.
 */
void FlxDebugger_resetLayout(FlxDebugger *self)
{
	int _s1;
	uint32_t _t2;
	AS3_SELF(self);
	_t2 = self->_layout;
	_s1 = (_t2 == FlxG_DEBUGGER_MICRO) ? 0 : (_t2 == FlxG_DEBUGGER_BIG) ? 1 : (_t2 == FlxG_DEBUGGER_TOP) ? 2 : (_t2 == FlxG_DEBUGGER_LEFT) ? 3 : (_t2 == FlxG_DEBUGGER_RIGHT) ? 4 : (_t2 == FlxG_DEBUGGER_STANDARD) ? 5 : 6;
	switch (_s1) {
	case 0:
		FlxWindow_resize((FlxWindow *)self->log_, ((Number)self->_screen->x / 4), 68);
		FlxWindow_reposition((FlxWindow *)self->log_, 0, self->_screen->y);
		FlxWindow_resize((FlxWindow *)self->watch, ((Number)self->_screen->x / 4), 68);
		FlxWindow_reposition((FlxWindow *)self->watch, self->_screen->x, self->_screen->y);
		FlxWindow_reposition((FlxWindow *)self->perf, self->_screen->x, 0);
		break;
	case 1:
		FlxWindow_resize((FlxWindow *)self->log_, ((Number)((self->_screen->x - ((Number)self->_gutter * 3))) / 2), ((Number)self->_screen->y / 2));
		FlxWindow_reposition((FlxWindow *)self->log_, 0, self->_screen->y);
		FlxWindow_resize((FlxWindow *)self->watch, ((Number)((self->_screen->x - ((Number)self->_gutter * 3))) / 2), ((Number)self->_screen->y / 2));
		FlxWindow_reposition((FlxWindow *)self->watch, self->_screen->x, self->_screen->y);
		FlxWindow_reposition((FlxWindow *)self->perf, self->_screen->x, 0);
		break;
	case 2:
		FlxWindow_resize((FlxWindow *)self->log_, ((Number)((self->_screen->x - ((Number)self->_gutter * 3))) / 2), ((Number)self->_screen->y / 4));
		FlxWindow_reposition((FlxWindow *)self->log_, 0, 0);
		FlxWindow_resize((FlxWindow *)self->watch, ((Number)((self->_screen->x - ((Number)self->_gutter * 3))) / 2), ((Number)self->_screen->y / 4));
		FlxWindow_reposition((FlxWindow *)self->watch, self->_screen->x, 0);
		FlxWindow_reposition((FlxWindow *)self->perf, self->_screen->x, self->_screen->y);
		break;
	case 3:
		FlxWindow_resize((FlxWindow *)self->log_, ((Number)self->_screen->x / 3), ((Number)(((self->_screen->y - 15) - (self->_gutter * 2.5))) / 2));
		FlxWindow_reposition((FlxWindow *)self->log_, 0, 0);
		FlxWindow_resize((FlxWindow *)self->watch, ((Number)self->_screen->x / 3), ((Number)(((self->_screen->y - 15) - (self->_gutter * 2.5))) / 2));
		FlxWindow_reposition((FlxWindow *)self->watch, 0, self->_screen->y);
		FlxWindow_reposition((FlxWindow *)self->perf, self->_screen->x, 0);
		break;
	case 4:
		FlxWindow_resize((FlxWindow *)self->log_, ((Number)self->_screen->x / 3), ((Number)(((self->_screen->y - 15) - (self->_gutter * 2.5))) / 2));
		FlxWindow_reposition((FlxWindow *)self->log_, self->_screen->x, 0);
		FlxWindow_resize((FlxWindow *)self->watch, ((Number)self->_screen->x / 3), ((Number)(((self->_screen->y - 15) - (self->_gutter * 2.5))) / 2));
		FlxWindow_reposition((FlxWindow *)self->watch, self->_screen->x, self->_screen->y);
		FlxWindow_reposition((FlxWindow *)self->perf, 0, 0);
		break;
	case 5:
	case 6:
		FlxWindow_resize((FlxWindow *)self->log_, ((Number)((self->_screen->x - ((Number)self->_gutter * 3))) / 2), ((Number)self->_screen->y / 4));
		FlxWindow_reposition((FlxWindow *)self->log_, 0, self->_screen->y);
		FlxWindow_resize((FlxWindow *)self->watch, ((Number)((self->_screen->x - ((Number)self->_gutter * 3))) / 2), ((Number)self->_screen->y / 4));
		FlxWindow_reposition((FlxWindow *)self->watch, self->_screen->x, self->_screen->y);
		FlxWindow_reposition((FlxWindow *)self->perf, self->_screen->x, 0);
		break;
		;
	}
}

bool FlxDebugger_inited;
void FlxDebugger_static_init(void)
{
	if (FlxDebugger_inited)
		return;
	FlxDebugger_inited = true;
	Sprite_static_init();
}
