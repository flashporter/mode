/* org/flixel/FlxGame.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */
static As3DynSite _dx6; /* a dynamic access's site */
static As3DynSite _dx7; /* a dynamic access's site */
static As3DynSite _dx8; /* a dynamic access's site */
static As3DynSite _dx9; /* a dynamic access's site */
static As3DynSite _dx10; /* a dynamic access's site */
static As3DynSite _dx11; /* a dynamic access's site */
static As3DynSite _dx12; /* a dynamic access's site */
static As3DynSite _dx13; /* a dynamic access's site */
static As3DynSite _dx14; /* a dynamic access's site */
static As3DynSite _dx15; /* a dynamic access's site */
static As3DynSite _dx16; /* a dynamic access's site */
static As3DynSite _dx17; /* a dynamic access's site */

const char FlxGame_junk[] = "org/flixel/data/nokiafc22.ttf";
const char FlxGame_SndBeep[] = "org/flixel/data/beep.mp3";
const char FlxGame_ImgLogo[] = "org/flixel/data/logo.png";
static const GameVT FlxGame_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef FlxGame_gcRefs[] = {
	{(uint16_t)offsetof(FlxGame, _listeners), 1},
	{(uint16_t)offsetof(FlxGame, _dispatchTarget), 1},
	{(uint16_t)offsetof(FlxGame, name), 0},
	{(uint16_t)offsetof(FlxGame, _mask), 0},
	{(uint16_t)offsetof(FlxGame, _maskOwner), 0},
	{(uint16_t)offsetof(FlxGame, _parent), 0},
	{(uint16_t)offsetof(FlxGame, loadedBy), 0},
	{(uint16_t)offsetof(FlxGame, blendMode), 0},
	{(uint16_t)offsetof(FlxGame, filters), 0},
	{(uint16_t)offsetof(FlxGame, scrollRect), 0},
	{(uint16_t)offsetof(FlxGame, opaqueBackground), 1},
	{(uint16_t)offsetof(FlxGame, accessibilityProperties), 1},
	{(uint16_t)offsetof(FlxGame, scale9Grid), 0},
	{(uint16_t)offsetof(FlxGame, _clipBd), 0},
	{(uint16_t)offsetof(FlxGame, _filterBd), 0},
	{(uint16_t)offsetof(FlxGame, _cacheBd), 0},
	{(uint16_t)offsetof(FlxGame, _ct), 0},
	{(uint16_t)offsetof(FlxGame, focusRect), 1},
	{(uint16_t)offsetof(FlxGame, contextMenu), 1},
	{(uint16_t)offsetof(FlxGame, _children), 0},
	{(uint16_t)offsetof(FlxGame, hitArea), 0},
	{(uint16_t)offsetof(FlxGame, soundTransform), 1},
	{(uint16_t)offsetof(FlxGame, _graphics), 0},
	{(uint16_t)offsetof(FlxGame, _state), 0},
	{(uint16_t)offsetof(FlxGame, _mouse), 0},
	{(uint16_t)offsetof(FlxGame, _iState), 0},
	{(uint16_t)offsetof(FlxGame, _requestedState), 0},
	{(uint16_t)offsetof(FlxGame, _focus), 0},
	{(uint16_t)offsetof(FlxGame, _soundTray), 0},
	{(uint16_t)offsetof(FlxGame, _soundTrayBars), 0},
	{(uint16_t)offsetof(FlxGame, _debugger), 0},
	{(uint16_t)offsetof(FlxGame, _replay), 0},
	{(uint16_t)offsetof(FlxGame, _replayCancelKeys), 0},
	{(uint16_t)offsetof(FlxGame, _replayCallback), 1},
};
const As3Class FlxGame_class = {
	"FlxGame", &Sprite_class, NULL,
	.gvt = &FlxGame_gvt,
	.gcRefs = FlxGame_gcRefs,
	.gcRefCount = 34,
};

FlxGame *FlxGame_new(uint32_t GameSizeX, uint32_t GameSizeY, const void *InitialState, Number Zoom, uint32_t GameFramerate, uint32_t FlashFramerate, bool UseSystemCursor)
{
	if (!FlxGame_inited)
		FlxGame_static_init();
	FlxGame *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxGame_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	FlxGame_ctor(self, GameSizeX, GameSizeY, InitialState, Zoom, GameFramerate, FlashFramerate, UseSystemCursor);
	return self;
}

