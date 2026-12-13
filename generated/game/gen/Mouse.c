/* org/flixel/system/input/Mouse.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Mouse_ImgDefaultCursor[] = "org/flixel/data/cursor.png";
static const As3GcRef Mouse_gcRefs[] = {
	{(uint16_t)offsetof(Mouse, _cursorContainer), 0},
	{(uint16_t)offsetof(Mouse, _cursor), 0},
	{(uint16_t)offsetof(Mouse, _point), 0},
	{(uint16_t)offsetof(Mouse, _globalScreenPosition), 0},
};
const As3Class Mouse_class = {
	"Mouse", &FlxPoint_class, NULL,
	.gcRefs = Mouse_gcRefs,
	.gcRefCount = 4,
};

Mouse *Mouse_new(Sprite *CursorContainer)
{
	Mouse *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Mouse_class;
	self->x = NAN;
	self->y = NAN;
	Mouse_ctor(self, CursorContainer);
	return self;
}

/**
 * Constructor.
 */
void Mouse_ctor(Mouse *self, Sprite *CursorContainer)
{
	SUPER(FlxPoint_ctor((FlxPoint *)self, 0, 0));
	AS3_STORE_FIELD(Sprite *, self, self->_cursorContainer, CursorContainer);
	self->_lastX = (self->screenX = 0);
	self->_lastY = (self->screenY = 0);
	self->_lastWheel = (self->wheel = 0);
	self->_current = 0;
	self->_last = 0;
	AS3_STORE_FIELD(Bitmap *, self, self->_cursor, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxPoint *, self, self->_globalScreenPosition, FlxPoint_new(0, 0));
}

/**
 * Clean up memory.
 */
void Mouse_destroy(Mouse *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(Sprite *, self, self->_cursorContainer, NULL);
	AS3_STORE_FIELD(Bitmap *, self, self->_cursor, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->_globalScreenPosition, NULL);
}

/**
 * Either show an existing cursor or load a new one.
 *
 * @param	Graphic		The image you want to use for the cursor.
 * @param	Scale		Change the size of the cursor.  Default = 1, or native size.  2 = 2x as big, 0.5 = half size, etc.
 * @param	XOffset		The number of pixels between the mouse's screen position and the graphic's top left corner.
 * @param	YOffset		The number of pixels between the mouse's screen position and the graphic's top left corner.
 */
void Mouse_show(Mouse *self, const void *Graphic, Number Scale, int32_t XOffset, int32_t YOffset)
{
	AS3_SELF(self);
	AS3_NN(Sprite *, self->_cursorContainer)->visible = true;
	if (Graphic != NULL) {
		Mouse_load((Mouse *)self, Graphic, Scale, XOffset, YOffset);
	} else if (self->_cursor == NULL) {
		Mouse_load((Mouse *)self, NULL, 1, 0, 0);
	}
}

/**
 * Hides the mouse cursor
 */
void Mouse_hide(Mouse *self)
{
	AS3_SELF(self);
	AS3_NN(Sprite *, self->_cursorContainer)->visible = false;
}

/**
 * Read only, check visibility of mouse cursor.
 */
bool Mouse_get_visible(Mouse *self)
{
	AS3_SELF(self);
	return AS3_NN(Sprite *, self->_cursorContainer)->visible;
	return false;
}

/**
 * Load a new mouse cursor graphic
 *
 * @param	Graphic		The image you want to use for the cursor.
 * @param	Scale		Change the size of the cursor.
 * @param	XOffset		The number of pixels between the mouse's screen position and the graphic's top left corner.
 * @param	YOffset		The number of pixels between the mouse's screen position and the graphic's top left corner.
 */
void Mouse_load(Mouse *self, const void *Graphic, Number Scale, int32_t XOffset, int32_t YOffset)
{
	AS3_SELF(self);
	if (self->_cursor != NULL) {
		DisplayObjectContainer_removeChild((DisplayObjectContainer *)self->_cursorContainer, (DisplayObject *)self->_cursor);
	}
	if (Graphic == NULL) {
		Graphic = Mouse_ImgDefaultCursor;
	}
	AS3_STORE_FIELD(Bitmap *, self, self->_cursor, AS3_ANY_TO(Bitmap *, as3_newv(Graphic, 0, NULL), &Bitmap_class));
	AS3_NN(Bitmap *, self->_cursor)->x = XOffset;
	AS3_NN(Bitmap *, self->_cursor)->y = YOffset;
	AS3_NN(Bitmap *, self->_cursor)->scaleX = Scale;
	AS3_NN(Bitmap *, self->_cursor)->scaleY = Scale;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self->_cursorContainer, (DisplayObject *)self->_cursor);
}

