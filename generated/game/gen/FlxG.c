/* org/flixel/FlxG.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */

const char *FlxG_LIBRARY_NAME = "flixel";
uint32_t FlxG_LIBRARY_MAJOR_VERSION = 2;
uint32_t FlxG_LIBRARY_MINOR_VERSION = 55;
uint32_t FlxG_DEBUGGER_STANDARD = 0;
uint32_t FlxG_DEBUGGER_MICRO = 1;
uint32_t FlxG_DEBUGGER_BIG = 2;
uint32_t FlxG_DEBUGGER_TOP = 3;
uint32_t FlxG_DEBUGGER_LEFT = 4;
uint32_t FlxG_DEBUGGER_RIGHT = 5;
uint32_t FlxG_RED = 0xffff0012u;
uint32_t FlxG_GREEN = 0xff00f225u;
uint32_t FlxG_BLUE = 0xff0090e9u;
uint32_t FlxG_PINK = 0xfff01effu;
uint32_t FlxG_WHITE = 0xffffffffu;
uint32_t FlxG_BLACK = 0xff000000u;
FlxGame *FlxG__game;
bool FlxG_paused;
bool FlxG_debug;
Number FlxG_elapsed = NAN;
Number FlxG_timeScale = NAN;
uint32_t FlxG_width;
uint32_t FlxG_height;
FlxRect *FlxG_worldBounds;
uint32_t FlxG_worldDivisions;
bool FlxG_visualDebug;
bool FlxG_mobile;
Number FlxG_globalSeed = NAN;
As3List *FlxG_levels;
int32_t FlxG_level;
As3List *FlxG_scores;
int32_t FlxG_score;
As3List *FlxG_saves;
int32_t FlxG_save;
Mouse *FlxG_mouse;
Keyboard *FlxG_keys;
FlxSound *FlxG_music;
FlxGroup *FlxG_sounds;
bool FlxG_mute;
Number FlxG__volume = NAN;
As3List *FlxG_cameras;
FlxCamera *FlxG_camera;
bool FlxG_useBufferLocking;
Rectangle *FlxG__cameraRect;
As3List *FlxG_plugins;
Any FlxG_volumeHandler = {.tag = ANY_T_NULL};
Sprite *FlxG_flashGfxSprite;
Graphics *FlxG_flashGfx;
Any FlxG__cache = {.tag = ANY_T_NULL};

