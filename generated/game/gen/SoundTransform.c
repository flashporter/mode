/* flash/media/SoundTransform.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class SoundTransform_class = {
	"SoundTransform", NULL, NULL,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

SoundTransform *SoundTransform_new(Number vol, Number panning)
{
	SoundTransform *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SoundTransform_class;
	SoundTransform_fields((SoundTransform *)self);
	SoundTransform_ctor(self, vol, panning);
	return self;
}

void SoundTransform_ctor(SoundTransform *self, Number vol, Number panning)
{
	self->volume = vol;
	self->pan = panning;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SoundTransform_fields(SoundTransform *self)
{
	self->volume = NAN;
	self->pan = NAN;
	self->leftToLeft = 1;
	self->leftToRight = 0;
	self->rightToLeft = 0;
	self->rightToRight = 1;
}

void SoundTransform_static_init(void)
{
}
