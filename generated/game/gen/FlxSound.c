/* org/flixel/FlxSound.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */
static As3DynSite _dx6; /* a dynamic access's site */

static const GameVT FlxSound_gvt = {
	.FlxBasic_destroy = (void *)FlxSound_destroy,
	.FlxBasic_preUpdate = (void *)FlxBasic_preUpdate,
	.FlxBasic_update = (void *)FlxSound_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxBasic_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxSound_kill,
};
static const As3GcRef FlxSound_gcRefs[] = {
	{(uint16_t)offsetof(FlxSound, cameras), 0},
	{(uint16_t)offsetof(FlxSound, name), 0},
	{(uint16_t)offsetof(FlxSound, artist), 0},
	{(uint16_t)offsetof(FlxSound, _sound), 0},
	{(uint16_t)offsetof(FlxSound, _channel), 0},
	{(uint16_t)offsetof(FlxSound, _transform), 0},
	{(uint16_t)offsetof(FlxSound, _target), 0},
};
const As3Class FlxSound_class = {
	"FlxSound", &FlxBasic_class, (void *(*)(void))FlxSound_new,
	.gvt = &FlxSound_gvt,
	.gcRefs = FlxSound_gcRefs,
	.gcRefCount = 7,
};

FlxSound *FlxSound_new(void)
{
	FlxSound *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxSound_class;
	self->x = NAN;
	self->y = NAN;
	self->amplitude = NAN;
	self->amplitudeLeft = NAN;
	self->amplitudeRight = NAN;
	self->_position = NAN;
	self->_volume = NAN;
	self->_volumeAdjust = NAN;
	self->_radius = NAN;
	self->_fadeOutTimer = NAN;
	self->_fadeOutTotal = NAN;
	self->_fadeInTimer = NAN;
	self->_fadeInTotal = NAN;
	FlxSound_ctor(self);
	return self;
}

/**
 * The FlxSound constructor gets all the variables initialized, but NOT ready to play a sound yet.
 */
void FlxSound_ctor(FlxSound *self)
{
	SUPER(FlxBasic_ctor((FlxBasic *)self));
	FlxSound_createSound((FlxSound *)self);
}

/**
 * An internal function for clearing all the variables used by sounds.
 */
void FlxSound_createSound(FlxSound *self)
{
	AS3_SELF(self);
	V_FlxBasic_destroy(self);
	self->x = 0;
	self->y = 0;
	if (self->_transform == NULL) {
		AS3_STORE_FIELD(SoundTransform *, self, self->_transform, SoundTransform_new(1, 0));
	}
	AS3_NN(SoundTransform *, self->_transform)->pan = 0;
	AS3_STORE_FIELD(Sound *, self, self->_sound, NULL);
	self->_position = 0;
	self->_volume = 1.0;
	self->_volumeAdjust = 1.0;
	self->_looped = false;
	AS3_STORE_FIELD(FlxObject *, self, self->_target, NULL);
	self->_radius = 0;
	self->_pan = false;
	self->_fadeOutTimer = 0;
	self->_fadeOutTotal = 0;
	self->_pauseOnFadeOut = false;
	self->_fadeInTimer = 0;
	self->_fadeInTotal = 0;
	self->exists = false;
	self->active = false;
	self->visible = false;
	AS3_STORE_FIELD(const char *, self, self->name, NULL);
	AS3_STORE_FIELD(const char *, self, self->artist, NULL);
	self->amplitude = 0;
	self->amplitudeLeft = 0;
	self->amplitudeRight = 0;
	self->autoDestroy = false;
}

/**
 * Clean up memory.
 */
void FlxSound_destroy(FlxSound *self)
{
	AS3_SELF(self);
	V_FlxBasic_kill(self);
	AS3_STORE_FIELD(SoundTransform *, self, self->_transform, NULL);
	AS3_STORE_FIELD(Sound *, self, self->_sound, NULL);
	AS3_STORE_FIELD(SoundChannel *, self, self->_channel, NULL);
	AS3_STORE_FIELD(FlxObject *, self, self->_target, NULL);
	AS3_STORE_FIELD(const char *, self, self->name, NULL);
	AS3_STORE_FIELD(const char *, self, self->artist, NULL);
	SUPER(FlxBasic_destroy((FlxBasic *)self));
}