const As3Class FlxG_class = {
	"FlxG", NULL, (void *(*)(void))FlxG_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

FlxG *FlxG_new(void)
{
	FlxG *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxG_class;
	FlxG_ctor(self);
	return self;
}

/**
 * This is a global helper class full of useful functions for audio,
 * input, basic info, and the camera system among other things.
 * Utilities for maths and color and things can be found in <code>FlxU</code>.
 * <code>FlxG</code> is specifically for Flixel-specific properties.
 *
 * @author	Adam Atomic
 */
void FlxG_ctor(FlxG *self)
{
}

const char *FlxG_getLibraryName(void)
{
	return AS3_CAT(FlxG_LIBRARY_NAME, " v", as3_num_str(FlxG_LIBRARY_MAJOR_VERSION), ".", as3_num_str(FlxG_LIBRARY_MINOR_VERSION));
	return NULL;
}

/**
 * Log data to the debugger.
 *
 * @param	Data		Anything you want to log to the console.
 */
void FlxG_log(Any Data)
{
	if (((FlxG__game != NULL)) && ((AS3_NN(FlxGame *, FlxG__game)->_debugger != NULL))) {
		Log_add((Log *)(AS3_NN(FlxDebugger *, AS3_NN(FlxGame *, FlxG__game)->_debugger)->log_), ((any_is_null(Data)) ? "ERROR: null object" : any_to_str(Data)));
	}
}

/**
 * Add a variable to the watch list in the debugger.
 * This lets you see the value of the variable all the time.
 *
 * @param	AnyObject		A reference to any object in your game, e.g. Player or Robot or this.
 * @param	VariableName	The name of the variable you want to watch, in quotes, as a string: e.g. "speed" or "health".
 * @param	DisplayName		Optional, display your own string instead of the class name + variable name: e.g. "enemy count".
 */
void FlxG_watch(Any AnyObject, const char *VariableName, const char *DisplayName)
{
	if (((FlxG__game != NULL)) && ((AS3_NN(FlxGame *, FlxG__game)->_debugger != NULL))) {
		Watch_add((Watch *)(AS3_NN(FlxDebugger *, AS3_NN(FlxGame *, FlxG__game)->_debugger)->watch), AnyObject, VariableName, DisplayName);
	}
}

/**
 * Remove a variable from the watch list in the debugger.
 * Don't pass a Variable Name to remove all watched variables for the specified object.
 *
 * @param	AnyObject		A reference to any object in your game, e.g. Player or Robot or this.
 * @param	VariableName	The name of the variable you want to watch, in quotes, as a string: e.g. "speed" or "health".
 */
void FlxG_unwatch(Any AnyObject, const char *VariableName)
{
	if (((FlxG__game != NULL)) && ((AS3_NN(FlxGame *, FlxG__game)->_debugger != NULL))) {
		Watch_remove((Watch *)(AS3_NN(FlxDebugger *, AS3_NN(FlxGame *, FlxG__game)->_debugger)->watch), AnyObject, VariableName);
	}
}

/**
 * How many times you want your game to update each second.
 * More updates usually means better collisions and smoother motion.
 * NOTE: This is NOT the same thing as the Flash Player framerate!
 */
Number FlxG_get_framerate(void)
{
	return ((Number)1000 / (AS3_NN(FlxGame *, FlxG__game)->_step));
	return NAN;
}

/**
 * @private
 */
void FlxG_set_framerate(Number Framerate)
{
	AS3_NN(FlxGame *, FlxG__game)->_step = AS3_UINT(((Number)1000 / Framerate));
	if (AS3_NN(FlxGame *, FlxG__game)->_maxAccumulation < AS3_NN(FlxGame *, FlxG__game)->_step) {
		AS3_NN(FlxGame *, FlxG__game)->_maxAccumulation = AS3_NN(FlxGame *, FlxG__game)->_step;
	}
}

/**
 * How many times you want your game to update each second.
 * More updates usually means better collisions and smoother motion.
 * NOTE: This is NOT the same thing as the Flash Player framerate!
 */
Number FlxG_get_flashFramerate(void)
{
	if (DisplayObject_get_root((DisplayObject *)FlxG__game) != NULL) {
		return AS3_NN(Stage *, DisplayObject_get_stage((DisplayObject *)FlxG__game))->frameRate;
	} else {
		return 0;
	}
	return NAN;
}

/**
 * @private
 */
void FlxG_set_flashFramerate(Number Framerate)
{
	AS3_NN(FlxGame *, FlxG__game)->_flashFramerate = AS3_UINT(Framerate);
	if (DisplayObject_get_root((DisplayObject *)FlxG__game) != NULL) {
		AS3_NN(Stage *, DisplayObject_get_stage((DisplayObject *)FlxG__game))->frameRate = (Number)(AS3_NN(FlxGame *, FlxG__game)->_flashFramerate);
	}
	AS3_NN(FlxGame *, FlxG__game)->_maxAccumulation = AS3_UINT((((Number)2000 / (AS3_NN(FlxGame *, FlxG__game)->_flashFramerate)) - 1));
	if (AS3_NN(FlxGame *, FlxG__game)->_maxAccumulation < AS3_NN(FlxGame *, FlxG__game)->_step) {
		AS3_NN(FlxGame *, FlxG__game)->_maxAccumulation = AS3_NN(FlxGame *, FlxG__game)->_step;
	}
}

/**
 * Generates a random number.  Deterministic, meaning safe
 * to use if you want to record replays in random environments.
 *
 * @return	A <code>Number</code> between 0 and 1.
 */
Number FlxG_random(void)
{
	return (FlxG_globalSeed = FlxU_srand(FlxG_globalSeed));
	return NAN;
}

/**
 * Shuffles the entries in an array into a new random order.
 * <code>FlxG.shuffle()</code> is deterministic and safe for use with replays/recordings.
 * HOWEVER, <code>FlxU.shuffle()</code> is NOT deterministic and unsafe for use with replays/recordings.
 *
 * @param	A				A Flash <code>Array</code> object containing...stuff.
 * @param	HowManyTimes	How many swaps to perform during the shuffle operation.  Good rule of thumb is 2-4 times as many objects are in the list.
 *
 * @return	The same Flash <code>Array</code> object that you passed in in the first place.
 */
As3List *FlxG_shuffle(As3List *Objects, uint32_t HowManyTimes)
{
	uint32_t i = 0;
	uint32_t index1 = 0;
	uint32_t index2 = 0;
	Any object = ANY_NULL;
	i = 0;
	while (i < HowManyTimes) {
		index1 = AS3_UINT((FlxG_random() * AS3_NN(As3List *, Objects)->length));
		index2 = AS3_UINT((FlxG_random() * AS3_NN(As3List *, Objects)->length));
		object = List_get(Objects, (int32_t)(index2));
		List_set(Objects, (int32_t)(index2), List_get(Objects, (int32_t)(index1)));
		List_set(Objects, (int32_t)(index1), object);
		i++;
	}
	return Objects;
	return NULL;
}

/**
 * Fetch a random entry from the given array.
 * Will return null if random selection is missing, or array has no entries.
 * <code>FlxG.getRandom()</code> is deterministic and safe for use with replays/recordings.
 * HOWEVER, <code>FlxU.getRandom()</code> is NOT deterministic and unsafe for use with replays/recordings.
 *
 * @param	Objects		A Flash array of objects.
 * @param	StartIndex	Optional offset off the front of the array. Default value is 0, or the beginning of the array.
 * @param	Length		Optional restriction on the number of values you want to randomly select from.
 *
 * @return	The random object that was selected.
 */
Any FlxG_getRandom(As3List *Objects, uint32_t StartIndex, uint32_t Length)
{
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	int64_t _t3;
	if (Objects != NULL) {
		l = Length;
		if ((((int64_t)l == (int64_t)0)) || (((int64_t)l > (int64_t)((int64_t)(AS3_NN(As3List *, Objects)->length) - StartIndex)))) {
			l = (uint32_t)(((int64_t)(AS3_NN(As3List *, Objects)->length) - StartIndex));
		}
		if ((int64_t)l > (int64_t)0) {
			return (_t1 = Objects, _t3 = (_t2 = StartIndex, ((int64_t)_t2 + (AS3_UINT((FlxG_random() * l))))), List_get(_t1, (int32_t)(uint32_t)(_t3)));
		}
	}
	return any_obj(NULL);
	return ANY_NULL;
}

/**
 * Load replay data from a string and play it back.
 *
 * @param	Data		The replay that you want to load.
 * @param	State		Optional parameter: if you recorded a state-specific demo or cutscene, pass a new instance of that state here.
 * @param	CancelKeys	Optional parameter: an array of string names of keys (see FlxKeyboard) that can be pressed to cancel the playback, e.g. ["ESCAPE","ENTER"].  Also accepts 2 custom key names: "ANY" and "MOUSE" (fairly self-explanatory I hope!).
 * @param	Timeout		Optional parameter: set a time limit for the replay.  CancelKeys will override this if pressed.
 * @param	Callback	Optional parameter: if set, called when the replay finishes.  Running to the end, CancelKeys, and Timeout will all trigger Callback(), but only once, and CancelKeys and Timeout will NOT call FlxG.stopReplay() if Callback is set!
 */
void FlxG_loadReplay(const char *Data, FlxState *State, As3List *CancelKeys, Number Timeout, Any Callback)
{
	FlxReplay_load((FlxReplay *)(AS3_NN(FlxGame *, FlxG__game)->_replay), Data);
	if (State == NULL) {
		FlxG_resetGame();
	} else {
		FlxG_switchState(State);
	}
	AS3_STORE_FIELD(As3List *, AS3_NN(FlxGame *, FlxG__game), AS3_NN(FlxGame *, FlxG__game)->_replayCancelKeys, CancelKeys);
	AS3_NN(FlxGame *, FlxG__game)->_replayTimer = AS3_INT((Timeout * 1000));
	AS3_STORE_WB_ANY(AS3_NN(FlxGame *, FlxG__game)->_replayCallback, Callback);
	AS3_NN(FlxGame *, FlxG__game)->_replayRequested = true;
}

/**
 * Resets the game or state and replay requested flag.
 *
 * @param	StandardMode	If true, reload entire game, else just reload current game state.
 */
void FlxG_reloadReplay(bool StandardMode)
{
	if (StandardMode) {
		FlxG_resetGame();
	} else {
		FlxG_resetState();
	}
	if (AS3_NN(FlxReplay *, AS3_NN(FlxGame *, FlxG__game)->_replay)->frameCount > 0) {
		AS3_NN(FlxGame *, FlxG__game)->_replayRequested = true;
	}
}

/**
 * Stops the current replay.
 */
void FlxG_stopReplay(void)
{
	AS3_NN(FlxGame *, FlxG__game)->_replaying = false;
	if (AS3_NN(FlxGame *, FlxG__game)->_debugger != NULL) {
		VCR_stopped((VCR *)(AS3_NN(FlxDebugger *, AS3_NN(FlxGame *, FlxG__game)->_debugger)->vcr));
	}
	FlxG_resetInput();
}

/**
 * Resets the game or state and requests a new recording.
 *
 * @param	StandardMode	If true, reset the entire game, else just reset the current state.
 */
void FlxG_recordReplay(bool StandardMode)
{
	if (StandardMode) {
		FlxG_resetGame();
	} else {
		FlxG_resetState();
	}
	AS3_NN(FlxGame *, FlxG__game)->_recordingRequested = true;
}

/**
 * Stop recording the current replay and return the replay data.
 *
 * @return	The replay data in simple ASCII format (see <code>FlxReplay.save()</code>).
 */
const char *FlxG_stopRecording(void)
{
	AS3_NN(FlxGame *, FlxG__game)->_recording = false;
	if (AS3_NN(FlxGame *, FlxG__game)->_debugger != NULL) {
		VCR_stopped((VCR *)(AS3_NN(FlxDebugger *, AS3_NN(FlxGame *, FlxG__game)->_debugger)->vcr));
	}
	return FlxReplay_save((FlxReplay *)(AS3_NN(FlxGame *, FlxG__game)->_replay));
	return NULL;
}

/**
 * Request a reset of the current game state.
 */
void FlxG_resetState(void)
{
	FlxGame *_t1;
	_t1 = FlxG__game, AS3_STORE_FIELD(FlxState *, AS3_NN(FlxGame *, _t1), AS3_NN(FlxGame *, _t1)->_requestedState, AS3_ANY_TO(FlxState *, as3_newv((FlxU_getClass(FlxU_getClassName(any_obj(AS3_NN(FlxGame *, FlxG__game)->_state), false))), 0, NULL), &FlxState_class));
}

/**
 * Like hitting the reset button on a game console, this will re-launch the game as if it just started.
 */
void FlxG_resetGame(void)
{
	AS3_NN(FlxGame *, FlxG__game)->_requestedReset = true;
}

/**
 * Reset the input helper objects (useful when changing screens or states)
 */
void FlxG_resetInput(void)
{
	Input_reset((Input *)FlxG_keys);
	Mouse_reset((Mouse *)FlxG_mouse);
}

/**
 * Set up and play a looping background soundtrack.
 *
 * @param	Music		The sound file you want to loop in the background.
 * @param	Volume		How loud the sound should be, from 0 to 1.
 */
void FlxG_playMusic(const void *Music, Number Volume)
{
	if (FlxG_music == NULL) {
		FlxG_music = FlxSound_new();
	} else if (AS3_NN(FlxSound *, FlxG_music)->active) {
		FlxSound_stop((FlxSound *)FlxG_music);
	}
	FlxSound_loadEmbedded((FlxSound *)FlxG_music, Music, true, false);
	FlxSound_set_volume(FlxG_music, Volume);
	AS3_NN(FlxSound *, FlxG_music)->survive = true;
	FlxSound_play((FlxSound *)FlxG_music, false);
}

/**
 * Creates a new sound object.
 *
 * @param	EmbeddedSound	The embedded sound resource you want to play.  To stream, use the optional URL parameter instead.
 * @param	Volume			How loud to play it (0 to 1).
 * @param	Looped			Whether to loop this sound.
 * @param	AutoDestroy		Whether to destroy this sound when it finishes playing.  Leave this value set to "false" if you want to re-use this <code>FlxSound</code> instance.
 * @param	AutoPlay		Whether to play the sound.
 * @param	URL				Load a sound from an external web resource instead.  Only used if EmbeddedSound = null.
 *
 * @return	A <code>FlxSound</code> object.
 */
FlxSound *FlxG_loadSound(const void *EmbeddedSound, Number Volume, bool Looped, bool AutoDestroy, bool AutoPlay, const char *URL)
{
	FlxSound *sound = NULL;
	if (((EmbeddedSound == NULL)) && ((URL == NULL))) {
		FlxG_log(any_str("WARNING: FlxG.loadSound() requires either\nan embedded sound or a URL to work."));
		return NULL;
	}
	sound = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)FlxG_sounds, &FlxSound_class), FlxSound);
	if (EmbeddedSound != NULL) {
		FlxSound_loadEmbedded((FlxSound *)sound, EmbeddedSound, Looped, AutoDestroy);
	} else {
		FlxSound_loadStream((FlxSound *)sound, URL, Looped, AutoDestroy);
	}
	FlxSound_set_volume(sound, Volume);
	if (AutoPlay) {
		FlxSound_play((FlxSound *)sound, false);
	}
	return sound;
	return NULL;
}

