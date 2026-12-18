/* flash/media/SoundChannel.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

As3List *SoundChannel__live;

static const GameVT SoundChannel_gvt = {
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
static const As3GcRef SoundChannel_gcRefs[] = {
	{(uint16_t)offsetof(SoundChannel, _listeners), 1},
	{(uint16_t)offsetof(SoundChannel, _dispatchTarget), 1},
	{(uint16_t)offsetof(SoundChannel, _transform), 0},
};
const As3Class SoundChannel_class = {
	"SoundChannel", &EventDispatcher_class, (void *(*)(void))SoundChannel_new,
	.gvt = &SoundChannel_gvt,
	.gcRefs = SoundChannel_gcRefs,
	.gcRefCount = 3,
};

SoundChannel *SoundChannel_new(void)
{
	if (!SoundChannel_inited)
		SoundChannel_static_init();
	SoundChannel *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SoundChannel_class;
	EventDispatcher_fields((EventDispatcher *)self);
	SoundChannel_fields((SoundChannel *)self);
	SoundChannel_ctor(self);
	return self;
}

void SoundChannel_ctor(SoundChannel *self)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
	self->_voice = (-1);
	AS3_STORE_FIELD(SoundTransform *, self, self->_transform, SoundTransform_new(1, 0));
}

SoundChannel *SoundChannel_start(int32_t voice, SoundTransform *transform)
{
	SoundChannel *c = NULL;
	SoundChannel *_t1;
	c = SoundChannel_new();
	AS3_NN(SoundChannel *, c)->_voice = voice;
	_t1 = c, AS3_STORE_FIELD(SoundTransform *, AS3_NN(SoundChannel *, _t1), AS3_NN(SoundChannel *, _t1)->_transform, SoundTransform_new(AS3_NN(SoundTransform *, transform)->volume, AS3_NN(SoundTransform *, transform)->pan));
	AS3_NN(SoundChannel *, c)->_sentVolume = (AS3_NN(SoundTransform *, transform)->volume * AS3_NN(SoundTransform *, ((SoundMixer_inited ? (void)0 : SoundMixer_static_init()), SoundMixer_get_soundTransform()))->volume);
	AS3_NN(SoundChannel *, c)->_sentPan = AS3_NN(SoundTransform *, transform)->pan;
	List_push(AS3_NN(As3List *, SoundChannel__live), any_obj(c));
	return c;
	return NULL;
}

Number SoundChannel_get_position(SoundChannel *self)
{
	AS3_SELF(self);
	return SoundBackend_position(self->_voice);
	return NAN;
}

SoundTransform *SoundChannel_get_soundTransform(SoundChannel *self)
{
	AS3_SELF(self);
	return SoundTransform_new(AS3_NN(SoundTransform *, self->_transform)->volume, AS3_NN(SoundTransform *, self->_transform)->pan);
	return NULL;
}

void SoundChannel_set_soundTransform(SoundChannel *self, SoundTransform *t)
{
	Number v = NAN;
	AS3_SELF(self);
	AS3_STORE_FIELD(SoundTransform *, self, self->_transform, SoundTransform_new(AS3_NN(SoundTransform *, t)->volume, AS3_NN(SoundTransform *, t)->pan));
	v = (AS3_NN(SoundTransform *, t)->volume * AS3_NN(SoundTransform *, ((SoundMixer_inited ? (void)0 : SoundMixer_static_init()), SoundMixer_get_soundTransform()))->volume);
	if ((self->_voice >= 0) && (((v != self->_sentVolume) || (AS3_NN(SoundTransform *, t)->pan != self->_sentPan)))) {
		self->_sentVolume = v;
		self->_sentPan = AS3_NN(SoundTransform *, t)->pan;
		SoundBackend_setTransform(self->_voice, v, AS3_NN(SoundTransform *, t)->pan);
	}
}

void SoundChannel_stop(SoundChannel *self)
{
	int32_t i = 0;
	AS3_SELF(self);
	if (self->_voice >= 0) {
		SoundBackend_stop(self->_voice);
	}
	self->_voice = (-1);
	i = List_indexOf(AS3_NN(As3List *, SoundChannel__live), any_obj(self));
	if (i >= 0) {
		List_spliceDrop(AS3_NN(As3List *, SoundChannel__live), i, 1, NULL);
	}
}

/* between frames: the channels whose sound ended get SOUND_COMPLETE */
void SoundChannel_poll(void)
{
	As3List *now = NULL;
	bool copied = false;
	int32_t i = 0;
	SoundChannel *c = NULL;
	/* the live list itself until a channel ended: a SOUND_COMPLETE listener may start or stop */
	/* sounds, so the copy is made before the first one (not every frame; audit SINIR_METIN_SES) */
	now = SoundChannel__live;
	copied = false;
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, now))); i++) {
		c = AS3_ITEM_TO(SoundChannel *, List_get(now, i), List_getObj(now, i), &SoundChannel_class);
		if ((AS3_NN(SoundChannel *, c)->_voice >= 0) && SoundBackend_finished(AS3_NN(SoundChannel *, c)->_voice)) {
			if (!copied) {
				now = List_slice(AS3_NN(As3List *, SoundChannel__live), 0, 16777215);
				copied = true;
			}
			/* the backend's voice is given back: without this every sound that ended kept its */
			/* voice, and after 24 of them no sound played any more (Mode: an effect once, then */
			/* never; every game's effects stopped after a while on the 3DS, 2026-11-21) */
			SoundBackend_stop(AS3_NN(SoundChannel *, c)->_voice);
			AS3_NN(SoundChannel *, c)->_voice = (-1);
			List_spliceDrop(AS3_NN(As3List *, SoundChannel__live), List_indexOf(AS3_NN(As3List *, SoundChannel__live), any_obj(c)), 1, NULL);
			EventDispatcher_dispatchEvent((EventDispatcher *)c, Event_new(Event_SOUND_COMPLETE, false, false));
		}
	}
}