/**
 * Unload the current cursor graphic.  If the current cursor is visible,
 * then the default system cursor is loaded up to replace the old one.
 */
void Mouse_unload(Mouse *self)
{
	AS3_SELF(self);
	if (self->_cursor != NULL) {
		if (AS3_NN(Sprite *, self->_cursorContainer)->visible) {
			Mouse_load((Mouse *)self, NULL, 1, 0, 0);
		} else {
			DisplayObjectContainer_removeChild((DisplayObjectContainer *)self->_cursorContainer, (DisplayObject *)self->_cursor);
			AS3_STORE_FIELD(Bitmap *, self, self->_cursor, NULL);
		}
	}
}

/**
 * Called by the internal game loop to update the mouse pointer's position in the game world.
 * Also updates the just pressed/just released flags.
 *
 * @param	X			The current X position of the mouse in the window.
 * @param	Y			The current Y position of the mouse in the window.
 * @param	XScroll		The amount the game world has scrolled horizontally.
 * @param	YScroll		The amount the game world has scrolled vertically.
 */
void Mouse_update(Mouse *self, int32_t X, int32_t Y)
{
	AS3_SELF(self);
	AS3_NN(FlxPoint *, self->_globalScreenPosition)->x = X;
	AS3_NN(FlxPoint *, self->_globalScreenPosition)->y = Y;
	Mouse_updateCursor((Mouse *)self);
	if (((self->_last == (-1))) && ((self->_current == (-1)))) {
		self->_current = 0;
	} else if (((self->_last == 2)) && ((self->_current == 2))) {
		self->_current = 1;
	}
	self->_last = self->_current;
}

/**
 * Internal function for helping to update the mouse cursor and world coordinates.
 */
void Mouse_updateCursor(Mouse *self)
{
	FlxCamera *camera = NULL;
	AS3_SELF(self);
	/* actually position the flixel mouse cursor graphic */
	AS3_NN(Sprite *, self->_cursorContainer)->x = AS3_NN(FlxPoint *, self->_globalScreenPosition)->x;
	AS3_NN(Sprite *, self->_cursorContainer)->y = AS3_NN(FlxPoint *, self->_globalScreenPosition)->y;
	/* update the x, y, screenX, and screenY variables based on the default camera. */
	/* This is basically a combination of getWorldPosition() and getScreenPosition() */
	camera = FlxG_camera;
	self->screenX = AS3_INT(((Number)((AS3_NN(FlxPoint *, self->_globalScreenPosition)->x - AS3_NN(FlxCamera *, camera)->x)) / (FlxCamera_get_zoom(camera))));
	self->screenY = AS3_INT(((Number)((AS3_NN(FlxPoint *, self->_globalScreenPosition)->y - AS3_NN(FlxCamera *, camera)->y)) / (FlxCamera_get_zoom(camera))));
	self->x = (self->screenX + AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, camera)->scroll)->x);
	self->y = (self->screenY + AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, camera)->scroll)->y);
}

/**
 * Fetch the world position of the mouse on any given camera.
 * NOTE: Mouse.x and Mouse.y also store the world position of the mouse cursor on the main camera.
 *
 * @param Camera	If unspecified, first/main global camera is used instead.
 * @param Point		An existing point object to store the results (if you don't want a new one created).
 *
 * @return The mouse's location in world space.
 */
FlxPoint *Mouse_getWorldPosition(Mouse *self, FlxCamera *Camera, FlxPoint *Point)
{
	AS3_SELF(self);
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	if (Point == NULL) {
		Point = FlxPoint_new(0, 0);
	}
	Mouse_getScreenPosition((Mouse *)self, Camera, self->_point);
	AS3_NN(FlxPoint *, Point)->x = (AS3_NN(FlxPoint *, self->_point)->x + AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x);
	AS3_NN(FlxPoint *, Point)->y = (AS3_NN(FlxPoint *, self->_point)->y + AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y);
	return Point;
	return NULL;
}

/**
 * Fetch the screen position of the mouse on any given camera.
 * NOTE: Mouse.screenX and Mouse.screenY also store the screen position of the mouse cursor on the main camera.
 *
 * @param Camera	If unspecified, first/main global camera is used instead.
 * @param Point		An existing point object to store the results (if you don't want a new one created).
 *
 * @return The mouse's location in screen space.
 */