/**
 * Instantiate a new game object.
 *
 * @param	GameSizeX		The width of your game in game pixels, not necessarily final display pixels (see Zoom).
 * @param	GameSizeY		The height of your game in game pixels, not necessarily final display pixels (see Zoom).
 * @param	InitialState	The class name of the state you want to create and switch to first (e.g. MenuState).
 * @param	Zoom			The default level of zoom for the game's cameras (e.g. 2 = all pixels are now drawn at 2x).  Default = 1.
 * @param	GameFramerate	How frequently the game should update (default is 60 times per second).
 * @param	FlashFramerate	Sets the actual display framerate for Flash player (default is 30 times per second).
 * @param	UseSystemCursor	Whether to use the default OS mouse pointer, or to use custom flixel ones.
 */
void FlxGame_ctor(FlxGame *self, uint32_t GameSizeX, uint32_t GameSizeY, const void *InitialState, Number Zoom, uint32_t GameFramerate, uint32_t FlashFramerate, bool UseSystemCursor)
{
	SUPER(Sprite_ctor((Sprite *)self));
	/* super high priority init stuff (focus, mouse, etc) */
	self->_lostFocus = false;
	AS3_STORE_FIELD(Sprite *, self, self->_focus, Sprite_new());
	AS3_NN(Sprite *, self->_focus)->visible = false;
	AS3_STORE_FIELD(Sprite *, self, self->_soundTray, Sprite_new());
	AS3_STORE_FIELD(Sprite *, self, self->_mouse, Sprite_new());
	/* basic display and update setup stuff */
	FlxG_init(self, GameSizeX, GameSizeY, Zoom);
	FlxG_set_framerate((Number)(GameFramerate));
	FlxG_set_flashFramerate((Number)(FlashFramerate));
	self->_accumulator = (int32_t)(self->_step);
	self->_total = 0;
	AS3_STORE_FIELD(FlxState *, self, self->_state, NULL);
	self->useSoundHotKeys = true;
	self->useSystemCursor = UseSystemCursor;
	if (!self->useSystemCursor) {
		flash_ui_Mouse_hide();
	}
	self->forceDebugger = false;
	self->_debuggerUp = false;
	/* replay data */
	AS3_STORE_FIELD(FlxReplay *, self, self->_replay, FlxReplay_new());
	self->_replayRequested = false;
	self->_recordingRequested = false;
	self->_replaying = false;
	self->_recording = false;
	/* then get ready to create the game object for real */
	AS3_STORE_FIELD(const void *, self, self->_iState, InitialState);
	AS3_STORE_FIELD(FlxState *, self, self->_requestedState, NULL);
	self->_requestedReset = true;
	self->_created = false;
	V_EventDispatcher_addEventListener(self, Event_ENTER_FRAME, any_fn(self, (void *)FlxGame_create), false, 0, false);
}

/**
 * Makes the little volume tray slide out.
 *
 * @param	Silent	Whether or not it should beep.
 */
void FlxGame_showSoundTray(FlxGame *self, bool Silent)
{
	uint32_t globalVolume = 0;
	uint32_t i = 0;
	AS3_SELF(self);
	if (!Silent) {
		FlxG_play(FlxGame_SndBeep, 1.0, false, true);
	}
	self->_soundTrayTimer = 1;
	AS3_NN(Sprite *, self->_soundTray)->y = 0;
	AS3_NN(Sprite *, self->_soundTray)->visible = true;
	globalVolume = AS3_UINT(Math_round((FlxG_get_volume() * 10)));
	if (FlxG_mute) {
		globalVolume = 0;
	}
	for (i = 0; i < List_length(AS3_NN(As3List *, self->_soundTrayBars)); i++) {
		if (i < globalVolume) {
			dyn_set_site(&_dx1, NULL, List_getU(self->_soundTrayBars, i), "alpha", any_num(1));
		} else {
			dyn_set_site(&_dx2, NULL, List_getU(self->_soundTrayBars, i), "alpha", any_num(0.5));
		}
	}
}

/**
 * Internal event handler for input and focus.
 *
 * @param	FlashEvent	Flash keyboard event.
 */