/**
 * Creates a new sound object from an embedded <code>Class</code> object.
 * NOTE: Just calls FlxG.loadSound() with AutoPlay == true.
 *
 * @param	EmbeddedSound	The sound you want to play.
 * @param	Volume			How loud to play it (0 to 1).
 * @param	Looped			Whether to loop this sound.
 * @param	AutoDestroy		Whether to destroy this sound when it finishes playing.  Leave this value set to "false" if you want to re-use this <code>FlxSound</code> instance.
 *
 * @return	A <code>FlxSound</code> object.
 */
FlxSound *FlxG_play(const void *EmbeddedSound, Number Volume, bool Looped, bool AutoDestroy)
{
	return FlxG_loadSound(EmbeddedSound, Volume, Looped, AutoDestroy, true, NULL);
	return NULL;
}

/**
 * Creates a new sound object from a URL.
 * NOTE: Just calls FlxG.loadSound() with AutoPlay == true.
 *
 * @param	URL		The URL of the sound you want to play.
 * @param	Volume	How loud to play it (0 to 1).
 * @param	Looped	Whether or not to loop this sound.
 * @param	AutoDestroy		Whether to destroy this sound when it finishes playing.  Leave this value set to "false" if you want to re-use this <code>FlxSound</code> instance.
 *
 * @return	A FlxSound object.
 */
FlxSound *FlxG_stream(const char *URL, Number Volume, bool Looped, bool AutoDestroy)
{
	return FlxG_loadSound(NULL, Volume, Looped, AutoDestroy, true, URL);
	return NULL;
}

/**
 * Set <code>volume</code> to a number between 0 and 1 to change the global volume.
 *
 * @default 0.5
 */