/**
 * Handles fade out, fade in, panning, proximity, and amplitude operations each frame.
 */
void FlxSound_update(FlxSound *self)
{
	Number radial = NAN;
	Number fade = NAN;
	Number d = NAN;
	FlxPoint *_t1;
	AS3_SELF(self);
	if (self->_position != 0) {
		return;
	}
	radial = 1.0;
	fade = 1.0;
	/* Distance-based volume control */
	if (self->_target != NULL) {
		radial = ((Number)(_t1 = FlxPoint_new(AS3_NN(FlxObject *, self->_target)->x, AS3_NN(FlxObject *, self->_target)->y), FlxU_getDistance(_t1, FlxPoint_new(self->x, self->y))) / self->_radius);
		if (radial < 0) {
			radial = 0;
		}
		if (radial > 1) {
			radial = 1;
		}
		if (self->_pan) {
			d = ((Number)((AS3_NN(FlxObject *, self->_target)->x - self->x)) / self->_radius);
			if (d < (-1)) {
				d = (-1);
			} else if (d > 1) {
				d = 1;
			}
			AS3_NN(SoundTransform *, self->_transform)->pan = d;
		}
	}
	/* Cross-fading volume control */
	if (self->_fadeOutTimer > 0) {
		self->_fadeOutTimer -= FlxG_elapsed;
		if (self->_fadeOutTimer <= 0) {
			if (self->_pauseOnFadeOut) {
				FlxSound_pause((FlxSound *)self);
			} else {
				FlxSound_stop((FlxSound *)self);
			}
		}
		fade = ((Number)self->_fadeOutTimer / self->_fadeOutTotal);
		if (fade < 0) {
			fade = 0;
		}
	} else if (self->_fadeInTimer > 0) {
		self->_fadeInTimer -= FlxG_elapsed;
		fade = ((Number)self->_fadeInTimer / self->_fadeInTotal);
		if (fade < 0) {
			fade = 0;
		}
		fade = (1 - fade);
	}
	self->_volumeAdjust = (radial * fade);
	FlxSound_updateTransform((FlxSound *)self);
	if (((AS3_NN(SoundTransform *, self->_transform)->volume > 0)) && ((self->_channel != NULL))) {
		self->amplitudeLeft = ((Number)(AS3_NN(SoundChannel *, self->_channel)->leftPeak) / (AS3_NN(SoundTransform *, self->_transform)->volume));
		self->amplitudeRight = ((Number)(AS3_NN(SoundChannel *, self->_channel)->rightPeak) / (AS3_NN(SoundTransform *, self->_transform)->volume));
		self->amplitude = (((self->amplitudeLeft + self->amplitudeRight)) * 0.5);
	}
}

void FlxSound_kill(FlxSound *self)
{
	AS3_SELF(self);
	SUPER(FlxBasic_kill((FlxBasic *)self));
	if (self->_channel != NULL) {
		FlxSound_stop((FlxSound *)self);
	}
}

/**
 * One of two main setup functions for sounds, this function loads a sound from an embedded MP3.
 *
 * @param	EmbeddedSound	An embedded Class object representing an MP3 file.
 * @param	Looped			Whether or not this sound should loop endlessly.
 * @param	AutoDestroy		Whether or not this <code>FlxSound</code> instance should be destroyed when the sound finishes playing.  Default value is false, but FlxG.play() and FlxG.stream() will set it to true by default.
 *
 * @return	This <code>FlxSound</code> instance (nice for chaining stuff together, if you're into that).
 */