void FlxGame_onKeyUp(FlxGame *self, KeyboardEvent *FlashEvent)
{
	int32_t c = 0;
	const char *code = NULL;
	AS3_SELF(self);
	if (self->_debuggerUp && AS3_NN(Watch *, AS3_NN(FlxDebugger *, self->_debugger)->watch)->editing) {
		return;
	}
	if (!FlxG_mobile) {
		if (((self->_debugger != NULL)) && (((((int64_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode) == (int64_t)192)) || (((int64_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode) == (int64_t)220))))) {
			AS3_NN(FlxDebugger *, self->_debugger)->visible = !(AS3_NN(FlxDebugger *, self->_debugger)->visible);
			self->_debuggerUp = AS3_NN(FlxDebugger *, self->_debugger)->visible;
			if (AS3_NN(FlxDebugger *, self->_debugger)->visible) {
				flash_ui_Mouse_show();
			} else if (!self->useSystemCursor) {
				flash_ui_Mouse_hide();
			}
			/* _console.toggle(); */
			return;
		}
		if (self->useSoundHotKeys) {
			c = (int32_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode);
			code = as3_fromCharCode((int32_t)(AS3_NN(KeyboardEvent *, FlashEvent)->charCode));
			switch (c) {
			case 48:
			case 96:
				FlxG_mute = !FlxG_mute;
				if (!any_is_null(FlxG_volumeHandler)) {
					any_callv(FlxG_volumeHandler, 1, (Any[]){any_num((FlxG_mute ? 0 : FlxG_get_volume()))});
				}
				FlxGame_showSoundTray((FlxGame *)self, false);
				return;
			case 109:
			case 189:
				FlxG_mute = false;
				FlxG_set_volume((FlxG_get_volume() - 0.1));
				FlxGame_showSoundTray((FlxGame *)self, false);
				return;
			case 107:
			case 187:
				FlxG_mute = false;
				FlxG_set_volume((FlxG_get_volume() + 0.1));
				FlxGame_showSoundTray((FlxGame *)self, false);
				return;
			default:
				break;
				;
			}
		}
	}
	if (self->_replaying) {
		return;
	}
	Keyboard_handleKeyUp((Keyboard *)FlxG_keys, FlashEvent);
}

/**
 * Internal event handler for input and focus.
 *
 * @param	FlashEvent	Flash keyboard event.
 */
void FlxGame_onKeyDown(FlxGame *self, KeyboardEvent *FlashEvent)
{
	bool cancel = false;
	const char *replayCancelKey = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if (self->_debuggerUp && AS3_NN(Watch *, AS3_NN(FlxDebugger *, self->_debugger)->watch)->editing) {
		return;
	}
	if ((((self->_replaying && ((self->_replayCancelKeys != NULL))) && ((self->_debugger == NULL))) && (((int64_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode) != (int64_t)192))) && (((int64_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode) != (int64_t)220))) {
		cancel = false;
		i = 0;
		l = List_length(AS3_NN(As3List *, self->_replayCancelKeys));
		while (i < l) {
			replayCancelKey = any_coerce_str((_t1 = self->_replayCancelKeys, _t2 = i++, List_getU(_t1, _t2)));
			if ((as3_streq(replayCancelKey, "ANY")) || (((int64_t)(Input_getKeyCode((Input *)FlxG_keys, replayCancelKey)) == (int64_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode)))) {
				if (!any_is_null(self->_replayCallback)) {
					any_callv(self->_replayCallback, 0, NULL);
					AS3_STORE_WB_ANY(self->_replayCallback, any_obj(NULL));
				} else {
					FlxG_stopReplay();
				}
				break;
			}
		}
		return;
	}
	Keyboard_handleKeyDown((Keyboard *)FlxG_keys, FlashEvent);
}

/**
 * Internal event handler for input and focus.
 *
 * @param	FlashEvent	Flash mouse event.
 */
void FlxGame_onMouseDown(FlxGame *self, MouseEvent *FlashEvent)
{
	const char *replayCancelKey = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if (self->_debuggerUp) {
		if (AS3_NN(FlxDebugger *, self->_debugger)->hasMouse) {
			return;
		}
		if (AS3_NN(Watch *, AS3_NN(FlxDebugger *, self->_debugger)->watch)->editing) {
			Watch_submit((Watch *)(AS3_NN(FlxDebugger *, self->_debugger)->watch));
		}
	}
	if (self->_replaying && ((self->_replayCancelKeys != NULL))) {
		i = 0;
		l = List_length(AS3_NN(As3List *, self->_replayCancelKeys));
		while (i < l) {
			replayCancelKey = any_coerce_str(any_as_prim((_t1 = self->_replayCancelKeys, _t2 = i++, List_getU(_t1, _t2)), 's'));
			if ((as3_streq(replayCancelKey, "MOUSE")) || (as3_streq(replayCancelKey, "ANY"))) {
				if (!any_is_null(self->_replayCallback)) {
					any_callv(self->_replayCallback, 0, NULL);
					AS3_STORE_WB_ANY(self->_replayCallback, any_obj(NULL));
				} else {
					FlxG_stopReplay();
				}
				break;
			}
		}
		return;
	}
	Mouse_handleMouseDown((Mouse *)FlxG_mouse, FlashEvent);
}

/**
 * Internal event handler for input and focus.
 *
 * @param	FlashEvent	Flash mouse event.
 */
