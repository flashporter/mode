/* flash/media/Sound.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

typedef struct Sound_load_env Sound_load_env;
struct Sound_load_env {
	void *up;
	Sound *self;
	Sound *self_;
};
static void Sound_fn1(Sound_load_env *_penv);
static Any Sound_fn1_thunk(void *_penv, int argc, const Any *argv);

int32_t Sound_SAMPLED_MAX;
Sound *Sound_extracted;
Sound *Sound_lastExtracted;

static const GameVT Sound_gvt = {
	.EventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.EventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.EventDispatcher_eventParent = (void *)EventDispatcher_eventParent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef Sound_gcRefs[] = {
	{(uint16_t)offsetof(Sound, _listeners), 1},
	{(uint16_t)offsetof(Sound, _dispatchTarget), 1},
	{(uint16_t)offsetof(Sound, _pcm), 0},
	{(uint16_t)offsetof(Sound, url), 0},
	{(uint16_t)offsetof(Sound, id3), 1},
};
const As3Class Sound_class = {
	"Sound", &EventDispatcher_class, NULL,
	.gvt = &Sound_gvt,
	.gcRefs = Sound_gcRefs,
	.gcRefCount = 5,
};

Sound *Sound_new(URLRequest *stream, SoundLoaderContext *context)
{
	if (!Sound_inited)
		Sound_static_init();
	Sound *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Sound_class;
	EventDispatcher_fields((EventDispatcher *)self);
	Sound_fields((Sound *)self);
	Sound_ctor(self, stream, context);
	return self;
}

void Sound_ctor(Sound *self, URLRequest *stream, SoundLoaderContext *context)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
	if (stream != NULL) {
		Sound_load((Sound *)self, stream, context);
	}
}

/* the embedded file: as3rt.c Embed_object for an [Embed] of a sound */
void Sound_loadEmbedded(Sound *self, const char *embedName)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(const char *, self, self->url, embedName);
	self->_id = SoundBackend_load(embedName);
}

void Sound_load(Sound *self, URLRequest *stream, SoundLoaderContext *context)
{
	AS3_SELF(self);
	Sound_load_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->self_ = NULL;
	AS3_STORE_FIELD(const char *, self, self->url, AS3_NN(URLRequest *, stream)->url);
	/* a missing file: IO_ERROR and no sound (audit EKT-06; the backends keep a silent one) */
	self->_id = (SoundBackend_exists(AS3_NN(URLRequest *, stream)->url) ? SoundBackend_load(AS3_NN(URLRequest *, stream)->url) : (-1));
	AS3_STORE_WB(Sound *, _env->self_, self);
	(TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(any_fn4(_env, (void *)Sound_fn1, Sound_fn1_thunk, 0), 0, List_new(), false);
}

void Sound_loadPCMFromByteArray(Sound *self, As3Bytes *bytes, uint32_t samples, const char *format, bool stereo, Number sampleRate)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3Bytes *, self, self->_pcm, As3Bytes_new());
	AS3_STORE_WB(const char *, AS3_NN(As3Bytes *, self->_pcm)->endian, "littleEndian");
	self->_pcmRate = AS3_INT(sampleRate);
	self->_pcmChannels = (stereo ? 2 : 1);
	Sound_toPcm(bytes, AS3_UINT(((Number)samples * self->_pcmChannels)), as3_streq(format, "short"), self->_pcm);
}

void Sound_toPcm(As3Bytes *from, uint32_t values, bool short16, As3Bytes *to)
{
	uint32_t i = 0;
	Number v = NAN;
	for (i = 0; (i < values) && ((int64_t)(As3Bytes_get_bytesAvailable(from)) >= (int64_t)((short16 ? 2 : 4))); i++) {
		if (short16) {
			As3Bytes_writeShort(to, As3Bytes_readShort(from));
		} else {
			v = (As3Bytes_readFloat(from) * 32767);
			As3Bytes_writeShort(to, ((v > 32767) ? 32767 : ((v > (-32768)) ? AS3_INT(v) : ((v <= (-32768)) ? (-32768) : 0))));
		}
	}
}

Number Sound_get_length(Sound *self)
{
	AS3_SELF(self);
	if (self->_pcm != NULL) {
		return ((Number)(((Number)(AS3_NN(As3Bytes *, self->_pcm)->length) / (((Number)2 * self->_pcmChannels))) * 1000) / self->_pcmRate);
	}
	return SoundBackend_length(self->_id);
	return NAN;
}

uint32_t Sound_get_bytesLoaded(Sound *self)
{
	AS3_SELF(self);
	return AS3_UINT(((self->_id >= 0) ? 1 : 0));
	return 0;
}

int32_t Sound_get_bytesTotal(Sound *self)
{
	AS3_SELF(self);
	return ((self->_id >= 0) ? 1 : 0);
	return 0;
}

bool Sound_playable(Sound *self)
{
	AS3_SELF(self);
	return ((self->_id >= 0) || (self->_pcm != NULL));
	return false;
}

