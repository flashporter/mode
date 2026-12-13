/* org/flixel/system/replay/MouseRecord.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class MouseRecord_class = {
	"MouseRecord", NULL, NULL,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

MouseRecord *MouseRecord_new(int32_t X, int32_t Y, int32_t Button, int32_t Wheel)
{
	MouseRecord *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MouseRecord_class;
	MouseRecord_ctor(self, X, Y, Button, Wheel);
	return self;
}

/**
 * Instantiate a new mouse input record.
 *
 * @param X			The main X value of the mouse in screen space.
 * @param Y			The main Y value of the mouse in screen space.
 * @param Button	The state of the left mouse button.
 * @param Wheel		The state of the mouse wheel.
 */
void MouseRecord_ctor(MouseRecord *self, int32_t X, int32_t Y, int32_t Button, int32_t Wheel)
{
	self->x = X;
	self->y = Y;
	self->button = Button;
	self->wheel = Wheel;
}

void MouseRecord_static_init(void)
{
}