void FlxGame_onMouseUp(FlxGame *self, MouseEvent *FlashEvent)
{
	AS3_SELF(self);
	if (((self->_debuggerUp && AS3_NN(FlxDebugger *, self->_debugger)->hasMouse)) || self->_replaying) {
		return;
	}
	Mouse_handleMouseUp((Mouse *)FlxG_mouse, FlashEvent);
}

/**
 * Internal event handler for input and focus.
 *
 * @param	FlashEvent	Flash mouse event.
 */
void FlxGame_onMouseWheel(FlxGame *self, MouseEvent *FlashEvent)
{
	AS3_SELF(self);
	if (((self->_debuggerUp && AS3_NN(FlxDebugger *, self->_debugger)->hasMouse)) || self->_replaying) {
		return;
	}
	Mouse_handleMouseWheel((Mouse *)FlxG_mouse, FlashEvent);
}

/**
 * Internal event handler for input and focus.
 *
 * @param	FlashEvent	Flash event.
 */
void FlxGame_onFocus(FlxGame *self, Event *FlashEvent)
{
	AS3_SELF(self);
	if (!self->_debuggerUp && !self->useSystemCursor) {
		flash_ui_Mouse_hide();
	}
	FlxG_resetInput();
	self->_lostFocus = (AS3_NN(Sprite *, self->_focus)->visible = false);
	AS3_NN(Stage *, DisplayObject_get_stage((DisplayObject *)self))->frameRate = (Number)(self->_flashFramerate);
	FlxG_resumeSounds();
}

/**
 * Internal event handler for input and focus.
 *
 * @param	FlashEvent	Flash event.
 */
void FlxGame_onFocusLost(FlxGame *self, Event *FlashEvent)
{
	AS3_SELF(self);
	if (((self->x != 0)) || ((self->y != 0))) {
		self->x = 0;
		self->y = 0;
	}
	flash_ui_Mouse_show();
	self->_lostFocus = (AS3_NN(Sprite *, self->_focus)->visible = true);
	AS3_NN(Stage *, DisplayObject_get_stage((DisplayObject *)self))->frameRate = 10;
	FlxG_pauseSounds();
}

/**
 * Handles the onEnterFrame call and figures out how many updates and draw calls to do.
 *
 * @param	FlashEvent	Flash event.
 */
void FlxGame_onEnterFrame(FlxGame *self, Event *FlashEvent)
{
	uint32_t mark = 0;
	uint32_t elapsedMS = 0;
	AS3_SELF(self);
	mark = AS3_UINT(as3_getTimer());
	elapsedMS = (uint32_t)(((int64_t)mark - self->_total));
	self->_total = mark;
	FlxGame_updateSoundTray((FlxGame *)self, (Number)(elapsedMS));
	if (!self->_lostFocus) {
		if (((self->_debugger != NULL)) && AS3_NN(VCR *, AS3_NN(FlxDebugger *, self->_debugger)->vcr)->paused) {
			if (AS3_NN(VCR *, AS3_NN(FlxDebugger *, self->_debugger)->vcr)->stepRequested) {
				AS3_NN(VCR *, AS3_NN(FlxDebugger *, self->_debugger)->vcr)->stepRequested = false;
				FlxGame_step((FlxGame *)self);
			}
		} else {
			self->_accumulator = (int32_t)(uint32_t)(((int64_t)self->_accumulator + elapsedMS));
			if ((int64_t)self->_accumulator > (int64_t)self->_maxAccumulation) {
				self->_accumulator = (int32_t)(self->_maxAccumulation);
			}
			while ((int64_t)self->_accumulator >= (int64_t)self->_step) {
				FlxGame_step((FlxGame *)self);
				self->_accumulator = (int32_t)(uint32_t)(((int64_t)self->_accumulator - self->_step));
			}
		}
		FlxBasic__VISIBLECOUNT = 0;
		FlxGame_draw((FlxGame *)self);
		if (self->_debuggerUp) {
			Perf_flash((Perf *)(AS3_NN(FlxDebugger *, self->_debugger)->perf), (int32_t)(elapsedMS));
			Perf_visibleObjects((Perf *)(AS3_NN(FlxDebugger *, self->_debugger)->perf), (int32_t)(FlxBasic__VISIBLECOUNT));
			Perf_update((Perf *)(AS3_NN(FlxDebugger *, self->_debugger)->perf));
			Watch_update((Watch *)(AS3_NN(FlxDebugger *, self->_debugger)->watch));
		}
	}
}

/**
 * If there is a state change requested during the update loop,
 * this function handles actual destroying the old state and related processes,
 * and calls creates on the new state and plugs it into the game object.
 */
