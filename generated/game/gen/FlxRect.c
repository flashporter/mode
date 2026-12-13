/* org/flixel/FlxRect.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class FlxRect_class = {
	"FlxRect", NULL, NULL,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

FlxRect *FlxRect_new(Number X, Number Y, Number Width, Number Height)
{
	FlxRect *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxRect_class;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	FlxRect_ctor(self, X, Y, Width, Height);
	return self;
}

/**
 * Instantiate a new rectangle.
 *
 * @param	X		The X-coordinate of the point in space.
 * @param	Y		The Y-coordinate of the point in space.
 * @param	Width	Desired width of the rectangle.
 * @param	Height	Desired height of the rectangle.
 */
void FlxRect_ctor(FlxRect *self, Number X, Number Y, Number Width, Number Height)
{
	self->x = X;
	self->y = Y;
	self->width = Width;
	self->height = Height;
}

/**
 * The X coordinate of the left side of the rectangle.  Read-only.
 */
Number FlxRect_get_left(FlxRect *self)
{
	AS3_SELF(self);
	return self->x;
	return NAN;
}

/**
 * The X coordinate of the right side of the rectangle.  Read-only.
 */
Number FlxRect_get_right(FlxRect *self)
{
	AS3_SELF(self);
	return (self->x + self->width);
	return NAN;
}

/**
 * The Y coordinate of the top of the rectangle.  Read-only.
 */
Number FlxRect_get_top(FlxRect *self)
{
	AS3_SELF(self);
	return self->y;
	return NAN;
}

/**
 * The Y coordinate of the bottom of the rectangle.  Read-only.
 */
Number FlxRect_get_bottom(FlxRect *self)
{
	AS3_SELF(self);
	return (self->y + self->height);
	return NAN;
}

/**
 * Instantiate a new rectangle.
 *
 * @param	X		The X-coordinate of the point in space.
 * @param	Y		The Y-coordinate of the point in space.
 * @param	Width	Desired width of the rectangle.
 * @param	Height	Desired height of the rectangle.
 *
 * @return	A reference to itself.
 */
FlxRect *FlxRect_make(FlxRect *self, Number X, Number Y, Number Width, Number Height)
{
	AS3_SELF(self);
	self->x = X;
	self->y = Y;
	self->width = Width;
	self->height = Height;
	return self;
	return NULL;
}

/**
 * Helper function, just copies the values from the specified rectangle.
 *
 * @param	Rect	Any <code>FlxRect</code>.
 *
 * @return	A reference to itself.
 */
FlxRect *FlxRect_copyFrom(FlxRect *self, FlxRect *Rect)
{
	AS3_SELF(self);
	self->x = AS3_NN(FlxRect *, Rect)->x;
	self->y = AS3_NN(FlxRect *, Rect)->y;
	self->width = AS3_NN(FlxRect *, Rect)->width;
	self->height = AS3_NN(FlxRect *, Rect)->height;
	return self;
	return NULL;
}

/**
 * Helper function, just copies the values from this rectangle to the specified rectangle.
 *
 * @param	Point	Any <code>FlxRect</code>.
 *
 * @return	A reference to the altered rectangle parameter.
 */
FlxRect *FlxRect_copyTo(FlxRect *self, FlxRect *Rect)
{
	AS3_SELF(self);
	AS3_NN(FlxRect *, Rect)->x = self->x;
	AS3_NN(FlxRect *, Rect)->y = self->y;
	AS3_NN(FlxRect *, Rect)->width = self->width;
	AS3_NN(FlxRect *, Rect)->height = self->height;
	return Rect;
	return NULL;
}

/**
 * Helper function, just copies the values from the specified Flash rectangle.
 *
 * @param	FlashRect	Any <code>Rectangle</code>.
 *
 * @return	A reference to itself.
 */
FlxRect *FlxRect_copyFromFlash(FlxRect *self, Rectangle *FlashRect)
{
	AS3_SELF(self);
	self->x = FlashRect->x;
	self->y = FlashRect->y;
	self->width = FlashRect->width;
	self->height = FlashRect->height;
	return self;
	return NULL;
}

/**
 * Helper function, just copies the values from this rectangle to the specified Flash rectangle.
 *
 * @param	Point	Any <code>Rectangle</code>.
 *
 * @return	A reference to the altered rectangle parameter.
 */
Rectangle *FlxRect_copyToFlash(FlxRect *self, Rectangle *FlashRect)
{
	AS3_SELF(self);
	FlashRect->x = self->x;
	FlashRect->y = self->y;
	FlashRect->width = self->width;
	FlashRect->height = self->height;
	return FlashRect;
	return NULL;
}

/**
 * Checks to see if some <code>FlxRect</code> object overlaps this <code>FlxRect</code> object.
 *
 * @param	Rect	The rectangle being tested.
 *
 * @return	Whether or not the two rectangles overlap.
 */
bool FlxRect_overlaps(FlxRect *self, FlxRect *Rect)
{
	AS3_SELF(self);
	return ((((((AS3_NN(FlxRect *, Rect)->x + AS3_NN(FlxRect *, Rect)->width) > self->x)) && ((AS3_NN(FlxRect *, Rect)->x < (self->x + self->width)))) && (((AS3_NN(FlxRect *, Rect)->y + AS3_NN(FlxRect *, Rect)->height) > self->y))) && ((AS3_NN(FlxRect *, Rect)->y < (self->y + self->height))));
	return false;
}

void FlxRect_static_init(void)
{
}