FlxPoint *Mouse_getScreenPosition(Mouse *self, FlxCamera *Camera, FlxPoint *Point)
{
	AS3_SELF(self);
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	if (Point == NULL) {
		Point = FlxPoint_new(0, 0);
	}
	AS3_NN(FlxPoint *, Point)->x = ((Number)((AS3_NN(FlxPoint *, self->_globalScreenPosition)->x - AS3_NN(FlxCamera *, Camera)->x)) / (FlxCamera_get_zoom(Camera)));
	AS3_NN(FlxPoint *, Point)->y = ((Number)((AS3_NN(FlxPoint *, self->_globalScreenPosition)->y - AS3_NN(FlxCamera *, Camera)->y)) / (FlxCamera_get_zoom(Camera)));
	return Point;
	return NULL;
}

/**
 * Resets the just pressed/just released flags and sets mouse to not pressed.
 */
void Mouse_reset(Mouse *self)
{
	AS3_SELF(self);
	self->_current = 0;
	self->_last = 0;
}

/**
 * Check to see if the mouse is pressed.
 *
 * @return	Whether the mouse is pressed.
 */
bool Mouse_pressed(Mouse *self)
{
	AS3_SELF(self);
	return (self->_current > 0);
	return false;
}

/**
 * Check to see if the mouse was just pressed.
 *
 * @return Whether the mouse was just pressed.
 */
bool Mouse_justPressed(Mouse *self)
{
	AS3_SELF(self);
	return (self->_current == 2);
	return false;
}

/**
 * Check to see if the mouse was just released.
 *
 * @return	Whether the mouse was just released.
 */
bool Mouse_justReleased(Mouse *self)
{
	AS3_SELF(self);
	return (self->_current == (-1));
	return false;
}

/**
 * Event handler so FlxGame can update the mouse.
 *
 * @param	FlashEvent	A <code>MouseEvent</code> object.
 */
void Mouse_handleMouseDown(Mouse *self, MouseEvent *FlashEvent)
{
	AS3_SELF(self);
	if (self->_current > 0) {
		self->_current = 1;
	} else {
		self->_current = 2;
	}
}

/**
 * Event handler so FlxGame can update the mouse.
 *
 * @param	FlashEvent	A <code>MouseEvent</code> object.
 */
void Mouse_handleMouseUp(Mouse *self, MouseEvent *FlashEvent)
{
	AS3_SELF(self);
	if (self->_current > 0) {
		self->_current = (-1);
	} else {
		self->_current = 0;
	}
}

/**
 * Event handler so FlxGame can update the mouse.
 *
 * @param	FlashEvent	A <code>MouseEvent</code> object.
 */
void Mouse_handleMouseWheel(Mouse *self, MouseEvent *FlashEvent)
{
	AS3_SELF(self);
	self->wheel = AS3_NN(MouseEvent *, FlashEvent)->delta;
}

/**
 * If the mouse changed state or is pressed, return that info now
 *
 * @return	An array of key state data.  Null if there is no data.
 */
MouseRecord *Mouse_record(Mouse *self)
{
	AS3_SELF(self);
	if (((((self->_lastX == AS3_NN(FlxPoint *, self->_globalScreenPosition)->x)) && ((self->_lastY == AS3_NN(FlxPoint *, self->_globalScreenPosition)->y))) && ((self->_current == 0))) && ((self->_lastWheel == self->wheel))) {
		return NULL;
	}
	self->_lastX = AS3_INT(AS3_NN(FlxPoint *, self->_globalScreenPosition)->x);
	self->_lastY = AS3_INT(AS3_NN(FlxPoint *, self->_globalScreenPosition)->y);
	self->_lastWheel = self->wheel;
	return MouseRecord_new(self->_lastX, self->_lastY, self->_current, self->_lastWheel);
	return NULL;
}

/**
 * Part of the keystroke recording system.
 * Takes data about key presses and sets it into array.
 *
 * @param	KeyStates	Array of data about key states.
 */
void Mouse_playback(Mouse *self, MouseRecord *Record)
{
	AS3_SELF(self);
	self->_current = AS3_NN(MouseRecord *, Record)->button;
	self->wheel = AS3_NN(MouseRecord *, Record)->wheel;
	AS3_NN(FlxPoint *, self->_globalScreenPosition)->x = AS3_NN(MouseRecord *, Record)->x;
	AS3_NN(FlxPoint *, self->_globalScreenPosition)->y = AS3_NN(MouseRecord *, Record)->y;
	Mouse_updateCursor((Mouse *)self);
}

void Mouse_static_init(void)
{
}