void FlxGame_switchState(FlxGame *self)
{
	TimerManager *timerManager = NULL;
	AS3_SELF(self);
	/* Basic reset stuff */
	FlxG_resetCameras(NULL);
	FlxG_resetInput();
	FlxG_destroySounds(false);
	FlxG_clearBitmapCache();
	/* Clear the debugger overlay's Watch window */
	if (self->_debugger != NULL) {
		Watch_removeAll((Watch *)(AS3_NN(FlxDebugger *, self->_debugger)->watch));
	}
	/* Clear any timers left in the timer manager */
	timerManager = FlxTimer_get_manager();
	if (timerManager != NULL) {
		TimerManager_clear((TimerManager *)timerManager);
	}
	/* Destroy the old state (if there is an old state) */
	if (self->_state != NULL) {
		V_FlxBasic_destroy(self->_state);
	}
	/* Finally assign and create the new state */
	AS3_STORE_FIELD(FlxState *, self, self->_state, self->_requestedState);
	V_FlxState_create(self->_state);
}

/**
 * This is the main game update logic section.
 * The onEnterFrame() handler is in charge of calling this
 * the appropriate number of times each frame.
 * This block handles state changes, replays, all that good stuff.
 */
void FlxGame_step(FlxGame *self)
{
	AS3_SELF(self);
	/* handle game reset request */
	if (self->_requestedReset) {
		self->_requestedReset = false;
		AS3_STORE_FIELD(FlxState *, self, self->_requestedState, AS3_ANY_TO(FlxState *, as3_newv(self->_iState, 0, NULL), &FlxState_class));
		self->_replayTimer = 0;
		AS3_STORE_FIELD(As3List *, self, self->_replayCancelKeys, NULL);
		FlxG_reset();
	}
	/* handle replay-related requests */
	if (self->_recordingRequested) {
		self->_recordingRequested = false;
		FlxReplay_create((FlxReplay *)self->_replay, FlxG_globalSeed);
		self->_recording = true;
		if (self->_debugger != NULL) {
			VCR_recording((VCR *)(AS3_NN(FlxDebugger *, self->_debugger)->vcr));
			FlxG_log(any_str("FLIXEL: starting new flixel gameplay record."));
		}
	} else if (self->_replayRequested) {
		self->_replayRequested = false;
		FlxReplay_rewind((FlxReplay *)self->_replay);
		FlxG_globalSeed = AS3_NN(FlxReplay *, self->_replay)->seed;
		if (self->_debugger != NULL) {
			VCR_playing((VCR *)(AS3_NN(FlxDebugger *, self->_debugger)->vcr));
		}
		self->_replaying = true;
	}
	/* handle state switching requests */
	if (self->_state != self->_requestedState) {
		FlxGame_switchState((FlxGame *)self);
	}
	/* finally actually step through the game physics */
	FlxBasic__ACTIVECOUNT = 0;
	if (self->_replaying) {
		FlxReplay_playNextFrame((FlxReplay *)self->_replay);
		if (self->_replayTimer > 0) {
			self->_replayTimer = (int32_t)(uint32_t)(((int64_t)self->_replayTimer - self->_step));
			if (self->_replayTimer <= 0) {
				if (!any_is_null(self->_replayCallback)) {
					any_callv(self->_replayCallback, 0, NULL);
					AS3_STORE_WB_ANY(self->_replayCallback, any_obj(NULL));
				} else {
					FlxG_stopReplay();
				}
			}
		}
		if (self->_replaying && AS3_NN(FlxReplay *, self->_replay)->finished) {
			FlxG_stopReplay();
			if (!any_is_null(self->_replayCallback)) {
				any_callv(self->_replayCallback, 0, NULL);
				AS3_STORE_WB_ANY(self->_replayCallback, any_obj(NULL));
			}
		}
		if (self->_debugger != NULL) {
			VCR_updateRuntime((VCR *)(AS3_NN(FlxDebugger *, self->_debugger)->vcr), self->_step);
		}
	} else {
		FlxG_updateInput();
	}
	if (self->_recording) {
		FlxReplay_recordFrame((FlxReplay *)self->_replay);
		if (self->_debugger != NULL) {
			VCR_updateRuntime((VCR *)(AS3_NN(FlxDebugger *, self->_debugger)->vcr), self->_step);
		}
	}
	FlxGame_update((FlxGame *)self);
	AS3_NN(Mouse *, FlxG_mouse)->wheel = 0;
	if (self->_debuggerUp) {
		Perf_activeObjects((Perf *)(AS3_NN(FlxDebugger *, self->_debugger)->perf), (int32_t)(FlxBasic__ACTIVECOUNT));
	}
}

/**
 * This function just updates the soundtray object.
 */
