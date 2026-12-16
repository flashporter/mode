/* flash/media/SoundMixer.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

SoundTransform *SoundMixer__transform;
int32_t SoundMixer_bufferTime = 1000;
const char *SoundMixer_audioPlaybackMode = "media";
bool SoundMixer_useSpeakerphoneForVoice = false;

const As3Class SoundMixer_class = {
	"SoundMixer", NULL, (void *(*)(void))SoundMixer_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

SoundMixer *SoundMixer_new(void)
{
	if (!SoundMixer_inited)
		SoundMixer_static_init();
	SoundMixer *self = as3_alloc_class_obj(sizeof *self);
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
	As3Bytes *ba = NULL;
	int32_t i = 0;
	/* The backend gives no PCM to the CPU (the 3DS's DSP decodes it), so no sound is mixed */
	/* here: Flash then fills the array with zeros - 256 values per channel, 512 floats */
	/* (2048 bytes). A real spectrum needs a software mixer (audit/plans/AUDIO_SPECTRUM_DESIGN.md). */
	ba = (As3Bytes *)as3_as(any_to_inst(outputArray), &As3Bytes_class);
	if (ba == NULL) {
		return;
	}
	As3Bytes_set_length(ba, 0);
	AS3_NN(As3Bytes *, ba)->position = 0;
	for (i = 0; i < 512; i++) {
		As3Bytes_writeFloat(ba, 0);
	}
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
