/* org/flixel/system/FlxWindow.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char FlxWindow_ImgHandle[] = "org/flixel/data/handle.png";
static const GameVT FlxWindow_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.FlxWindow_destroy = (void *)FlxWindow_destroy,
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
static const As3GcRef FlxWindow_gcRefs[] = {
	{(uint16_t)offsetof(FlxWindow, _listeners), 1},
	{(uint16_t)offsetof(FlxWindow, _dispatchTarget), 1},
	{(uint16_t)offsetof(FlxWindow, name), 0},
	{(uint16_t)offsetof(FlxWindow, _mask), 0},
	{(uint16_t)offsetof(FlxWindow, _maskOwner), 0},
	{(uint16_t)offsetof(FlxWindow, _parent), 0},
	{(uint16_t)offsetof(FlxWindow, loadedBy), 0},
	{(uint16_t)offsetof(FlxWindow, blendMode), 0},
	{(uint16_t)offsetof(FlxWindow, filters), 0},
	{(uint16_t)offsetof(FlxWindow, scrollRect), 0},
	{(uint16_t)offsetof(FlxWindow, opaqueBackground), 1},
	{(uint16_t)offsetof(FlxWindow, accessibilityProperties), 1},
	{(uint16_t)offsetof(FlxWindow, scale9Grid), 0},
	{(uint16_t)offsetof(FlxWindow, _clipBd), 0},
	{(uint16_t)offsetof(FlxWindow, _filterBd), 0},
	{(uint16_t)offsetof(FlxWindow, _cacheBd), 0},
	{(uint16_t)offsetof(FlxWindow, _ct), 0},
	{(uint16_t)offsetof(FlxWindow, focusRect), 1},
	{(uint16_t)offsetof(FlxWindow, contextMenu), 1},
	{(uint16_t)offsetof(FlxWindow, _children), 0},
	{(uint16_t)offsetof(FlxWindow, hitArea), 0},
	{(uint16_t)offsetof(FlxWindow, soundTransform), 1},
	{(uint16_t)offsetof(FlxWindow, _graphics), 0},
	{(uint16_t)offsetof(FlxWindow, minSize), 0},
	{(uint16_t)offsetof(FlxWindow, maxSize), 0},
	{(uint16_t)offsetof(FlxWindow, _bounds), 0},
	{(uint16_t)offsetof(FlxWindow, _background), 0},
	{(uint16_t)offsetof(FlxWindow, _header), 0},
	{(uint16_t)offsetof(FlxWindow, _shadow), 0},
	{(uint16_t)offsetof(FlxWindow, _title), 0},
	{(uint16_t)offsetof(FlxWindow, _handle), 0},
	{(uint16_t)offsetof(FlxWindow, _drag), 0},
};
const As3Class FlxWindow_class = {
	"FlxWindow", &Sprite_class, NULL,
	.gvt = &FlxWindow_gvt,
	.gcRefs = FlxWindow_gcRefs,
	.gcRefCount = 32,
};

FlxWindow *FlxWindow_new(const char *Title, Number Width, Number Height, bool Resizable, Rectangle *Bounds, uint32_t BGColor, uint32_t TopColor)
{
	if (!FlxWindow_inited)
		FlxWindow_static_init();
	FlxWindow *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxWindow_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	FlxWindow_ctor(self, Title, Width, Height, Resizable, Bounds, BGColor, TopColor);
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
void FlxWindow_ctor(FlxWindow *self, const char *Title, Number Width, Number Height, bool Resizable, Rectangle *Bounds, uint32_t BGColor, uint32_t TopColor)
{
	TextField *_t1;
	TextFormat *_t2;
	SUPER(Sprite_ctor((Sprite *)self));
	self->_width = AS3_UINT(Width);
	self->_height = AS3_UINT(Height);
	AS3_STORE_FIELD(Rectangle *, self, self->_bounds, Bounds);
	AS3_STORE_FIELD(Point *, self, self->minSize, Point_alloc(50, 30));
	if (self->_bounds != NULL) {
		AS3_STORE_FIELD(Point *, self, self->maxSize, Point_alloc(self->_bounds->width, self->_bounds->height));
	} else {
		AS3_STORE_FIELD(Point *, self, self->maxSize, Point_alloc(1.7976931348623157e+308, 1.7976931348623157e+308));
	}
	AS3_STORE_FIELD(Point *, self, self->_drag, Point_alloc(0, 0));
	self->_resizable = Resizable;
	AS3_STORE_FIELD(Bitmap *, self, self->_shadow, Bitmap_new(BitmapData_new(1, 2, true, 0xff000000u), "auto", false));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_shadow);
	AS3_STORE_FIELD(Bitmap *, self, self->_background, Bitmap_new(BitmapData_new(1, 1, true, BGColor), "auto", false));
	AS3_NN(Bitmap *, self->_background)->y = 15;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_background);
	AS3_STORE_FIELD(Bitmap *, self, self->_header, Bitmap_new(BitmapData_new(1, 15, true, TopColor), "auto", false));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_header);
	AS3_STORE_FIELD(TextField *, self, self->_title, TextField_new());
	AS3_NN(TextField *, self->_title)->x = 2;
	V_DisplayObject_set_height(self->_title, 16);
	AS3_NN(TextField *, self->_title)->selectable = false;
	TextField_set_multiline(self->_title, false);
	_t1 = self->_title, TextField_set_defaultTextFormat(_t1, (_t2 = TextFormat_new("Courier", any_num(12), any_num(0xffffff), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL))));
	TextField_set_text(self->_title, Title);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_title);
	if (self->_resizable) {
		AS3_STORE_FIELD(Bitmap *, self, self->_handle, AS3_ANY_TO(Bitmap *, Embed_object(FlxWindow_ImgHandle), &Bitmap_class));
		DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_handle);
	}
	if ((((int64_t)self->_width != (int64_t)0)) || (((int64_t)self->_height != (int64_t)0))) {
		V_FlxWindow_updateSize(self);
	}
	FlxWindow_bound((FlxWindow *)self);
	V_EventDispatcher_addEventListener(self, Event_ENTER_FRAME, any_fn(self, (void *)FlxWindow_init), false, 0, false);
}

/**
 * Clean up memory.
 */