void FlxGame_updateSoundTray(FlxGame *self, Number MS)
{
	FlxSave *soundPrefs = NULL;
	Any _t1;
	AS3_SELF(self);
	/* animate stupid sound tray thing */
	if (self->_soundTray != NULL) {
		if (self->_soundTrayTimer > 0) {
			self->_soundTrayTimer -= ((Number)MS / 1000);
		} else if (AS3_NN(Sprite *, self->_soundTray)->y > (-(V_DisplayObject_get_height(self->_soundTray)))) {
			AS3_NN(Sprite *, self->_soundTray)->y -= (((((Number)MS / 1000)) * FlxG_height) * 2);
			if (AS3_NN(Sprite *, self->_soundTray)->y <= (-(V_DisplayObject_get_height(self->_soundTray)))) {
				AS3_NN(Sprite *, self->_soundTray)->visible = false;
				/* Save sound preferences */
				soundPrefs = FlxSave_new();
				if (FlxSave_bind((FlxSave *)soundPrefs, "flixel")) {
					if (any_is_null(dyn_get_site(&_dx3, NULL, AS3_NN(FlxSave *, soundPrefs)->data, "sound"))) {
						_t1 = AS3_NN(FlxSave *, soundPrefs)->data, dyn_set_site(&_dx4, NULL, _t1, "sound", any_obj(Dict_new()));
					}
					dyn_set_site(&_dx6, NULL, dyn_get_site(&_dx5, NULL, AS3_NN(FlxSave *, soundPrefs)->data, "sound"), "mute", any_bool(FlxG_mute));
					dyn_set_site(&_dx8, NULL, dyn_get_site(&_dx7, NULL, AS3_NN(FlxSave *, soundPrefs)->data, "sound"), "volume", any_num(FlxG_get_volume()));
					FlxSave_close((FlxSave *)soundPrefs, 0, any_obj(NULL));
				}
			}
		}
	}
}

/**
 * This function is called by step() and updates the actual game state.
 * May be called multiple times per "frame" or draw call.
 */
void FlxGame_update(FlxGame *self)
{
	uint32_t mark = 0;
	AS3_SELF(self);
	mark = AS3_UINT(as3_getTimer());
	FlxG_elapsed = (FlxG_timeScale * (((Number)self->_step / 1000)));
	FlxG_updateSounds();
	FlxG_updatePlugins();
	V_FlxBasic_update(self->_state);
	FlxG_updateCameras();
	if (self->_debuggerUp) {
		Perf_flixelUpdate((Perf *)(AS3_NN(FlxDebugger *, self->_debugger)->perf), (int32_t)(uint32_t)(((int64_t)(as3_getTimer()) - mark)));
	}
}

/**
 * Goes through the game state and draws all the game objects and special effects.
 */
void FlxGame_draw(FlxGame *self)
{
	uint32_t mark = 0;
	AS3_SELF(self);
	mark = AS3_UINT(as3_getTimer());
	FlxG_lockCameras();
	V_FlxBasic_draw(self->_state);
	FlxG_drawPlugins();
	FlxG_unlockCameras();
	if (self->_debuggerUp) {
		Perf_flixelDraw((Perf *)(AS3_NN(FlxDebugger *, self->_debugger)->perf), (int32_t)(uint32_t)(((int64_t)(as3_getTimer()) - mark)));
	}
}

/**
 * Used to instantiate the guts of the flixel game object once we have a valid reference to the root.
 *
 * @param	FlashEvent	Just a Flash system event, not too important for our purposes.
 */
