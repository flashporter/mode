/* flash/media/SoundMixer.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

SoundTransform *SoundMixer__transform;
int32_t SoundMixer_bufferTime = 1000;
const char *SoundMixer_audioPlaybackMode = "media";
bool SoundMixer_useSpeakerphoneForVoice = false;

const As3Class SoundMixer_class = {
	"SoundMixer", NULL, (void *(*)(void))SoundMixer_new,
};

SoundMixer *SoundMixer_new(void)
{
	if (!SoundMixer_inited)
		SoundMixer_static_init();
	SoundMixer *self = as3_alloc_obj(sizeof *self);
	self->klass = &SoundMixer_class;
	SoundMixer_fields((SoundMixer *)self);
	SoundMixer_ctor(self);
	return self;
}

void SoundMixer_ctor(SoundMixer *self)
{
}

SoundTransform *SoundMixer_get_soundTransform(void)
{
	return SoundMixer__transform;
	return NULL;
}

void SoundMixer_set_soundTransform(SoundTransform *t)
{
	SoundMixer__transform = SoundTransform_new(AS3_NN(SoundTransform *, t)->volume, AS3_NN(SoundTransform *, t)->pan);
	(SoundChannel_inited ? (void)0 : SoundChannel_static_init()), SoundChannel_applyMaster();
}

void SoundMixer_stopAll(void)
{
	(SoundChannel_inited ? (void)0 : SoundChannel_static_init()), SoundChannel_stopAll();
}

bool SoundMixer_areSoundsInaccessible(void)
{
	return false;
	return false;
}

void SoundMixer_computeSpectrum(Any outputArray, bool FFTMode, int32_t stretchFactor)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SoundMixer_fields(SoundMixer *self)
{
}

bool SoundMixer_inited;
void SoundMixer_static_init(void)
{
	if (SoundMixer_inited)
		return;
	SoundMixer_inited = true;
	SoundMixer__transform = SoundTransform_new(1, 0);
}