SoundChannel *Sound_play(Sound *self, Number startTime, int32_t loops, SoundTransform *sndTransform)
{
	As3Bytes *data = NULL;
	Sound *source = NULL;
	int32_t _t1;
	AS3_SELF(self);
	if ((self->_id < 0) && EventDispatcher_hasEventListener((EventDispatcher *)self, SampleDataEvent_SAMPLE_DATA)) {
		Sound_extracted = NULL;
		data = As3Bytes_new();
		EventDispatcher_dispatchEvent((EventDispatcher *)self, (Event *)SampleDataEvent_new(SampleDataEvent_SAMPLE_DATA, false, false, 0, data));
		source = Sound_extracted;
		Sound_extracted = NULL;
		/* ADAPTATION: extract() gives no samples here, so a listener that reads them (Big Pixel Racing's */
		/* DynamicSound: a looped engine sound, extract in the constructor, the samples read by the listener */
		/* at play time) finds none and writes none. The sound the program extracted last is played looped */
		/* instead (its pitch changes are lost), and when there is none a silent channel is returned: Flash */
		/* gives a channel to every sound that plays, and a program sets its soundTransform at once. */
		if ((source == NULL) && ((int64_t)(AS3_NN(As3Bytes *, data)->length) == (int64_t)0)) {
			source = Sound_lastExtracted;
		}
		if ((source != NULL) && Sound_playable((Sound *)source)) {
			return Sound_play((Sound *)source, 0, 0x7fffffff, sndTransform);
		}
		if ((int64_t)(AS3_NN(As3Bytes *, data)->length) == (int64_t)0) {
			return SoundChannel_new();
		}
		return Sound_playSampled((Sound *)self, data, sndTransform);
	}
	if (self->_pcm != NULL) {
		return (_t1 = SoundBackend_fromBytes(self->_pcm, 0, AS3_NN(As3Bytes *, self->_pcm)->length, 16, self->_pcmChannels, self->_pcmRate), Sound_begin(_t1, startTime, loops, sndTransform));
	}
	if (self->_id < 0) {
		return NULL;
	}
	return Sound_begin(self->_id, startTime, loops, sndTransform);
	return NULL;
}

/* the samples its listener writes (44100 Hz, stereo, floats), to its end: fewer than 2048 in one event */
SoundChannel *Sound_playSampled(Sound *self, As3Bytes *data, SoundTransform *sndTransform)
{
	As3Bytes *all = NULL;
	uint32_t got = 0;
	uint32_t at = 0;
	int32_t _t1;
	AS3_SELF(self);
	all = As3Bytes_new();
	AS3_STORE_WB(const char *, AS3_NN(As3Bytes *, all)->endian, "littleEndian");
	for (; ; ) {
		got = AS3_UINT(AS3_SAR((int32_t)(AS3_NN(As3Bytes *, data)->length), 3));
		AS3_NN(As3Bytes *, data)->position = 0;
		Sound_toPcm(data, AS3_UINT(((Number)got * 2)), false, all);
		if ((int64_t)got < (int64_t)2048) {
			break;
		}
		at = AS3_UINT(AS3_SAR((int32_t)(AS3_NN(As3Bytes *, all)->length), 2));
		if ((int64_t)at > (int64_t)Sound_SAMPLED_MAX) {
			return NULL;
		}
		data = As3Bytes_new();
		EventDispatcher_dispatchEvent((EventDispatcher *)self, (Event *)SampleDataEvent_new(SampleDataEvent_SAMPLE_DATA, false, false, (Number)(at), data));
	}
	return (_t1 = SoundBackend_fromBytes(all, 0, AS3_NN(As3Bytes *, all)->length, 16, 2, 44100), Sound_begin(_t1, 0, 0, sndTransform));
	return NULL;
}

SoundChannel *Sound_begin(int32_t id, Number startTime, int32_t loops, SoundTransform *sndTransform)
{
	SoundTransform *t = NULL;
	int32_t voice = 0;
	if (id < 0) {
		return NULL;
	}
	t = ((sndTransform != NULL) ? sndTransform : SoundTransform_new(1, 0));
	voice = SoundBackend_play(id, startTime, loops, (AS3_NN(SoundTransform *, t)->volume * AS3_NN(SoundTransform *, ((SoundMixer_inited ? (void)0 : SoundMixer_static_init()), SoundMixer_get_soundTransform()))->volume), AS3_NN(SoundTransform *, t)->pan);
	if (voice < 0) {
		return NULL;
	}
	/* Flash: null when the sound card has no free channel */
	return ((SoundChannel_inited ? (void)0 : SoundChannel_static_init()), SoundChannel_start(voice, t));
	return NULL;
}

void Sound_close(Sound *self)
{
	AS3_SELF(self);
}

Number Sound_extract(Sound *self, Any target, Number length, Number startPosition)
{
	AS3_SELF(self);
	Sound_extracted = self;
	Sound_lastExtracted = self;
	return 0;
	return NAN;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Sound_fields(Sound *self)
{
	self->_id = (-1);
	self->isBuffering = false;
	self->isURLInaccessible = false;
	AS3_STORE_WB_ANY(self->id3, any_obj(Dict_new()));
}

bool Sound_inited;
void Sound_static_init(void)
{
	if (Sound_inited)
		return;
	Sound_inited = true;
	EventDispatcher_static_init();
	Sound_SAMPLED_MAX = AS3_INT(((Number)44100 * 3));
}

static void Sound_fn1(Sound_load_env *_penv)
{
	(void)_penv;
	Sound *self = _penv->self;
	(void)self;
	if (AS3_NN(Sound *, _penv->self_)->_id >= 0) {
		EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, Event_new(Event_COMPLETE, false, false));
	} else {
		EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, (Event *)IOErrorEvent_new(IOErrorEvent_IO_ERROR, false, false, AS3_CAT("Error #2032: Stream Error. URL: ", AS3_NN(Sound *, _penv->self_)->url), 2032));
	}
}

static Any Sound_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	Sound_fn1(_penv);
	return ANY_UNDEF;
}