void FlxGame_create(FlxGame *self, Event *FlashEvent)
{
	AS3_SELF(self);
	if (DisplayObject_get_root((DisplayObject *)self) == NULL) {
		return;
	}
	V_EventDispatcher_removeEventListener(self, Event_ENTER_FRAME, any_fn(self, (void *)FlxGame_create), false);
	self->_total = AS3_UINT(as3_getTimer());
	/* Set up the view window and double buffering */
	AS3_STORE_WB(const char *, AS3_NN(Stage *, DisplayObject_get_stage((DisplayObject *)self))->scaleMode, StageScaleMode_NO_SCALE);
	AS3_STORE_WB(const char *, AS3_NN(Stage *, DisplayObject_get_stage((DisplayObject *)self))->align, StageAlign_TOP_LEFT);
	AS3_NN(Stage *, DisplayObject_get_stage((DisplayObject *)self))->frameRate = (Number)(self->_flashFramerate);
	/* Add basic input event listeners and mouse container */
	V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), MouseEvent_MOUSE_DOWN, any_fn(self, (void *)FlxGame_onMouseDown), false, 0, false);
	V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), MouseEvent_MOUSE_UP, any_fn(self, (void *)FlxGame_onMouseUp), false, 0, false);
	V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), MouseEvent_MOUSE_WHEEL, any_fn(self, (void *)FlxGame_onMouseWheel), false, 0, false);
	V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), KeyboardEvent_KEY_DOWN, any_fn(self, (void *)FlxGame_onKeyDown), false, 0, false);
	V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), KeyboardEvent_KEY_UP, any_fn(self, (void *)FlxGame_onKeyUp), false, 0, false);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_mouse);
	/* Let mobile devs opt out of unnecessary overlays. */
	if (!FlxG_mobile) {
		/* Debugger overlay */
		if (FlxG_debug || self->forceDebugger) {
			AS3_STORE_FIELD(FlxDebugger *, self, self->_debugger, FlxDebugger_new((FlxG_width * FlxCamera_defaultZoom), (FlxG_height * FlxCamera_defaultZoom)));
			DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_debugger);
		}
		/* Volume display tab */
		FlxGame_createSoundTray((FlxGame *)self);
		/* Focus gained/lost monitoring */
		V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), Event_DEACTIVATE, any_fn(self, (void *)FlxGame_onFocusLost), false, 0, false);
		V_EventDispatcher_addEventListener(DisplayObject_get_stage((DisplayObject *)self), Event_ACTIVATE, any_fn(self, (void *)FlxGame_onFocus), false, 0, false);
		FlxGame_createFocusScreen((FlxGame *)self);
	}
	/* Finally, set up an event for the actual game loop stuff. */
	V_EventDispatcher_addEventListener(self, Event_ENTER_FRAME, any_fn(self, (void *)FlxGame_onEnterFrame), false, 0, false);
}

/**
 * Sets up the "sound tray", the little volume meter that pops down sometimes.
 */
void FlxGame_createSoundTray(FlxGame *self)
{
	Bitmap *tmp = NULL;
	TextField *text = NULL;
	uint32_t bx = 0;
	uint32_t by = 0;
	uint32_t i = 0;
	FlxSave *soundPrefs = NULL;
	TextField *_t1;
	TextFormat *_t2;
	int32_t _t3;
	AS3_SELF(self);
	AS3_NN(Sprite *, self->_soundTray)->visible = false;
	AS3_NN(Sprite *, self->_soundTray)->scaleX = 2;
	AS3_NN(Sprite *, self->_soundTray)->scaleY = 2;
	tmp = Bitmap_new(BitmapData_new(80, 30, true, AS3_UINT(0x7F000000)), "auto", false);
	AS3_NN(Sprite *, self->_soundTray)->x = (((((Number)FlxG_width / 2)) * FlxCamera_defaultZoom) - ((((Number)(V_DisplayObject_get_width(tmp)) / 2)) * AS3_NN(Sprite *, self->_soundTray)->scaleX));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self->_soundTray, (DisplayObject *)tmp);
	text = TextField_new();
	V_DisplayObject_set_width(text, V_DisplayObject_get_width(tmp));
	V_DisplayObject_set_height(text, V_DisplayObject_get_height(tmp));
	TextField_set_multiline(text, true);
	TextField_set_wordWrap(text, true);
	AS3_NN(TextField *, text)->selectable = false;
	AS3_NN(TextField *, text)->embedFonts = true;
	AS3_STORE_FIELD(const char *, AS3_NN(TextField *, text), AS3_NN(TextField *, text)->antiAliasType, AntiAliasType_NORMAL);
	AS3_STORE_FIELD(const char *, AS3_NN(TextField *, text), AS3_NN(TextField *, text)->gridFitType, GridFitType_PIXEL);
	_t1 = text, TextField_set_defaultTextFormat(_t1, (_t2 = TextFormat_new("system", any_num(8), any_num(0xffffff), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, "center", any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL))));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self->_soundTray, (DisplayObject *)text);
	TextField_set_text(text, "VOLUME");
	AS3_NN(TextField *, text)->y = 16;
	bx = 10;
	by = 14;
	AS3_STORE_FIELD(As3List *, self, self->_soundTrayBars, List_new());
	i = 0;
	while ((int64_t)i < (int64_t)10) {
		tmp = Bitmap_new((_t3 = (int32_t)(++i), BitmapData_new(4, _t3, false, AS3_UINT(0xffffff))), "auto", false);
		AS3_NN(Bitmap *, tmp)->x = (Number)(bx);
		AS3_NN(Bitmap *, tmp)->y = (Number)(by);
		List_push(AS3_NN(As3List *, self->_soundTrayBars), any_obj(DisplayObjectContainer_addChild((DisplayObjectContainer *)self->_soundTray, (DisplayObject *)tmp)));
		bx = (uint32_t)(((int64_t)bx + 6));
		by--;
	}
	AS3_NN(Sprite *, self->_soundTray)->y = (-(V_DisplayObject_get_height(self->_soundTray)));
	AS3_NN(Sprite *, self->_soundTray)->visible = false;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_soundTray);
	/* load saved sound preferences for this game if they exist */
	soundPrefs = FlxSave_new();
	if (FlxSave_bind((FlxSave *)soundPrefs, "flixel") && (!any_is_null(dyn_get_site(&_dx9, NULL, AS3_NN(FlxSave *, soundPrefs)->data, "sound")))) {
		if (!any_is_null(dyn_get_site(&_dx11, NULL, dyn_get_site(&_dx10, NULL, AS3_NN(FlxSave *, soundPrefs)->data, "sound"), "volume"))) {
			FlxG_set_volume(any_to_num(dyn_get_site(&_dx13, NULL, dyn_get_site(&_dx12, NULL, AS3_NN(FlxSave *, soundPrefs)->data, "sound"), "volume")));
		}
		if (!any_is_null(dyn_get_site(&_dx15, NULL, dyn_get_site(&_dx14, NULL, AS3_NN(FlxSave *, soundPrefs)->data, "sound"), "mute"))) {
			FlxG_mute = dyn_bool_site(&_dx17, NULL, dyn_get_site(&_dx16, NULL, AS3_NN(FlxSave *, soundPrefs)->data, "sound"), "mute");
		}
		FlxSave_destroy((FlxSave *)soundPrefs);
	}
}

