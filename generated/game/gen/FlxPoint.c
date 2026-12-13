/* org/flixel/FlxPoint.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class FlxPoint_class = {
	"FlxPoint", NULL, NULL,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

FlxPoint *FlxPoint_new(Number X, Number Y)
{
	FlxPoint *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxPoint_class;
	self->x = NAN;
	self->y = NAN;
	FlxPoint_ctor(self, X, Y);
	return self;
}

/**
 * Instantiate a new point object.
 *
 * @param	X		The X-coordinate of the point in space.
 * @param	Y		The Y-coordinate of the point in space.
 */
void FlxPoint_ctor(FlxPoint *self, Number X, Number Y)
{
	self->x = X;
	self->y = Y;
}

/**
 * Instantiate a new point object.
 *
 * @param	X		The X-coordinate of the point in space.
 * @param	Y		The Y-coordinate of the point in space.
 */
FlxPoint *FlxPoint_make(FlxPoint *self, Number X, Number Y)
{
	AS3_SELF(self);
	self->x = X;
	self->y = Y;
	return self;
	return NULL;
}

/**
 * Helper function, just copies the values from the specified point.
 *
 * @param	Point	Any <code>FlxPoint</code>.
 *
 * @return	A reference to itself.
 */
FlxPoint *FlxPoint_copyFrom(FlxPoint *self, FlxPoint *Point)
{
	AS3_SELF(self);
	self->x = AS3_NN(FlxPoint *, Point)->x;
	self->y = AS3_NN(FlxPoint *, Point)->y;
	return self;
	return NULL;
}

/**
 * Helper function, just copies the values from this point to the specified point.
 *
 * @param	Point	Any <code>FlxPoint</code>.
 *
 * @return	A reference to the altered point parameter.
 */
FlxPoint *FlxPoint_copyTo(FlxPoint *self, FlxPoint *Point)
{
	AS3_SELF(self);
	AS3_NN(FlxPoint *, Point)->x = self->x;
	AS3_NN(FlxPoint *, Point)->y = self->y;
	return Point;
	return NULL;
}

/**
 * Helper function, just copies the values from the specified Flash point.
 *
 * @param	Point	Any <code>Point</code>.
 *
 * @return	A reference to itself.
 */
FlxPoint *FlxPoint_copyFromFlash(FlxPoint *self, Point *FlashPoint)
{
	AS3_SELF(self);
	self->x = FlashPoint->x;
	self->y = FlashPoint->y;
	return self;
	return NULL;
}

/**
 * Helper function, just copies the values from this point to the specified Flash point.
 *
 * @param	Point	Any <code>Point</code>.
 *
 * @return	A reference to the altered point parameter.
 */
Point *FlxPoint_copyToFlash(FlxPoint *self, Point *FlashPoint)
{
	AS3_SELF(self);
	FlashPoint->x = self->x;
	FlashPoint->y = self->y;
	return FlashPoint;
	return NULL;
}

void FlxPoint_static_init(void)
{
}