Number FlxG_get_volume(void)
{
	return FlxG__volume;
	return NAN;
}

/**
 * @private
 */
void FlxG_set_volume(Number Volume)
{
	FlxG__volume = Volume;
	if (FlxG__volume < 0) {
		FlxG__volume = 0;
	} else if (FlxG__volume > 1) {
		FlxG__volume = 1;
	}
	if (!any_is_null(FlxG_volumeHandler)) {
		any_callv(FlxG_volumeHandler, 1, (Any[]){any_num((FlxG_mute ? 0 : FlxG__volume))});
	}
}

/**
 * Called by FlxGame on state changes to stop and destroy sounds.
 *
 * @param	ForceDestroy		Kill sounds even if they're flagged <code>survive</code>.
 */
void FlxG_destroySounds(bool ForceDestroy)
{
	uint32_t i = 0;
	FlxSound *sound = NULL;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	if (((FlxG_music != NULL)) && ((ForceDestroy || !(AS3_NN(FlxSound *, FlxG_music)->survive)))) {
		V_FlxBasic_destroy(FlxG_music);
		FlxG_music = NULL;
	}
	i = 0;
	l = AS3_NN(As3List *, AS3_NN(FlxGroup *, FlxG_sounds)->members)->length;
	while (i < l) {
		sound = AS3_AS(any_to_inst((_t1 = AS3_NN(FlxGroup *, FlxG_sounds)->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxSound);
		if (((sound != NULL)) && ((ForceDestroy || !(AS3_NN(FlxSound *, sound)->survive)))) {
			V_FlxBasic_destroy(sound);
		}
	}
}

/**
 * Called by the game loop to make sure the sounds get updated each frame.
 */
void FlxG_updateSounds(void)
{
	if (((FlxG_music != NULL)) && AS3_NN(FlxSound *, FlxG_music)->active) {
		V_FlxBasic_update(FlxG_music);
	}
	if (((FlxG_sounds != NULL)) && AS3_NN(FlxGroup *, FlxG_sounds)->active) {
		V_FlxBasic_update(FlxG_sounds);
	}
}

/**
 * Pause all sounds currently playing.
 */
void FlxG_pauseSounds(void)
{
	uint32_t i = 0;
	FlxSound *sound = NULL;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	if ((((FlxG_music != NULL)) && AS3_NN(FlxSound *, FlxG_music)->exists) && AS3_NN(FlxSound *, FlxG_music)->active) {
		FlxSound_pause((FlxSound *)FlxG_music);
	}
	i = 0;
	l = AS3_UINT(AS3_NN(FlxGroup *, FlxG_sounds)->length);
	while (i < l) {
		sound = AS3_AS(any_to_inst((_t1 = AS3_NN(FlxGroup *, FlxG_sounds)->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxSound);
		if ((((sound != NULL)) && AS3_NN(FlxSound *, sound)->exists) && AS3_NN(FlxSound *, sound)->active) {
			FlxSound_pause((FlxSound *)sound);
		}
	}
}

/**
 * Resume playing existing sounds.
 */
void FlxG_resumeSounds(void)
{
	uint32_t i = 0;
	FlxSound *sound = NULL;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	if (((FlxG_music != NULL)) && AS3_NN(FlxSound *, FlxG_music)->exists) {
		FlxSound_play((FlxSound *)FlxG_music, false);
	}
	i = 0;
	l = AS3_UINT(AS3_NN(FlxGroup *, FlxG_sounds)->length);
	while (i < l) {
		sound = AS3_AS(any_to_inst((_t1 = AS3_NN(FlxGroup *, FlxG_sounds)->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxSound);
		if (((sound != NULL)) && AS3_NN(FlxSound *, sound)->exists) {
			FlxSound_resume((FlxSound *)sound);
		}
	}
}

/**
 * Check the local bitmap cache to see if a bitmap with this key has been loaded already.
 *
 * @param	Key		The string key identifying the bitmap.
 *
 * @return	Whether or not this file can be found in the cache.
 */
bool FlxG_checkBitmapCache(const char *Key)
{
	return ((!any_eq(dyn_index_in(NULL, FlxG__cache, any_str(Key)), ANY_UNDEF)) && (!any_is_null(dyn_index_in(NULL, FlxG__cache, any_str(Key)))));
	return false;
}

/**
 * Generates a new <code>BitmapData</code> object (a colored square) and caches it.
 *
 * @param	Width	How wide the square should be.
 * @param	Height	How high the square should be.
 * @param	Color	What color the square should be (0xAARRGGBB)
 * @param	Unique	Ensures that the bitmap data uses a new slot in the cache.
 * @param	Key		Force the cache to use a specific Key to index the bitmap.
 *
 * @return	The <code>BitmapData</code> we just created.
 */
BitmapData *FlxG_createBitmap(uint32_t Width, uint32_t Height, uint32_t Color, bool Unique, const char *Key)
{
	uint32_t inc = 0;
	const char *ukey = NULL;
	Any _t1;
	const char *_t2;
	BitmapData *_t3;
	if (Key == NULL) {
		Key = AS3_CAT(as3_num_str(Width), "x", as3_num_str(Height), ":", as3_num_str(Color));
		if (Unique && FlxG_checkBitmapCache(Key)) {
			inc = 0;
			do {
				ukey = AS3_CAT(as3_str_or_empty(Key), as3_num_str(inc++));
			} while (FlxG_checkBitmapCache(ukey));
			Key = ukey;
		}
	}
	if (!(FlxG_checkBitmapCache(Key))) {
		_t1 = FlxG__cache, _t2 = Key, _t3 = BitmapData_new((int32_t)(Width), (int32_t)(Height), true, Color), dyn_index_set_in(NULL, _t1, any_str(_t2), any_obj(_t3));
	}
	return ((BitmapData *)any_to_obj(dyn_index_in(NULL, FlxG__cache, any_str(Key))));
	return NULL;
}

/**
 * Loads a bitmap from a file, caches it, and generates a horizontally flipped version if necessary.
 *
 * @param	Graphic		The image file that you want to load.
 * @param	Reverse		Whether to generate a flipped version.
 * @param	Unique		Ensures that the bitmap data uses a new slot in the cache.
 * @param	Key			Force the cache to use a specific Key to index the bitmap.
 *
 * @return	The <code>BitmapData</code> we just created.
 */
BitmapData *FlxG_addBitmap(const void *Graphic, bool Reverse, bool Unique, const char *Key)
{
	bool needReverse = false;
	uint32_t inc = 0;
	const char *ukey = NULL;
	BitmapData *pixels = NULL;
	BitmapData *newPixels = NULL;
	Matrix *mtx = NULL;
	Any _t1;
	const char *_t2;
	Any _t3;
	int32_t _t4;
	needReverse = false;
	if (Key == NULL) {
		Key = AS3_CAT(any_String(any_classref(Graphic)), ((Reverse ? "_REVERSE_" : "")));
		if (Unique && FlxG_checkBitmapCache(Key)) {
			inc = 0;
			do {
				ukey = AS3_CAT(as3_str_or_empty(Key), as3_num_str(inc++));
			} while (FlxG_checkBitmapCache(ukey));
			Key = ukey;
		}
	}
	/* If there is no data for this key, generate the requested graphic */
	if (!(FlxG_checkBitmapCache(Key))) {
		_t1 = FlxG__cache, _t2 = Key, _t3 = dyn_get_site(&_dx1, NULL, (as3_newv(Graphic, 0, NULL)), "bitmapData"), dyn_index_set_in(NULL, _t1, any_str(_t2), _t3);
		if (Reverse) {
			needReverse = true;
		}
	}
	pixels = ((BitmapData *)any_to_obj(dyn_index_in(NULL, FlxG__cache, any_str(Key))));
	if ((!needReverse && Reverse) && ((_t4 = pixels->width, any_eq(any_num(_t4), dyn_get_site(&_dx3, NULL, dyn_get_site(&_dx2, NULL, (as3_newv(Graphic, 0, NULL)), "bitmapData"), "width"))))) {
		needReverse = true;
	}
	if (needReverse) {
		newPixels = BitmapData_new(((int32_t)((uint32_t)pixels->width << (1 & 31))), pixels->height, true, AS3_UINT(0x00000000));
		BitmapData_draw((BitmapData *)newPixels, (const BitmapData *)pixels, NULL, NULL, NULL, NULL, false);
		mtx = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix));
		Matrix_scale((Matrix *)mtx, (-1), 1);
		Matrix_translate((Matrix *)mtx, newPixels->width, 0);
		BitmapData_draw((BitmapData *)newPixels, (const BitmapData *)pixels, (const Matrix *)mtx, NULL, NULL, NULL, false);
		pixels = newPixels;
		dyn_index_set_in(NULL, FlxG__cache, any_str(Key), any_obj(pixels));
	}
	return pixels;
	return NULL;
}

/**
 * Dumps the cache's image references.
 */
void FlxG_clearBitmapCache(void)
{
	FlxG__cache = any_obj(Dict_new());
}

/**
 * Read-only: retrieves the Flash stage object (required for event listeners)
 * Will be null if it's not safe/useful yet.
 */
Stage *FlxG_get_stage(void)
{
	if (DisplayObject_get_root((DisplayObject *)FlxG__game) != NULL) {
		return DisplayObject_get_stage((DisplayObject *)FlxG__game);
	}
	return NULL;
	return NULL;
}

/**
 * Read-only: access the current game state from anywhere.
 */
FlxState *FlxG_get_state(void)
{
	return AS3_NN(FlxGame *, FlxG__game)->_state;
	return NULL;
}

/**
 * Switch from the current game state to the one specified here.
 */
void FlxG_switchState(FlxState *State)
{
	AS3_STORE_FIELD(FlxState *, AS3_NN(FlxGame *, FlxG__game), AS3_NN(FlxGame *, FlxG__game)->_requestedState, State);
}

/**
 * Change the way the debugger's windows are laid out.
 *
 * @param	Layout		See the presets above (e.g. <code>DEBUGGER_MICRO</code>, etc).
 */
void FlxG_setDebuggerLayout(uint32_t Layout)
{
	if (AS3_NN(FlxGame *, FlxG__game)->_debugger != NULL) {
		FlxDebugger_setLayout((FlxDebugger *)(AS3_NN(FlxGame *, FlxG__game)->_debugger), Layout);
	}
}

/**
 * Just resets the debugger windows to whatever the last selected layout was (<code>DEBUGGER_STANDARD</code> by default).
 */
void FlxG_resetDebuggerLayout(void)
{
	if (AS3_NN(FlxGame *, FlxG__game)->_debugger != NULL) {
		FlxDebugger_resetLayout((FlxDebugger *)(AS3_NN(FlxGame *, FlxG__game)->_debugger));
	}
}

/**
 * Add a new camera object to the game.
 * Handy for PiP, split-screen, etc.
 *
 * @param	NewCamera	The camera you want to add.
 *
 * @return	This <code>FlxCamera</code> instance.
 */
FlxCamera *FlxG_addCamera(FlxCamera *NewCamera)
{
	DisplayObject *_t1;
	_t1 = (DisplayObject *)AS3_NN(FlxCamera *, NewCamera)->_flashSprite, DisplayObjectContainer_addChildAt((DisplayObjectContainer *)FlxG__game, _t1, DisplayObjectContainer_getChildIndex((DisplayObjectContainer *)FlxG__game, (DisplayObject *)AS3_NN(FlxGame *, FlxG__game)->_mouse));
	List_push(AS3_NN(As3List *, FlxG_cameras), any_obj(NewCamera));
	return NewCamera;
	return NULL;
}

/**
 * Remove a camera from the game.
 *
 * @param	Camera	The camera you want to remove.
 * @param	Destroy	Whether to call destroy() on the camera, default value is true.
 */
void FlxG_removeCamera(FlxCamera *volatile Camera, bool volatile Destroy)
{
	{
		As3Try _try1;
		bool _try1_pass = false;
		as3_try_enter(&_try1);
		if (setjmp(_try1.jb) == 0) {
			DisplayObjectContainer_removeChild((DisplayObjectContainer *)FlxG__game, (DisplayObject *)AS3_NN(FlxCamera *, Camera)->_flashSprite);
			as3_try_leave();
		}
		else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
			Error *E = AS3_ANY_TO(Error *, _try1.error, &Error_class);
			(void)E;
			FlxG_log(any_str("Error removing camera, not part of game."));
		}
		else
			_try1_pass = true; /* no catch for this error: on to the next try, after finally */
		if (_try1_pass)
			as3_throw(_try1.error);
	}
	if (Destroy) {
		V_FlxBasic_destroy(Camera);
	}
}

/**
 * Dumps all the current cameras and resets to just one camera.
 * Handy for doing split-screen especially.
 *
 * @param	NewCamera	Optional; specify a specific camera object to be the new main camera.
 */
void FlxG_resetCameras(FlxCamera *NewCamera)
{
	FlxCamera *cam = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	const void *_t3;
	i = 0;
	l = AS3_NN(As3List *, FlxG_cameras)->length;
	while (i < l) {
		cam = AS3_AS(any_to_inst((_t1 = FlxG_cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxCamera);
		DisplayObjectContainer_removeChild((DisplayObjectContainer *)FlxG__game, (DisplayObject *)AS3_NN(FlxCamera *, cam)->_flashSprite);
		V_FlxBasic_destroy(cam);
	}
	List_setLength(FlxG_cameras, 0, ANY_UNDEF);
	if (NewCamera == NULL) {
		NewCamera = FlxCamera_new(0, 0, (int32_t)(FlxG_width), (int32_t)(FlxG_height), 0);
	}
	_t3 = &FlxG_class, AS3_STORE_WB(FlxCamera *, FlxG_camera, FlxG_addCamera(NewCamera));
}

/**
 * All screens are filled with this color and gradually return to normal.
 *
 * @param	Color		The color you want to use.
 * @param	Duration	How long it takes for the flash to fade.
 * @param	OnComplete	A function you want to run when the flash finishes.
 * @param	Force		Force the effect to reset.
 */
void FlxG_flash(uint32_t Color, Number Duration, Any OnComplete, bool Force)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	i = 0;
	l = AS3_NN(As3List *, FlxG_cameras)->length;
	while (i < l) {
		FlxCamera_flash((FlxCamera *)(AS3_AS(any_to_inst((_t1 = FlxG_cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxCamera)), Color, Duration, OnComplete, Force);
	}
}

/**
 * The screen is gradually filled with this color.
 *
 * @param	Color		The color you want to use.
 * @param	Duration	How long it takes for the fade to finish.
 * @param	OnComplete	A function you want to run when the fade finishes.
 * @param	Force		Force the effect to reset.
 */
void FlxG_fade(uint32_t Color, Number Duration, Any OnComplete, bool Force)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	i = 0;
	l = AS3_NN(As3List *, FlxG_cameras)->length;
	while (i < l) {
		FlxCamera_fade((FlxCamera *)(AS3_AS(any_to_inst((_t1 = FlxG_cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxCamera)), Color, Duration, OnComplete, Force);
	}
}

/**
 * A simple screen-shake effect.
 *
 * @param	Intensity	Percentage of screen size representing the maximum distance that the screen can move while shaking.
 * @param	Duration	The length in seconds that the shaking effect should last.
 * @param	OnComplete	A function you want to run when the shake effect finishes.
 * @param	Force		Force the effect to reset (default = true, unlike flash() and fade()!).
 * @param	Direction	Whether to shake on both axes, just up and down, or just side to side (use class constants SHAKE_BOTH_AXES, SHAKE_VERTICAL_ONLY, or SHAKE_HORIZONTAL_ONLY).  Default value is SHAKE_BOTH_AXES (0).
 */
void FlxG_shake(Number Intensity, Number Duration, Any OnComplete, bool Force, uint32_t Direction)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	i = 0;
	l = AS3_NN(As3List *, FlxG_cameras)->length;
	while (i < l) {
		FlxCamera_shake((FlxCamera *)(AS3_AS(any_to_inst((_t1 = FlxG_cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxCamera)), Intensity, Duration, OnComplete, Force, Direction);
	}
}

/**
 * Get and set the background color of the game.
 * Get functionality is equivalent to FlxG.camera.bgColor.
 * Set functionality sets the background color of all the current cameras.
 */
uint32_t FlxG_get_bgColor(void)
{
	if (FlxG_camera == NULL) {
		return 0xff000000u;
	} else {
		return AS3_NN(FlxCamera *, FlxG_camera)->bgColor;
	}
	return 0;
}

void FlxG_set_bgColor(uint32_t Color)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	i = 0;
	l = AS3_NN(As3List *, FlxG_cameras)->length;
	while (i < l) {
		AS3_NN(FlxCamera *, (AS3_AS(any_to_inst((_t1 = FlxG_cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxCamera)))->bgColor = Color;
	}
}

/**
 * Call this function to see if one <code>FlxObject</code> overlaps another.
 * Can be called with one object and one group, or two groups, or two objects,
 * whatever floats your boat! For maximum performance try bundling a lot of objects
 * together using a <code>FlxGroup</code> (or even bundling groups together!).
 *
 * <p>NOTE: does NOT take objects' scrollfactor into account, all overlaps are checked in world space.</p>
 *
 * @param	ObjectOrGroup1	The first object or group you want to check.
 * @param	ObjectOrGroup2	The second object or group you want to check.  If it is the same as the first, flixel knows to just do a comparison within that group.
 * @param	NotifyCallback	A function with two <code>FlxObject</code> parameters - e.g. <code>myOverlapFunction(Object1:FlxObject,Object2:FlxObject)</code> - that is called if those two objects overlap.
 * @param	ProcessCallback	A function with two <code>FlxObject</code> parameters - e.g. <code>myOverlapFunction(Object1:FlxObject,Object2:FlxObject)</code> - that is called if those two objects overlap.  If a ProcessCallback is provided, then NotifyCallback will only be called if ProcessCallback returns true for those objects!
 *
 * @return	Whether any oevrlaps were detected.
 */
bool FlxG_overlap(FlxBasic *ObjectOrGroup1, FlxBasic *ObjectOrGroup2, Any NotifyCallback, Any ProcessCallback)
{
	FlxQuadTree *quadTree = NULL;
	bool result = false;
	if (ObjectOrGroup1 == NULL) {
		ObjectOrGroup1 = (FlxBasic *)FlxG_get_state();
	}
	if (ObjectOrGroup2 == ObjectOrGroup1) {
		ObjectOrGroup2 = NULL;
	}
	FlxQuadTree_divisions = FlxG_worldDivisions;
	quadTree = FlxQuadTree_new(AS3_NN(FlxRect *, FlxG_worldBounds)->x, AS3_NN(FlxRect *, FlxG_worldBounds)->y, AS3_NN(FlxRect *, FlxG_worldBounds)->width, AS3_NN(FlxRect *, FlxG_worldBounds)->height, NULL);
	FlxQuadTree_load((FlxQuadTree *)quadTree, ObjectOrGroup1, ObjectOrGroup2, NotifyCallback, ProcessCallback);
	result = FlxQuadTree_execute((FlxQuadTree *)quadTree);
	FlxQuadTree_destroy((FlxQuadTree *)quadTree);
	return result;
	return false;
}

/**
 * Call this function to see if one <code>FlxObject</code> collides with another.
 * Can be called with one object and one group, or two groups, or two objects,
 * whatever floats your boat! For maximum performance try bundling a lot of objects
 * together using a <code>FlxGroup</code> (or even bundling groups together!).
 *
 * <p>This function just calls FlxG.overlap and presets the ProcessCallback parameter to FlxObject.separate.
 * To create your own collision logic, write your own ProcessCallback and use FlxG.overlap to set it up.</p>
 *
 * <p>NOTE: does NOT take objects' scrollfactor into account, all overlaps are checked in world space.</p>
 *
 * @param	ObjectOrGroup1	The first object or group you want to check.
 * @param	ObjectOrGroup2	The second object or group you want to check.  If it is the same as the first, flixel knows to just do a comparison within that group.
 * @param	NotifyCallback	A function with two <code>FlxObject</code> parameters - e.g. <code>myOverlapFunction(Object1:FlxObject,Object2:FlxObject)</code> - that is called if those two objects overlap.
 *
 * @return	Whether any objects were successfully collided/separated.
 */
bool FlxG_collide(FlxBasic *ObjectOrGroup1, FlxBasic *ObjectOrGroup2, Any NotifyCallback)
{
	return FlxG_overlap(ObjectOrGroup1, ObjectOrGroup2, NotifyCallback, any_fn(NULL, (void *)FlxObject_separate));
	return false;
}

/**
 * Adds a new plugin to the global plugin array.
 *
 * @param	Plugin	Any object that extends FlxBasic. Useful for managers and other things.  See org.flixel.plugin for some examples!
 *
 * @return	The same <code>FlxBasic</code>-based plugin you passed in.
 */
FlxBasic *FlxG_addPlugin(FlxBasic *Plugin)
{
	As3List *pluginList = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	/* Don't add repeats */
	pluginList = FlxG_plugins;
	i = 0;
	l = AS3_NN(As3List *, pluginList)->length;
	while (i < l) {
		if (as3_streq(any_to_str((_t1 = pluginList, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic_toString((FlxBasic *)Plugin))) {
			return Plugin;
		}
	}
	/* no repeats! safe to add a new instance of this plugin */
	List_push(AS3_NN(As3List *, pluginList), any_obj(Plugin));
	return Plugin;
	return NULL;
}

/**
 * Retrieves a plugin based on its class name from the global plugin array.
 *
 * @param	ClassType	The class name of the plugin you want to retrieve. See the <code>FlxPath</code> or <code>FlxTimer</code> constructors for example usage.
 *
 * @return	The plugin object, or null if no matching plugin was found.
 */
FlxBasic *FlxG_getPlugin(const void *ClassType)
{
	As3List *pluginList = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	pluginList = FlxG_plugins;
	i = 0;
	l = AS3_NN(As3List *, pluginList)->length;
	while (i < l) {
		if (as3_is_value(List_get(pluginList, (int32_t)(i)), any_classref(ClassType))) {
			return AS3_ITEM_TO(FlxBasic *, List_get(FlxG_plugins, (int32_t)(i)), List_getObj(FlxG_plugins, (int32_t)(i)), &FlxBasic_class);
		}
		i++;
	}
	return NULL;
	return NULL;
}

/**
 * Removes an instance of a plugin from the global plugin array.
 *
 * @param	Plugin	The plugin instance you want to remove.
 *
 * @return	The same <code>FlxBasic</code>-based plugin you passed in.
 */
FlxBasic *FlxG_removePlugin(FlxBasic *Plugin)
{
	As3List *pluginList = NULL;
	int32_t i = 0;
	/* Don't add repeats */
	pluginList = FlxG_plugins;
	i = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, pluginList)->length) - 1));
	while (i >= 0) {
		if (any_eq(List_get(pluginList, i), any_obj(Plugin))) {
			List_spliceDrop(AS3_NN(As3List *, pluginList), i, 1, NULL);
		}
		i--;
	}
	return Plugin;
	return NULL;
}

/**
 * Removes an instance of a plugin from the global plugin array.
 *
 * @param	ClassType	The class name of the plugin type you want removed from the array.
 *
 * @return	Whether or not at least one instance of this plugin type was removed.
 */
bool FlxG_removePluginType(const void *ClassType)
{
	bool results = false;
	As3List *pluginList = NULL;
	int32_t i = 0;
	/* Don't add repeats */
	results = false;
	pluginList = FlxG_plugins;
	i = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, pluginList)->length) - 1));
	while (i >= 0) {
		if (as3_is_value(List_get(pluginList, i), any_classref(ClassType))) {
			List_spliceDrop(AS3_NN(As3List *, pluginList), i, 1, NULL);
			results = true;
		}
		i--;
	}
	return results;
	return false;
}

/**
 * Called by <code>FlxGame</code> to set up <code>FlxG</code> during <code>FlxGame</code>'s constructor.
 */
void FlxG_init(FlxGame *Game, uint32_t Width, uint32_t Height, Number Zoom)
{
	const void *_t1;
	const void *_t2;
	const void *_t3;
	const void *_t4;
	const void *_t5;
	const void *_t6;
	const void *_t7;
	FlxG__game = Game;
	FlxG_width = Width;
	FlxG_height = Height;
	FlxG_mute = false;
	FlxG__volume = 0.5;
	_t1 = &FlxG_class, AS3_STORE_WB(FlxGroup *, FlxG_sounds, FlxGroup_new(0));
	FlxG_volumeHandler = any_obj(NULL);
	FlxG_clearBitmapCache();
	if (FlxG_flashGfxSprite == NULL) {
		FlxG_flashGfxSprite = Sprite_new();
		FlxG_flashGfx = Sprite_get_graphics(FlxG_flashGfxSprite);
	}
	FlxCamera_defaultZoom = Zoom;
	_t2 = &FlxG_class, AS3_STORE_WB(Rectangle *, FlxG__cameraRect, Rectangle_alloc(0, 0, 0, 0));
	_t3 = &FlxG_class, AS3_STORE_WB(As3List *, FlxG_cameras, List_new());
	FlxG_useBufferLocking = false;
	FlxG_plugins = List_new();
	FlxG_addPlugin((FlxBasic *)DebugPathDisplay_new());
	FlxG_addPlugin((FlxBasic *)TimerManager_new());
	_t4 = &FlxG_class, AS3_STORE_WB(Mouse *, FlxG_mouse, Mouse_new(AS3_NN(FlxGame *, FlxG__game)->_mouse));
	_t5 = &FlxG_class, AS3_STORE_WB(Keyboard *, FlxG_keys, Keyboard_new());
	FlxG_mobile = false;
	_t6 = &FlxG_class, AS3_STORE_WB(As3List *, FlxG_levels, List_new());
	_t7 = &FlxG_class, AS3_STORE_WB(As3List *, FlxG_scores, List_new());
	FlxG_visualDebug = false;
}

/**
 * Called whenever the game is reset, doesn't have to do quite as much work as the basic initialization stuff.
 */
void FlxG_reset(void)
{
	DebugPathDisplay *debugPathDisplay = NULL;
	const void *_t1;
	const void *_t2;
	FlxG_clearBitmapCache();
	FlxG_resetInput();
	FlxG_destroySounds(true);
	List_setLength(FlxG_levels, 0, ANY_UNDEF);
	List_setLength(FlxG_scores, 0, ANY_UNDEF);
	FlxG_level = 0;
	FlxG_score = 0;
	FlxG_paused = false;
	FlxG_timeScale = 1.0;
	FlxG_elapsed = 0;
	_t1 = &FlxG_class, FlxG_globalSeed = Math_random();
	_t2 = &FlxG_class, AS3_STORE_WB(FlxRect *, FlxG_worldBounds, FlxRect_new((-10), (-10), (Number)(((int64_t)FlxG_width + 20)), (Number)(((int64_t)FlxG_height + 20))));
	FlxG_worldDivisions = 6;
	debugPathDisplay = AS3_AS((void *)FlxG_getPlugin(&DebugPathDisplay_class), DebugPathDisplay);
	if (debugPathDisplay != NULL) {
		DebugPathDisplay_clear((DebugPathDisplay *)debugPathDisplay);
	}
}

/**
 * Called by the game object to update the keyboard and mouse input tracking objects.
 */
void FlxG_updateInput(void)
{
	Input_update((Input *)FlxG_keys);
	if (!(AS3_NN(FlxGame *, FlxG__game)->_debuggerUp) || !(AS3_NN(FlxDebugger *, AS3_NN(FlxGame *, FlxG__game)->_debugger)->hasMouse)) {
		Mouse_update((Mouse *)FlxG_mouse, AS3_INT(DisplayObject_get_mouseX((DisplayObject *)FlxG__game)), AS3_INT(DisplayObject_get_mouseY((DisplayObject *)FlxG__game)));
	}
}

/**
 * Called by the game object to lock all the camera buffers and clear them for the next draw pass.
 */
void FlxG_lockCameras(void)
{
	FlxCamera *cam = NULL;
	As3List *cams = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	cams = FlxG_cameras;
	i = 0;
	l = AS3_NN(As3List *, cams)->length;
	while (i < l) {
		cam = AS3_AS(any_to_inst((_t1 = cams, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxCamera);
		if ((((cam == NULL)) || !(AS3_NN(FlxCamera *, cam)->exists)) || !(AS3_NN(FlxCamera *, cam)->visible)) {
			continue;
		}
		if (FlxG_useBufferLocking) {
			BitmapData_lock((BitmapData *)(AS3_NN(FlxCamera *, cam)->buffer));
		}
		FlxCamera_fill((FlxCamera *)cam, AS3_NN(FlxCamera *, cam)->bgColor, true);
		AS3_NN(FlxSprite *, AS3_NN(FlxCamera *, cam)->screen)->dirty = true;
	}
}

/**
 * Called by the game object to draw the special FX and unlock all the camera buffers.
 */
void FlxG_unlockCameras(void)
{
	FlxCamera *cam = NULL;
	As3List *cams = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	cams = FlxG_cameras;
	i = 0;
	l = AS3_NN(As3List *, cams)->length;
	while (i < l) {
		cam = AS3_AS(any_to_inst((_t1 = cams, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxCamera);
		if ((((cam == NULL)) || !(AS3_NN(FlxCamera *, cam)->exists)) || !(AS3_NN(FlxCamera *, cam)->visible)) {
			continue;
		}
		FlxCamera_drawFX((FlxCamera *)cam);
		if (FlxG_useBufferLocking) {
			BitmapData_unlock((BitmapData *)(AS3_NN(FlxCamera *, cam)->buffer), NULL);
		}
	}
}

/**
 * Called by the game object to update the cameras and their tracking/special effects logic.
 */
void FlxG_updateCameras(void)
{
	FlxCamera *cam = NULL;
	As3List *cams = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	cams = FlxG_cameras;
	i = 0;
	l = AS3_NN(As3List *, cams)->length;
	while (i < l) {
		cam = AS3_AS(any_to_inst((_t1 = cams, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxCamera);
		if (((cam != NULL)) && AS3_NN(FlxCamera *, cam)->exists) {
			if (AS3_NN(FlxCamera *, cam)->active) {
				V_FlxBasic_update(cam);
			}
			AS3_NN(Sprite *, AS3_NN(FlxCamera *, cam)->_flashSprite)->x = (AS3_NN(FlxCamera *, cam)->x + AS3_NN(FlxCamera *, cam)->_flashOffsetX);
			AS3_NN(Sprite *, AS3_NN(FlxCamera *, cam)->_flashSprite)->y = (AS3_NN(FlxCamera *, cam)->y + AS3_NN(FlxCamera *, cam)->_flashOffsetY);
			AS3_NN(Sprite *, AS3_NN(FlxCamera *, cam)->_flashSprite)->visible = AS3_NN(FlxCamera *, cam)->visible;
		}
	}
}

/**
 * Used by the game object to call <code>update()</code> on all the plugins.
 */
void FlxG_updatePlugins(void)
{
	FlxBasic *plugin = NULL;
	As3List *pluginList = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	pluginList = FlxG_plugins;
	i = 0;
	l = AS3_NN(As3List *, pluginList)->length;
	while (i < l) {
		plugin = AS3_AS(any_to_inst((_t1 = pluginList, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (AS3_NN(FlxBasic *, plugin)->exists && AS3_NN(FlxBasic *, plugin)->active) {
			V_FlxBasic_update(plugin);
		}
	}
}

/**
 * Used by the game object to call <code>draw()</code> on all the plugins.
 */
void FlxG_drawPlugins(void)
{
	FlxBasic *plugin = NULL;
	As3List *pluginList = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	pluginList = FlxG_plugins;
	i = 0;
	l = AS3_NN(As3List *, pluginList)->length;
	while (i < l) {
		plugin = AS3_AS(any_to_inst((_t1 = pluginList, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (AS3_NN(FlxBasic *, plugin)->exists && AS3_NN(FlxBasic *, plugin)->visible) {
			V_FlxBasic_draw(plugin);
		}
	}
}

void FlxG_static_init(void)
{
}