/**
 * Sets up the darkened overlay with the big white "play" button that appears when a flixel game loses focus.
 */
void FlxGame_createFocusScreen(FlxGame *self)
{
	Graphics *gfx = NULL;
	uint32_t screenWidth = 0;
	uint32_t screenHeight = 0;
	uint32_t halfWidth = 0;
	uint32_t halfHeight = 0;
	uint32_t helper = 0;
	Bitmap *logo = NULL;
	Bitmap *_t1;
	AS3_SELF(self);
	gfx = Sprite_get_graphics(self->_focus);
	screenWidth = AS3_UINT((FlxG_width * FlxCamera_defaultZoom));
	screenHeight = AS3_UINT((FlxG_height * FlxCamera_defaultZoom));
	/* draw transparent black backdrop */
	Graphics_moveTo((Graphics *)gfx, 0, 0);
	Graphics_beginFill((Graphics *)gfx, 0, 0.5);
	Graphics_lineTo((Graphics *)gfx, (Number)(screenWidth), 0);
	Graphics_lineTo((Graphics *)gfx, (Number)(screenWidth), (Number)(screenHeight));
	Graphics_lineTo((Graphics *)gfx, 0, (Number)(screenHeight));
	Graphics_lineTo((Graphics *)gfx, 0, 0);
	Graphics_endFill((Graphics *)gfx);
	/* draw white arrow */
	halfWidth = AS3_UINT(((Number)screenWidth / 2));
	halfHeight = AS3_UINT(((Number)screenHeight / 2));
	helper = AS3_UINT(((Number)(FlxU_min((Number)(halfWidth), (Number)(halfHeight))) / 3));
	Graphics_moveTo((Graphics *)gfx, (Number)(((int64_t)halfWidth - helper)), (Number)(((int64_t)halfHeight - helper)));
	Graphics_beginFill((Graphics *)gfx, AS3_UINT(0xffffff), 0.65);
	Graphics_lineTo((Graphics *)gfx, (Number)(((int64_t)halfWidth + helper)), (Number)(halfHeight));
	Graphics_lineTo((Graphics *)gfx, (Number)(((int64_t)halfWidth - helper)), (Number)(((int64_t)halfHeight + helper)));
	Graphics_lineTo((Graphics *)gfx, (Number)(((int64_t)halfWidth - helper)), (Number)(((int64_t)halfHeight - helper)));
	Graphics_endFill((Graphics *)gfx);
	logo = AS3_ANY_TO(Bitmap *, Embed_object(FlxGame_ImgLogo), &Bitmap_class);
	_t1 = logo, AS3_NN(Bitmap *, _t1)->scaleX = AS3_INT(((Number)helper / 10));
	if (AS3_NN(Bitmap *, logo)->scaleX < 1) {
		AS3_NN(Bitmap *, logo)->scaleX = 1;
	}
	AS3_NN(Bitmap *, logo)->scaleY = AS3_NN(Bitmap *, logo)->scaleX;
	AS3_NN(Bitmap *, logo)->x -= AS3_NN(Bitmap *, logo)->scaleX;
	AS3_NN(Bitmap *, logo)->alpha = 0.35;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self->_focus, (DisplayObject *)logo);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_focus);
}

bool FlxGame_inited;
void FlxGame_static_init(void)
{
	if (FlxGame_inited)
		return;
	FlxGame_inited = true;
	Sprite_static_init();
}