void FlxWindow_destroy(FlxWindow *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(Point *, self, self->minSize, NULL);
	AS3_STORE_FIELD(Point *, self, self->maxSize, NULL);
	AS3_STORE_FIELD(Rectangle *, self, self->_bounds, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_shadow);
	AS3_STORE_FIELD(Bitmap *, self, self->_shadow, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_background);
	AS3_STORE_FIELD(Bitmap *, self, self->_background, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_header);
	AS3_STORE_FIELD(Bitmap *, self, self->_header, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_title);
	AS3_STORE_FIELD(TextField *, self, self->_title, NULL);
	if (self->_handle != NULL) {
		DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_handle);
	}
	AS3_STORE_FIELD(Bitmap *, self, self->_handle, NULL);
	AS3_STORE_FIELD(Point *, self, self->_drag, NULL);
}

/**
 * Resize the window.  Subject to pre-specified minimums, maximums, and bounding rectangles.
 *
 * @param Width		How wide to make the window.
 * @param Height	How tall to make the window.
 */
void FlxWindow_resize(FlxWindow *self, Number Width, Number Height)
{
	AS3_SELF(self);
	self->_width = AS3_UINT(Width);
	self->_height = AS3_UINT(Height);
	V_FlxWindow_updateSize(self);
}

/**
 * Change the position of the window.  Subject to pre-specified bounding rectangles.
 *
 * @param X		Desired X position of top left corner of the window.
 * @param Y		Desired Y position of top left corner of the window.
 */
void FlxWindow_reposition(FlxWindow *self, Number X, Number Y)
{
	AS3_SELF(self);
	self->x = X;
	self->y = Y;
	FlxWindow_bound((FlxWindow *)self);
}

/* ***EVENT HANDLERS*** // */
/**
 * Used to set up basic mouse listeners.
 *
 * @param E		Flash event.
 */
void FlxWindow_init(FlxWindow *self, Event *E)
{
	AS3_SELF(self);
	if (DisplayObject_get_root((DisplayObject *)self) == NULL) {
		return;
	}
	V_EventDispatcher_removeEventListener(self, Event_ENTER_FRAME, any_fn(self, (void *)FlxWindow_init), false);
	V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), MouseEvent_MOUSE_MOVE, any_fn(self, (void *)FlxWindow_onMouseMove), false, 0, false);
	V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), MouseEvent_MOUSE_DOWN, any_fn(self, (void *)FlxWindow_onMouseDown), false, 0, false);
	V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), MouseEvent_MOUSE_UP, any_fn(self, (void *)FlxWindow_onMouseUp), false, 0, false);
}

/**
 * Mouse movement handler.  Figures out if mouse is over handle or header bar or what.
 *
 * @param E		Flash mouse event.
 */