FlxSound *FlxSound_loadEmbedded(FlxSound *self, const void *EmbeddedSound, bool Looped, bool AutoDestroy)
{
	AS3_SELF(self);
	FlxSound_stop((FlxSound *)self);
	FlxSound_createSound((FlxSound *)self);
	AS3_STORE_FIELD(Sound *, self, self->_sound, AS3_ANY_TO(Sound *, as3_newv(EmbeddedSound, 0, NULL), &Sound_class));
	/* NOTE: can't pull ID3 info from embedded sound currently */
	self->_looped = Looped;
	FlxSound_updateTransform((FlxSound *)self);
	self->exists = true;
	return self;
	return NULL;
}

/**
 * One of two main setup functions for sounds, this function loads a sound from a URL.
 *
 * @param	EmbeddedSound	A string representing the URL of the MP3 file you want to play.
 * @param	Looped			Whether or not this sound should loop endlessly.
 * @param	AutoDestroy		Whether or not this <code>FlxSound</code> instance should be destroyed when the sound finishes playing.  Default value is false, but FlxG.play() and FlxG.stream() will set it to true by default.
 *
 * @return	This <code>FlxSound</code> instance (nice for chaining stuff together, if you're into that).
 */
FlxSound *FlxSound_loadStream(FlxSound *self, const char *SoundURL, bool Looped, bool AutoDestroy)
{
	AS3_SELF(self);
	FlxSound_stop((FlxSound *)self);
	FlxSound_createSound((FlxSound *)self);
	AS3_STORE_FIELD(Sound *, self, self->_sound, Sound_new(NULL, NULL));
	V_EventDispatcher_addEventListener(self->_sound, Event_ID3, any_fn(self, (void *)FlxSound_gotID3), false, 0, false);
	Sound_load((Sound *)self->_sound, URLRequest_new(SoundURL), NULL);
	self->_looped = Looped;
	FlxSound_updateTransform((FlxSound *)self);
	self->exists = true;
	return self;
	return NULL;
}

/**
 * Call this function if you want this sound's volume to change
 * based on distance from a particular FlxCore object.
 *
 * @param	X		The X position of the sound.
 * @param	Y		The Y position of the sound.
 * @param	Object	The object you want to track.
 * @param	Radius	The maximum distance this sound can travel.
 * @param	Pan		Whether the sound should pan in addition to the volume changes (default: true).
 *
 * @return	This FlxSound instance (nice for chaining stuff together, if you're into that).
 */
FlxSound *FlxSound_proximity(FlxSound *self, Number X, Number Y, FlxObject *Object, Number Radius, bool Pan)
{
	AS3_SELF(self);
	self->x = X;
	self->y = Y;
	AS3_STORE_FIELD(FlxObject *, self, self->_target, Object);
	self->_radius = Radius;
	self->_pan = Pan;
	return self;
	return NULL;
}

/**
 * Call this function to play the sound - also works on paused sounds.
 *
 * @param	ForceRestart	Whether to start the sound over or not.  Default value is false, meaning if the sound is already playing or was paused when you call <code>play()</code>, it will continue playing from its current position, NOT start again from the beginning.
 */
void FlxSound_play(FlxSound *self, bool ForceRestart)
{
	bool oldAutoDestroy = false;
	AS3_SELF(self);
	if (self->_position < 0) {
		return;
	}
	if (ForceRestart) {
		oldAutoDestroy = self->autoDestroy;
		self->autoDestroy = false;
		FlxSound_stop((FlxSound *)self);
		self->autoDestroy = oldAutoDestroy;
	}
	if (self->_looped) {
		if (self->_position == 0) {
			if (self->_channel == NULL) {
				AS3_STORE_FIELD(SoundChannel *, self, self->_channel, Sound_play((Sound *)self->_sound, 0, 9999, self->_transform));
			}
			if (self->_channel == NULL) {
				self->exists = false;
			}
		} else {
			AS3_STORE_FIELD(SoundChannel *, self, self->_channel, Sound_play((Sound *)self->_sound, self->_position, 0, self->_transform));
			if (self->_channel == NULL) {
				self->exists = false;
			} else {
				V_EventDispatcher_addEventListener(self->_channel, Event_SOUND_COMPLETE, any_fn(self, (void *)FlxSound_looped), false, 0, false);
			}
		}
	} else {
		if (self->_position == 0) {
			if (self->_channel == NULL) {
				AS3_STORE_FIELD(SoundChannel *, self, self->_channel, Sound_play((Sound *)self->_sound, 0, 0, self->_transform));
				if (self->_channel == NULL) {
					self->exists = false;
				} else {
					V_EventDispatcher_addEventListener(self->_channel, Event_SOUND_COMPLETE, any_fn(self, (void *)FlxSound_stopped), false, 0, false);
				}
			}
		} else {
			AS3_STORE_FIELD(SoundChannel *, self, self->_channel, Sound_play((Sound *)self->_sound, self->_position, 0, self->_transform));
			if (self->_channel == NULL) {
				self->exists = false;
			}
		}
	}
	self->active = ((self->_channel != NULL));
	self->_position = 0;
}

