/* org/flixel/system/FlxAnim.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef FlxAnim_gcRefs[] = {
	{(uint16_t)offsetof(FlxAnim, name), 0},
	{(uint16_t)offsetof(FlxAnim, frames), 0},
};
const As3Class FlxAnim_class = {
	"FlxAnim", NULL, NULL,
	.gcRefs = FlxAnim_gcRefs,
	.gcRefCount = 2,
};

FlxAnim *FlxAnim_new(const char *Name, As3List *Frames, Number FrameRate, bool Looped)
{
	FlxAnim *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxAnim_class;
	self->delay = NAN;
	FlxAnim_ctor(self, Name, Frames, FrameRate, Looped);
	return self;
}

/**
 * Constructor
 *
 * @param	Name		What this animation should be called (e.g. "run")
 * @param	Frames		An array of numbers indicating what frames to play in what order (e.g. 1, 2, 3)
 * @param	FrameRate	The speed in frames per second that the animation should play at (e.g. 40)
 * @param	Looped		Whether or not the animation is looped or just plays once
 */
void FlxAnim_ctor(FlxAnim *self, const char *Name, As3List *Frames, Number FrameRate, bool Looped)
{
	AS3_STORE_FIELD(const char *, self, self->name, Name);
	self->delay = 0;
	if (FrameRate > 0) {
		self->delay = ((Number)1.0 / FrameRate);
	}
	AS3_STORE_FIELD(As3List *, self, self->frames, Frames);
	self->looped = Looped;
}

/**
 * Clean up memory.
 */
void FlxAnim_destroy(FlxAnim *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3List *, self, self->frames, NULL);
}

void FlxAnim_static_init(void)
{
}