void FlxWindow_onMouseMove(FlxWindow *self, MouseEvent *E)
{
	AS3_SELF(self);
	if (self->_dragging) {
		/* user is moving the window around */
		self->_overHeader = true;
		FlxWindow_reposition((FlxWindow *)self, (DisplayObject_get_mouseX((DisplayObject *)DisplayObject_get_parent((DisplayObject *)self)) - self->_drag->x), (DisplayObject_get_mouseY((DisplayObject *)DisplayObject_get_parent((DisplayObject *)self)) - self->_drag->y));
	} else if (self->_resizing) {
		self->_overHandle = true;
		FlxWindow_resize((FlxWindow *)self, (DisplayObject_get_mouseX((DisplayObject *)self) - self->_drag->x), (DisplayObject_get_mouseY((DisplayObject *)self) - self->_drag->y));
	} else if (((((DisplayObject_get_mouseX((DisplayObject *)self) >= 0)) && ((DisplayObject_get_mouseX((DisplayObject *)self) <= self->_width))) && ((DisplayObject_get_mouseY((DisplayObject *)self) >= 0))) && ((DisplayObject_get_mouseY((DisplayObject *)self) <= self->_height))) {
		/* not dragging, mouse is over the window */
		self->_overHeader = (((DisplayObject_get_mouseX((DisplayObject *)self) <= V_DisplayObject_get_width(self->_header))) && ((DisplayObject_get_mouseY((DisplayObject *)self) <= V_DisplayObject_get_height(self->_header))));
		if (self->_resizable) {
			self->_overHandle = (((DisplayObject_get_mouseX((DisplayObject *)self) >= (self->_width - V_DisplayObject_get_width(self->_handle)))) && ((DisplayObject_get_mouseY((DisplayObject *)self) >= (self->_height - V_DisplayObject_get_height(self->_handle)))));
		}
	} else {
		/* not dragging, mouse is NOT over window */
		self->_overHandle = (self->_overHeader = false);
	}
	FlxWindow_updateGUI((FlxWindow *)self);
}

/**
 * Figure out if window is being repositioned (clicked on header) or resized (clicked on handle).
 *
 * @param E		Flash mouse event.
 */
void FlxWindow_onMouseDown(FlxWindow *self, MouseEvent *E)
{
	AS3_SELF(self);
	if (self->_overHeader) {
		self->_dragging = true;
		self->_drag->x = DisplayObject_get_mouseX((DisplayObject *)self);
		self->_drag->y = DisplayObject_get_mouseY((DisplayObject *)self);
	} else if (self->_overHandle) {
		self->_resizing = true;
		self->_drag->x = (self->_width - DisplayObject_get_mouseX((DisplayObject *)self));
		self->_drag->y = (self->_height - DisplayObject_get_mouseY((DisplayObject *)self));
	}
}

/**
 * User let go of header bar or handler (or nothing), so turn off drag and resize behaviors.
 *
 * @param E		Flash mouse event.
 */
void FlxWindow_onMouseUp(FlxWindow *self, MouseEvent *E)
{
	AS3_SELF(self);
	self->_dragging = false;
	self->_resizing = false;
}

/* ***MISC GUI MGMT STUFF*** // */
/**
 * Keep the window within the pre-specified bounding rectangle.
 */
void FlxWindow_bound(FlxWindow *self)
{
	AS3_SELF(self);
	if (self->_bounds != NULL) {
		self->x = FlxU_bound(self->x, Rectangle_get_left(self->_bounds), (Rectangle_get_right(self->_bounds) - self->_width));
		self->y = FlxU_bound(self->y, Rectangle_get_top(self->_bounds), (Rectangle_get_bottom(self->_bounds) - self->_height));
	}
}

/**
 * Update the Flash shapes to match the new size, and reposition the header, shadow, and handle accordingly.
 */
void FlxWindow_updateSize(FlxWindow *self)
{
	AS3_SELF(self);
	self->_width = AS3_UINT(FlxU_bound((Number)(self->_width), self->minSize->x, self->maxSize->x));
	self->_height = AS3_UINT(FlxU_bound((Number)(self->_height), self->minSize->y, self->maxSize->y));
	AS3_NN(Bitmap *, self->_header)->scaleX = (Number)(self->_width);
	AS3_NN(Bitmap *, self->_background)->scaleX = (Number)(self->_width);
	AS3_NN(Bitmap *, self->_background)->scaleY = (Number)(((int64_t)self->_height - 15));
	AS3_NN(Bitmap *, self->_shadow)->scaleX = (Number)(self->_width);
	AS3_NN(Bitmap *, self->_shadow)->y = (Number)(self->_height);
	V_DisplayObject_set_width(self->_title, (Number)(((int64_t)self->_width - 4)));
	if (self->_resizable) {
		AS3_NN(Bitmap *, self->_handle)->x = (self->_width - V_DisplayObject_get_width(self->_handle));
		AS3_NN(Bitmap *, self->_handle)->y = (self->_height - V_DisplayObject_get_height(self->_handle));
	}
}

/**
 * Figure out if the header or handle are highlighted.
 */
void FlxWindow_updateGUI(FlxWindow *self)
{
	AS3_SELF(self);
	if (self->_overHeader || self->_overHandle) {
		if (AS3_NN(TextField *, self->_title)->alpha != 1.0) {
			AS3_NN(TextField *, self->_title)->alpha = 1.0;
		}
	} else {
		if (AS3_NN(TextField *, self->_title)->alpha != 0.65) {
			AS3_NN(TextField *, self->_title)->alpha = 0.65;
		}
	}
}

bool FlxWindow_inited;
void FlxWindow_static_init(void)
{
	if (FlxWindow_inited)
		return;
	FlxWindow_inited = true;
	Sprite_static_init();
}
