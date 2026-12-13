/* flash/media/SoundLoaderContext.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class SoundLoaderContext_class = {
	"SoundLoaderContext", NULL, NULL,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

SoundLoaderContext *SoundLoaderContext_new(Number bufferTime, bool checkPolicyFile)
{
	SoundLoaderContext *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SoundLoaderContext_class;
	SoundLoaderContext_fields((SoundLoaderContext *)self);
	SoundLoaderContext_ctor(self, bufferTime, checkPolicyFile);
	return self;
}

void SoundLoaderContext_ctor(SoundLoaderContext *self, Number bufferTime, bool checkPolicyFile)
{
	self->bufferTime = bufferTime;
	self->checkPolicyFile = checkPolicyFile;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SoundLoaderContext_fields(SoundLoaderContext *self)
{
	self->bufferTime = NAN;
}

void SoundLoaderContext_static_init(void)
{
}