void SoundChannel_stopAll(void)
{
	As3List *now = NULL;
	int32_t i = 0;
	now = List_slice(AS3_NN(As3List *, SoundChannel__live), 0, 16777215);
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, now))); i++) {
		SoundChannel_stop((SoundChannel *)(AS3_AS(any_to_inst(List_get(now, i)), SoundChannel)));
	}
}

void SoundChannel_applyMaster(void)
{
	int32_t i = 0;
	SoundChannel *c = NULL;
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, SoundChannel__live))); i++) {
		c = AS3_ITEM_TO(SoundChannel *, List_get(SoundChannel__live, i), List_getObj(SoundChannel__live, i), &SoundChannel_class);
		AS3_NN(SoundChannel *, c)->_sentVolume = (AS3_NN(SoundTransform *, AS3_NN(SoundChannel *, c)->_transform)->volume * AS3_NN(SoundTransform *, ((SoundMixer_inited ? (void)0 : SoundMixer_static_init()), SoundMixer_get_soundTransform()))->volume);
		AS3_NN(SoundChannel *, c)->_sentPan = AS3_NN(SoundTransform *, AS3_NN(SoundChannel *, c)->_transform)->pan;
		SoundBackend_setTransform(AS3_NN(SoundChannel *, c)->_voice, AS3_NN(SoundChannel *, c)->_sentVolume, AS3_NN(SoundChannel *, c)->_sentPan);
	}
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SoundChannel_fields(SoundChannel *self)
{
	self->_sentVolume = (-1);
	self->_sentPan = 0;
	self->leftPeak = 0;
	self->rightPeak = 0;
}

bool SoundChannel_inited;
void SoundChannel_static_init(void)
{
	if (SoundChannel_inited)
		return;
	SoundChannel_inited = true;
	EventDispatcher_static_init();
	SoundChannel__live = List_new();
}