/**
 * Unpause a sound.  Only works on sounds that have been paused.
 */
void FlxSound_resume(FlxSound *self)
{
	AS3_SELF(self);
	if (self->_position <= 0) {
		return;
	}
	if (self->_looped) {
		AS3_STORE_FIELD(SoundChannel *, self, self->_channel, Sound_play((Sound *)self->_sound, self->_position, 0, self->_transform));
		if (self->_channel == NULL) {
			self->exists = false;
		} else {
			V_EventDispatcher_addEventListener(self->_channel, Event_SOUND_COMPLETE, any_fn(self, (void *)FlxSound_looped), false, 0, false);
		}
	} else {
		AS3_STORE_FIELD(SoundChannel *, self, self->_channel, Sound_play((Sound *)self->_sound, self->_position, 0, self->_transform));
		if (self->_channel == NULL) {
			self->exists = false;
		}
	}
	self->active = ((self->_channel != NULL));
}

/**
 * Call this function to pause this sound.
 */
void FlxSound_pause(FlxSound *self)
{
	AS3_SELF(self);
	if (self->_channel == NULL) {
		self->_position = (-1);
		return;
	}
	self->_position = SoundChannel_get_position(self->_channel);
	SoundChannel_stop((SoundChannel *)self->_channel);
	if (self->_looped) {
		while (self->_position >= Sound_get_length(self->_sound)) {
			self->_position -= Sound_get_length(self->_sound);
		}
	}
	if (self->_position <= 0) {
		self->_position = 1;
	}
	AS3_STORE_FIELD(SoundChannel *, self, self->_channel, NULL);
	self->active = false;
}

/**
 * Call this function to stop this sound.
 */
void FlxSound_stop(FlxSound *self)
{
	AS3_SELF(self);
	self->_position = 0;
	if (self->_channel != NULL) {
		SoundChannel_stop((SoundChannel *)self->_channel);
		FlxSound_stopped((FlxSound *)self, NULL);
	}
}

/**
 * Call this function to make this sound fade out over a certain time interval.
 *
 * @param	Seconds			The amount of time the fade out operation should take.
 * @param	PauseInstead	Tells the sound to pause on fadeout, instead of stopping.
 */
void FlxSound_fadeOut(FlxSound *self, Number Seconds, bool PauseInstead)
{
	AS3_SELF(self);
	self->_pauseOnFadeOut = PauseInstead;
	self->_fadeInTimer = 0;
	self->_fadeOutTimer = Seconds;
	self->_fadeOutTotal = self->_fadeOutTimer;
}

/**
 * Call this function to make a sound fade in over a certain
 * time interval (calls <code>play()</code> automatically).
 *
 * @param	Seconds		The amount of time the fade-in operation should take.
 */
void FlxSound_fadeIn(FlxSound *self, Number Seconds)
{
	AS3_SELF(self);
	self->_fadeOutTimer = 0;
	self->_fadeInTimer = Seconds;
	self->_fadeInTotal = self->_fadeInTimer;
	FlxSound_play((FlxSound *)self, false);
}

/**
 * Set <code>volume</code> to a value between 0 and 1 to change how this sound is.
 */
Number FlxSound_get_volume(FlxSound *self)
{
	AS3_SELF(self);
	return self->_volume;
	return NAN;
}

/**
 * @private
 */
void FlxSound_set_volume(FlxSound *self, Number Volume)
{
	AS3_SELF(self);
	self->_volume = Volume;
	if (self->_volume < 0) {
		self->_volume = 0;
	} else if (self->_volume > 1) {
		self->_volume = 1;
	}
	FlxSound_updateTransform((FlxSound *)self);
}

/**
 * Returns the currently selected "real" volume of the sound (takes fades and proximity into account).
 *
 * @return	The adjusted volume of the sound.
 */
Number FlxSound_getActualVolume(FlxSound *self)
{
	AS3_SELF(self);
	return (self->_volume * self->_volumeAdjust);
	return NAN;
}

/**
 * Call after adjusting the volume to update the sound channel's settings.
 */
void FlxSound_updateTransform(FlxSound *self)
{
	AS3_SELF(self);
	AS3_NN(SoundTransform *, self->_transform)->volume = (((((FlxG_mute ? 0 : 1)) * FlxG_get_volume()) * self->_volume) * self->_volumeAdjust);
	if (self->_channel != NULL) {
		SoundChannel_set_soundTransform(self->_channel, self->_transform);
	}
}

/**
 * An internal helper function used to help Flash resume playing a looped sound.
 *
 * @param	event		An <code>Event</code> object.
 */
void FlxSound_looped(FlxSound *self, Event *event)
{
	AS3_SELF(self);
	if (self->_channel == NULL) {
		return;
	}
	V_EventDispatcher_removeEventListener(self->_channel, Event_SOUND_COMPLETE, any_fn(self, (void *)FlxSound_looped), false);
	AS3_STORE_FIELD(SoundChannel *, self, self->_channel, NULL);
	FlxSound_play((FlxSound *)self, false);
}

/**
 * An internal helper function used to help Flash clean up and re-use finished sounds.
 *
 * @param	event		An <code>Event</code> object.
 */
void FlxSound_stopped(FlxSound *self, Event *event)
{
	AS3_SELF(self);
	if (!self->_looped) {
		V_EventDispatcher_removeEventListener(self->_channel, Event_SOUND_COMPLETE, any_fn(self, (void *)FlxSound_stopped), false);
	} else {
		V_EventDispatcher_removeEventListener(self->_channel, Event_SOUND_COMPLETE, any_fn(self, (void *)FlxSound_looped), false);
	}
	AS3_STORE_FIELD(SoundChannel *, self, self->_channel, NULL);
	self->active = false;
	if (self->autoDestroy) {
		V_FlxBasic_destroy(self);
	}
}

/**
 * Internal event handler for ID3 info (i.e. fetching the song name).
 *
 * @param	event	An <code>Event</code> object.
 */
void FlxSound_gotID3(FlxSound *self, Event *event)
{
	AS3_SELF(self);
	FlxG_log(any_str("got ID3 info!"));
	if (any_to_num(dyn_get_site(&_dx2, NULL, dyn_get_site(&_dx1, NULL, AS3_NN(Sound *, self->_sound)->id3, "songName"), "length")) > 0) {
		AS3_STORE_FIELD(const char *, self, self->name, any_coerce_str(dyn_get_site(&_dx3, NULL, AS3_NN(Sound *, self->_sound)->id3, "songName")));
	}
	if (any_to_num(dyn_get_site(&_dx5, NULL, dyn_get_site(&_dx4, NULL, AS3_NN(Sound *, self->_sound)->id3, "artist"), "length")) > 0) {
		AS3_STORE_FIELD(const char *, self, self->artist, any_coerce_str(dyn_get_site(&_dx6, NULL, AS3_NN(Sound *, self->_sound)->id3, "artist")));
	}
	V_EventDispatcher_removeEventListener(self->_sound, Event_ID3, any_fn(self, (void *)FlxSound_gotID3), false);
}

void FlxSound_static_init(void)
{
}
