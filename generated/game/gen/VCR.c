/* org/flixel/system/debug/VCR.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char VCR_ImgOpen[] = "org/flixel/data/vcr/open.png";
const char VCR_ImgRecordOff[] = "org/flixel/data/vcr/record_off.png";
const char VCR_ImgRecordOn[] = "org/flixel/data/vcr/record_on.png";
const char VCR_ImgStop[] = "org/flixel/data/vcr/stop.png";
const char VCR_ImgFlixel[] = "org/flixel/data/vcr/flixel.png";
const char VCR_ImgRestart[] = "org/flixel/data/vcr/restart.png";
const char VCR_ImgPause[] = "org/flixel/data/vcr/pause.png";
const char VCR_ImgPlay[] = "org/flixel/data/vcr/play.png";
const char VCR_ImgStep[] = "org/flixel/data/vcr/step.png";
As3List *VCR_FILE_TYPES;
const char *VCR_DEFAULT_FILE_NAME = "replay.fgr";

static const GameVT VCR_gvt = {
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
static const As3GcRef VCR_gcRefs[] = {
	{(uint16_t)offsetof(VCR, _listeners), 1},
	{(uint16_t)offsetof(VCR, _dispatchTarget), 1},
	{(uint16_t)offsetof(VCR, name), 0},
	{(uint16_t)offsetof(VCR, _mask), 0},
	{(uint16_t)offsetof(VCR, _maskOwner), 0},
	{(uint16_t)offsetof(VCR, _parent), 0},
	{(uint16_t)offsetof(VCR, loadedBy), 0},
	{(uint16_t)offsetof(VCR, blendMode), 0},
	{(uint16_t)offsetof(VCR, filters), 0},
	{(uint16_t)offsetof(VCR, scrollRect), 0},
	{(uint16_t)offsetof(VCR, opaqueBackground), 1},
	{(uint16_t)offsetof(VCR, accessibilityProperties), 1},
	{(uint16_t)offsetof(VCR, scale9Grid), 0},
	{(uint16_t)offsetof(VCR, _clipBd), 0},
	{(uint16_t)offsetof(VCR, _filterBd), 0},
	{(uint16_t)offsetof(VCR, _cacheBd), 0},
	{(uint16_t)offsetof(VCR, _ct), 0},
	{(uint16_t)offsetof(VCR, focusRect), 1},
	{(uint16_t)offsetof(VCR, contextMenu), 1},
	{(uint16_t)offsetof(VCR, _children), 0},
	{(uint16_t)offsetof(VCR, hitArea), 0},
	{(uint16_t)offsetof(VCR, soundTransform), 1},
	{(uint16_t)offsetof(VCR, _graphics), 0},
	{(uint16_t)offsetof(VCR, _open), 0},
	{(uint16_t)offsetof(VCR, _recordOff), 0},
	{(uint16_t)offsetof(VCR, _recordOn), 0},
	{(uint16_t)offsetof(VCR, _stop), 0},
	{(uint16_t)offsetof(VCR, _flixel), 0},
	{(uint16_t)offsetof(VCR, _restart), 0},
	{(uint16_t)offsetof(VCR, _pause), 0},
	{(uint16_t)offsetof(VCR, _play), 0},
	{(uint16_t)offsetof(VCR, _step), 0},
	{(uint16_t)offsetof(VCR, _file), 0},
	{(uint16_t)offsetof(VCR, _runtimeDisplay), 0},
};
const As3Class VCR_class = {
	"VCR", &Sprite_class, (void *(*)(void))VCR_new,
	.gvt = &VCR_gvt,
	.gcRefs = VCR_gcRefs,
	.gcRefCount = 34,
};

VCR *VCR_new(void)
{
	if (!VCR_inited)
		VCR_static_init();
	VCR *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &VCR_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	VCR_ctor(self);
	return self;
}

/**
 * Creates the "VCR" control panel for debugger pausing, stepping, and recording.
 */
void VCR_ctor(VCR *self)
{
	uint32_t spacing = 0;
	TextField *_t1;
	TextFormat *_t2;
	SUPER(Sprite_ctor((Sprite *)self));
	spacing = 7;
	AS3_STORE_FIELD(Bitmap *, self, self->_open, AS3_ANY_TO(Bitmap *, Embed_object(VCR_ImgOpen), &Bitmap_class));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_open);
	AS3_STORE_FIELD(Bitmap *, self, self->_recordOff, AS3_ANY_TO(Bitmap *, Embed_object(VCR_ImgRecordOff), &Bitmap_class));
	AS3_NN(Bitmap *, self->_recordOff)->x = ((AS3_NN(Bitmap *, self->_open)->x + V_DisplayObject_get_width(self->_open)) + spacing);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_recordOff);
	AS3_STORE_FIELD(Bitmap *, self, self->_recordOn, AS3_ANY_TO(Bitmap *, Embed_object(VCR_ImgRecordOn), &Bitmap_class));
	AS3_NN(Bitmap *, self->_recordOn)->x = AS3_NN(Bitmap *, self->_recordOff)->x;
	AS3_NN(Bitmap *, self->_recordOn)->visible = false;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_recordOn);
	AS3_STORE_FIELD(Bitmap *, self, self->_stop, AS3_ANY_TO(Bitmap *, Embed_object(VCR_ImgStop), &Bitmap_class));
	AS3_NN(Bitmap *, self->_stop)->x = AS3_NN(Bitmap *, self->_recordOff)->x;
	AS3_NN(Bitmap *, self->_stop)->visible = false;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_stop);
	AS3_STORE_FIELD(Bitmap *, self, self->_flixel, AS3_ANY_TO(Bitmap *, Embed_object(VCR_ImgFlixel), &Bitmap_class));
	AS3_NN(Bitmap *, self->_flixel)->x = ((AS3_NN(Bitmap *, self->_recordOff)->x + V_DisplayObject_get_width(self->_recordOff)) + spacing);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_flixel);
	AS3_STORE_FIELD(Bitmap *, self, self->_restart, AS3_ANY_TO(Bitmap *, Embed_object(VCR_ImgRestart), &Bitmap_class));
	AS3_NN(Bitmap *, self->_restart)->x = ((AS3_NN(Bitmap *, self->_flixel)->x + V_DisplayObject_get_width(self->_flixel)) + spacing);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_restart);
	AS3_STORE_FIELD(Bitmap *, self, self->_pause, AS3_ANY_TO(Bitmap *, Embed_object(VCR_ImgPause), &Bitmap_class));
	AS3_NN(Bitmap *, self->_pause)->x = ((AS3_NN(Bitmap *, self->_restart)->x + V_DisplayObject_get_width(self->_restart)) + spacing);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_pause);
	AS3_STORE_FIELD(Bitmap *, self, self->_play, AS3_ANY_TO(Bitmap *, Embed_object(VCR_ImgPlay), &Bitmap_class));
	AS3_NN(Bitmap *, self->_play)->x = AS3_NN(Bitmap *, self->_pause)->x;
	AS3_NN(Bitmap *, self->_play)->visible = false;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_play);
	AS3_STORE_FIELD(Bitmap *, self, self->_step, AS3_ANY_TO(Bitmap *, Embed_object(VCR_ImgStep), &Bitmap_class));
	AS3_NN(Bitmap *, self->_step)->x = ((AS3_NN(Bitmap *, self->_pause)->x + V_DisplayObject_get_width(self->_pause)) + spacing);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_step);
	AS3_STORE_FIELD(TextField *, self, self->_runtimeDisplay, TextField_new());
	V_DisplayObject_set_width(self->_runtimeDisplay, V_DisplayObject_get_width(self));
	AS3_NN(TextField *, self->_runtimeDisplay)->x = V_DisplayObject_get_width(self);
	AS3_NN(TextField *, self->_runtimeDisplay)->y = (-2);
	TextField_set_multiline(self->_runtimeDisplay, false);
	TextField_set_wordWrap(self->_runtimeDisplay, false);
	AS3_NN(TextField *, self->_runtimeDisplay)->selectable = false;
	_t1 = self->_runtimeDisplay, TextField_set_defaultTextFormat(_t1, (_t2 = TextFormat_new("Courier", any_num(12), any_num(0xffffff), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, "center", any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL))));
	AS3_NN(TextField *, self->_runtimeDisplay)->visible = false;
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self, (DisplayObject *)self->_runtimeDisplay);
	self->_runtime = 0;
	self->stepRequested = false;
	AS3_STORE_FIELD(FileReference *, self, self->_file, NULL);
	VCR_unpress((VCR *)self);
	VCR_checkOver((VCR *)self);
	VCR_updateGUI((VCR *)self);
	V_EventDispatcher_addEventListener(self, Event_ENTER_FRAME, any_fn(self, (void *)VCR_init), false, 0, false);
}

/**
 * Clean up memory.
 */
void VCR_destroy(VCR *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(FileReference *, self, self->_file, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_open);
	AS3_STORE_FIELD(Bitmap *, self, self->_open, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_recordOff);
	AS3_STORE_FIELD(Bitmap *, self, self->_recordOff, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_recordOn);
	AS3_STORE_FIELD(Bitmap *, self, self->_recordOn, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_stop);
	AS3_STORE_FIELD(Bitmap *, self, self->_stop, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_flixel);
	AS3_STORE_FIELD(Bitmap *, self, self->_flixel, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_restart);
	AS3_STORE_FIELD(Bitmap *, self, self->_restart, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_pause);
	AS3_STORE_FIELD(Bitmap *, self, self->_pause, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_play);
	AS3_STORE_FIELD(Bitmap *, self, self->_play, NULL);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, (DisplayObject *)self->_step);
	AS3_STORE_FIELD(Bitmap *, self, self->_step, NULL);
	V_EventDispatcher_removeEventListener(DisplayObject_get_parent((DisplayObject *)self), MouseEvent_MOUSE_MOVE, any_fn(self, (void *)VCR_onMouseMove), false);
	V_EventDispatcher_removeEventListener(DisplayObject_get_parent((DisplayObject *)self), MouseEvent_MOUSE_DOWN, any_fn(self, (void *)VCR_onMouseDown), false);
	V_EventDispatcher_removeEventListener(DisplayObject_get_parent((DisplayObject *)self), MouseEvent_MOUSE_UP, any_fn(self, (void *)VCR_onMouseUp), false);
}

/**
 * Usually called by FlxGame when a requested recording has begun.
 * Just updates the VCR GUI so the buttons are in the right state.
 */
void VCR_recording(VCR *self)
{
	AS3_SELF(self);
	AS3_NN(Bitmap *, self->_stop)->visible = false;
	AS3_NN(Bitmap *, self->_recordOff)->visible = false;
	AS3_NN(Bitmap *, self->_recordOn)->visible = true;
}

/**
 * Usually called by FlxGame when a replay has been stopped.
 * Just updates the VCR GUI so the buttons are in the right state.
 */
void VCR_stopped(VCR *self)
{
	AS3_SELF(self);
	AS3_NN(Bitmap *, self->_stop)->visible = false;
	AS3_NN(Bitmap *, self->_recordOn)->visible = false;
	AS3_NN(Bitmap *, self->_recordOff)->visible = true;
}

/**
 * Usually called by FlxGame when a requested replay has begun.
 * Just updates the VCR GUI so the buttons are in the right state.
 */
void VCR_playing(VCR *self)
{
	AS3_SELF(self);
	AS3_NN(Bitmap *, self->_recordOff)->visible = false;
	AS3_NN(Bitmap *, self->_recordOn)->visible = false;
	AS3_NN(Bitmap *, self->_stop)->visible = true;
}

/**
 * Just updates the VCR GUI so the runtime displays roughly the right thing.
 */
void VCR_updateRuntime(VCR *self, uint32_t Time)
{
	TextField *_t1;
	const char *_t2;
	AS3_SELF(self);
	self->_runtime = (uint32_t)(((int64_t)self->_runtime + Time));
	_t1 = self->_runtimeDisplay, TextField_set_text(_t1, (_t2 = FlxU_formatTime(((Number)self->_runtime / 1000), true)));
	if (!(AS3_NN(TextField *, self->_runtimeDisplay)->visible)) {
		AS3_NN(TextField *, self->_runtimeDisplay)->visible = true;
	}
}

/* *** ACTUAL BUTTON BEHAVIORS *** // */
/**
 * Called when the "open file" button is pressed.
 * Opens the file dialog and registers event handlers for the file dialog.
 */
void VCR_onOpen(VCR *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(FileReference *, self, self->_file, FileReference_new());
	V_EventDispatcher_addEventListener(self->_file, Event_SELECT, any_fn(self, (void *)VCR_onOpenSelect), false, 0, false);
	V_EventDispatcher_addEventListener(self->_file, Event_CANCEL, any_fn(self, (void *)VCR_onOpenCancel), false, 0, false);
	FileReference_browse((FileReference *)self->_file, VCR_FILE_TYPES);
}

/**
 * Called when a file is picked from the file dialog.
 * Attempts to load the file and registers file loading event handlers.
 *
 * @param	E	Flash event.
 */
void VCR_onOpenSelect(VCR *self, Event *E)
{
	AS3_SELF(self);
	V_EventDispatcher_removeEventListener(self->_file, Event_SELECT, any_fn(self, (void *)VCR_onOpenSelect), false);
	V_EventDispatcher_removeEventListener(self->_file, Event_CANCEL, any_fn(self, (void *)VCR_onOpenCancel), false);
	V_EventDispatcher_addEventListener(self->_file, Event_COMPLETE, any_fn(self, (void *)VCR_onOpenComplete), false, 0, false);
	V_EventDispatcher_addEventListener(self->_file, IOErrorEvent_IO_ERROR, any_fn(self, (void *)VCR_onOpenError), false, 0, false);
	FileReference_load((FileReference *)self->_file);
}

/**
 * Called when a file is opened successfully.
 * If there's stuff inside, then the contents are loaded into a new replay.
 *
 * @param	E	Flash Event.
 */
void VCR_onOpenComplete(VCR *self, Event *E)
{
	const char *fileContents = NULL;
	As3Bytes *data = NULL;
	AS3_SELF(self);
	V_EventDispatcher_removeEventListener(self->_file, Event_COMPLETE, any_fn(self, (void *)VCR_onOpenComplete), false);
	V_EventDispatcher_removeEventListener(self->_file, IOErrorEvent_IO_ERROR, any_fn(self, (void *)VCR_onOpenError), false);
	/* Turn the file into a giant string */
	fileContents = NULL;
	data = ((As3Bytes *)any_to_obj(AS3_NN(FileReference *, self->_file)->data));
	if (data != NULL) {
		fileContents = As3Bytes_readUTFBytes(data, As3Bytes_get_bytesAvailable(data));
	}
	AS3_STORE_FIELD(FileReference *, self, self->_file, NULL);
	if (((fileContents == NULL)) || ((as3_strlen(AS3_NN(const char *, fileContents)) <= 0))) {
		FlxG_log(any_str("ERROR: Empty flixel gameplay record."));
		return;
	}
	FlxG_loadReplay(fileContents, NULL, NULL, 0, any_obj(NULL));
}

/**
 * Called if the open file dialog is canceled.
 *
 * @param	E	Flash Event.
 */
void VCR_onOpenCancel(VCR *self, Event *E)
{
	AS3_SELF(self);
	V_EventDispatcher_removeEventListener(self->_file, Event_SELECT, any_fn(self, (void *)VCR_onOpenSelect), false);
	V_EventDispatcher_removeEventListener(self->_file, Event_CANCEL, any_fn(self, (void *)VCR_onOpenCancel), false);
	AS3_STORE_FIELD(FileReference *, self, self->_file, NULL);
}

/**
 * Called if there is a file open error.
 *
 * @param	E	Flash Event.
 */
void VCR_onOpenError(VCR *self, Event *E)
{
	AS3_SELF(self);
	V_EventDispatcher_removeEventListener(self->_file, Event_COMPLETE, any_fn(self, (void *)VCR_onOpenComplete), false);
	V_EventDispatcher_removeEventListener(self->_file, IOErrorEvent_IO_ERROR, any_fn(self, (void *)VCR_onOpenError), false);
	AS3_STORE_FIELD(FileReference *, self, self->_file, NULL);
	FlxG_log(any_str("ERROR: Unable to open flixel gameplay record."));
}

/**
 * Called when the user presses the white record button.
 * If Alt is pressed, the current state is reset, and a new recording is requested.
 * If Alt is NOT pressed, the game is reset, and a new recording is requested.
 *
 * @param	StandardMode	Whether to reset the whole game, or just this <code>FlxState</code>.  StandardMode == false is useful for recording demos or attract modes.
 */
void VCR_onRecord(VCR *self, bool StandardMode)
{
	AS3_SELF(self);
	if (AS3_NN(Bitmap *, self->_play)->visible) {
		VCR_onPlay((VCR *)self);
	}
	FlxG_recordReplay(StandardMode);
}

/**
 * Called when the user presses the red record button.
 * Stops the current recording, opens the save file dialog, and registers event handlers.
 */
void VCR_stopRecording(VCR *self)
{
	const char *data = NULL;
	AS3_SELF(self);
	data = FlxG_stopRecording();
	if (((data != NULL)) && ((as3_strlen(AS3_NN(const char *, data)) > 0))) {
		AS3_STORE_FIELD(FileReference *, self, self->_file, FileReference_new());
		V_EventDispatcher_addEventListener(self->_file, Event_COMPLETE, any_fn(self, (void *)VCR_onSaveComplete), false, 0, false);
		V_EventDispatcher_addEventListener(self->_file, Event_CANCEL, any_fn(self, (void *)VCR_onSaveCancel), false, 0, false);
		V_EventDispatcher_addEventListener(self->_file, IOErrorEvent_IO_ERROR, any_fn(self, (void *)VCR_onSaveError), false, 0, false);
		FileReference_save((FileReference *)self->_file, any_str(data), VCR_DEFAULT_FILE_NAME);
	}
}

/**
 * Called when the file is saved successfully.
 *
 * @param	E	Flash Event.
 */
void VCR_onSaveComplete(VCR *self, Event *E)
{
	AS3_SELF(self);
	V_EventDispatcher_removeEventListener(self->_file, Event_COMPLETE, any_fn(self, (void *)VCR_onSaveComplete), false);
	V_EventDispatcher_removeEventListener(self->_file, Event_CANCEL, any_fn(self, (void *)VCR_onSaveCancel), false);
	V_EventDispatcher_removeEventListener(self->_file, IOErrorEvent_IO_ERROR, any_fn(self, (void *)VCR_onSaveError), false);
	AS3_STORE_FIELD(FileReference *, self, self->_file, NULL);
	FlxG_log(any_str("FLIXEL: successfully saved flixel gameplay record."));
}

/**
 * Called when the save file dialog is cancelled.
 *
 * @param	E	Flash Event.
 */
void VCR_onSaveCancel(VCR *self, Event *E)
{
	AS3_SELF(self);
	V_EventDispatcher_removeEventListener(self->_file, Event_COMPLETE, any_fn(self, (void *)VCR_onSaveComplete), false);
	V_EventDispatcher_removeEventListener(self->_file, Event_CANCEL, any_fn(self, (void *)VCR_onSaveCancel), false);
	V_EventDispatcher_removeEventListener(self->_file, IOErrorEvent_IO_ERROR, any_fn(self, (void *)VCR_onSaveError), false);
	AS3_STORE_FIELD(FileReference *, self, self->_file, NULL);
}

/**
 * Called if there is an error while saving the gameplay recording.
 *
 * @param	E	Flash Event.
 */
void VCR_onSaveError(VCR *self, Event *E)
{
	AS3_SELF(self);
	V_EventDispatcher_removeEventListener(self->_file, Event_COMPLETE, any_fn(self, (void *)VCR_onSaveComplete), false);
	V_EventDispatcher_removeEventListener(self->_file, Event_CANCEL, any_fn(self, (void *)VCR_onSaveCancel), false);
	V_EventDispatcher_removeEventListener(self->_file, IOErrorEvent_IO_ERROR, any_fn(self, (void *)VCR_onSaveError), false);
	AS3_STORE_FIELD(FileReference *, self, self->_file, NULL);
	FlxG_log(any_str("ERROR: problem saving flixel gameplay record."));
}

/**
 * Called when the user presses the stop button.
 * Stops the current replay.
 */
void VCR_onStop(VCR *self)
{
	AS3_SELF(self);
	FlxG_stopReplay();
}

/**
 * Called when the user presses the Rewind-looking button.
 * If Alt is pressed, the entire game is reset.
 * If Alt is NOT pressed, only the current state is reset.
 * The GUI is updated accordingly.
 *
 * @param	StandardMode	Whether to reset the current game (== true), or just the current state.  Just resetting the current state can be very handy for debugging.
 */
void VCR_onRestart(VCR *self, bool StandardMode)
{
	AS3_SELF(self);
	if ((void)(FlxG_reloadReplay(StandardMode)), false) {
		AS3_NN(Bitmap *, self->_recordOff)->visible = false;
		AS3_NN(Bitmap *, self->_recordOn)->visible = false;
		AS3_NN(Bitmap *, self->_stop)->visible = true;
	}
}

/**
 * Called when the user presses the Pause button.
 * This is different from user-defined pause behavior, or focus lost behavior.
 * Does NOT pause music playback!!
 */
void VCR_onPause(VCR *self)
{
	AS3_SELF(self);
	self->paused = true;
	AS3_NN(Bitmap *, self->_pause)->visible = false;
	AS3_NN(Bitmap *, self->_play)->visible = true;
}

/**
 * Called when the user presses the Play button.
 * This is different from user-defined unpause behavior, or focus gained behavior.
 */
void VCR_onPlay(VCR *self)
{
	AS3_SELF(self);
	self->paused = false;
	AS3_NN(Bitmap *, self->_play)->visible = false;
	AS3_NN(Bitmap *, self->_pause)->visible = true;
}

/**
 * Called when the user presses the fast-forward-looking button.
 * Requests a 1-frame step forward in the game loop.
 */
void VCR_onStep(VCR *self)
{
	AS3_SELF(self);
	if (!self->paused) {
		VCR_onPause((VCR *)self);
	}
	self->stepRequested = true;
}

/* ***EVENT HANDLERS*** // */
/**
 * Just sets up basic mouse listeners, a la FlxWindow.
 *
 * @param	E	Flash event.
 */
void VCR_init(VCR *self, Event *E)
{
	AS3_SELF(self);
	if (DisplayObject_get_root((DisplayObject *)self) == NULL) {
		return;
	}
	V_EventDispatcher_removeEventListener(self, Event_ENTER_FRAME, any_fn(self, (void *)VCR_init), false);
	V_EventDispatcher_addEventListener(DisplayObject_get_parent((DisplayObject *)self), MouseEvent_MOUSE_MOVE, any_fn(self, (void *)VCR_onMouseMove), false, 0, false);
	V_EventDispatcher_addEventListener(DisplayObject_get_parent((DisplayObject *)self), MouseEvent_MOUSE_DOWN, any_fn(self, (void *)VCR_onMouseDown), false, 0, false);
	V_EventDispatcher_addEventListener(DisplayObject_get_parent((DisplayObject *)self), MouseEvent_MOUSE_UP, any_fn(self, (void *)VCR_onMouseUp), false, 0, false);
}

/**
 * If the mouse moves, check to see if any buttons should be highlighted.
 *
 * @param	E	Flash mouse event.
 */
void VCR_onMouseMove(VCR *self, MouseEvent *E)
{
	AS3_SELF(self);
	if (!(VCR_checkOver((VCR *)self))) {
		VCR_unpress((VCR *)self);
	}
	VCR_updateGUI((VCR *)self);
}

/**
 * If the mouse is pressed down, check to see if the user started pressing down a specific button.
 *
 * @param	E	Flash mouse event.
 */
void VCR_onMouseDown(VCR *self, MouseEvent *E)
{
	AS3_SELF(self);
	VCR_unpress((VCR *)self);
	if (self->_overOpen) {
		self->_pressingOpen = true;
	}
	if (self->_overRecord) {
		self->_pressingRecord = true;
	}
	if (self->_overRestart) {
		self->_pressingRestart = true;
	}
	if (self->_overPause) {
		self->_pressingPause = true;
	}
	if (self->_overStep) {
		self->_pressingStep = true;
	}
}

/**
 * If the mouse is released, check to see if it was released over a button that was pressed.
 * If it was, take the appropriate action based on button state and visibility.
 *
 * @param	E	Flash mouse event.
 */
void VCR_onMouseUp(VCR *self, MouseEvent *E)
{
	AS3_SELF(self);
	if (self->_overOpen && self->_pressingOpen) {
		VCR_onOpen((VCR *)self);
	} else if (self->_overRecord && self->_pressingRecord) {
		if (AS3_NN(Bitmap *, self->_stop)->visible) {
			VCR_onStop((VCR *)self);
		} else if (AS3_NN(Bitmap *, self->_recordOn)->visible) {
			VCR_stopRecording((VCR *)self);
		} else {
			VCR_onRecord((VCR *)self, !(AS3_NN(MouseEvent *, E)->altKey));
		}
	} else if (self->_overRestart && self->_pressingRestart) {
		VCR_onRestart((VCR *)self, !(AS3_NN(MouseEvent *, E)->altKey));
	} else if (self->_overPause && self->_pressingPause) {
		if (AS3_NN(Bitmap *, self->_play)->visible) {
			VCR_onPlay((VCR *)self);
		} else {
			VCR_onPause((VCR *)self);
		}
	} else if (self->_overStep && self->_pressingStep) {
		VCR_onStep((VCR *)self);
	}
	VCR_unpress((VCR *)self);
	VCR_checkOver((VCR *)self);
	VCR_updateGUI((VCR *)self);
}

/* ***MISC GUI MGMT STUFF*** // */
/**
 * This function checks to see what button the mouse is currently over.
 * Has some special behavior based on whether a recording is happening or not.
 *
 * @return	Whether the mouse was over any buttons or not.
 */
bool VCR_checkOver(VCR *self)
{
	AS3_SELF(self);
	self->_overOpen = (self->_overRecord = (self->_overRestart = (self->_overPause = (self->_overStep = false))));
	if (((((DisplayObject_get_mouseX((DisplayObject *)self) < 0)) || ((DisplayObject_get_mouseX((DisplayObject *)self) > V_DisplayObject_get_width(self)))) || ((DisplayObject_get_mouseY((DisplayObject *)self) < 0))) || ((DisplayObject_get_mouseY((DisplayObject *)self) > 15))) {
		return false;
	}
	if (((DisplayObject_get_mouseX((DisplayObject *)self) >= AS3_NN(Bitmap *, self->_recordOff)->x)) && ((DisplayObject_get_mouseX((DisplayObject *)self) <= (AS3_NN(Bitmap *, self->_recordOff)->x + V_DisplayObject_get_width(self->_recordOff))))) {
		self->_overRecord = true;
	}
	if (!(AS3_NN(Bitmap *, self->_recordOn)->visible) && !self->_overRecord) {
		if (((DisplayObject_get_mouseX((DisplayObject *)self) >= AS3_NN(Bitmap *, self->_open)->x)) && ((DisplayObject_get_mouseX((DisplayObject *)self) <= (AS3_NN(Bitmap *, self->_open)->x + V_DisplayObject_get_width(self->_open))))) {
			self->_overOpen = true;
		} else if (((DisplayObject_get_mouseX((DisplayObject *)self) >= AS3_NN(Bitmap *, self->_restart)->x)) && ((DisplayObject_get_mouseX((DisplayObject *)self) <= (AS3_NN(Bitmap *, self->_restart)->x + V_DisplayObject_get_width(self->_restart))))) {
			self->_overRestart = true;
		} else if (((DisplayObject_get_mouseX((DisplayObject *)self) >= AS3_NN(Bitmap *, self->_pause)->x)) && ((DisplayObject_get_mouseX((DisplayObject *)self) <= (AS3_NN(Bitmap *, self->_pause)->x + V_DisplayObject_get_width(self->_pause))))) {
			self->_overPause = true;
		} else if (((DisplayObject_get_mouseX((DisplayObject *)self) >= AS3_NN(Bitmap *, self->_step)->x)) && ((DisplayObject_get_mouseX((DisplayObject *)self) <= (AS3_NN(Bitmap *, self->_step)->x + V_DisplayObject_get_width(self->_step))))) {
			self->_overStep = true;
		}
	}
	return true;
	return false;
}

/**
 * Sets all the pressed state variables for the buttons to false.
 */
void VCR_unpress(VCR *self)
{
	AS3_SELF(self);
	self->_pressingOpen = false;
	self->_pressingRecord = false;
	self->_pressingRestart = false;
	self->_pressingPause = false;
	self->_pressingStep = false;
}

/**
 * Figures out what buttons to highlight based on the _overWhatever and _pressingWhatever variables.
 */
void VCR_updateGUI(VCR *self)
{
	Bitmap *_t1;
	Bitmap *_t2;
	Bitmap *_t3;
	Bitmap *_t4;
	Bitmap *_t5;
	Bitmap *_t6;
	Bitmap *_t7;
	Bitmap *_t8;
	Bitmap *_t9;
	AS3_SELF(self);
	if (AS3_NN(Bitmap *, self->_recordOn)->visible) {
		_t1 = self->_open, AS3_NN(Bitmap *, _t1)->alpha = ((_t2 = self->_restart, AS3_NN(Bitmap *, _t2)->alpha = ((_t3 = self->_pause, AS3_NN(Bitmap *, _t3)->alpha = (AS3_NN(Bitmap *, self->_step)->alpha = 0.35)))));
		AS3_NN(Bitmap *, self->_recordOn)->alpha = 1.0;
		return;
	}
	if (self->_overOpen && ((AS3_NN(Bitmap *, self->_open)->alpha != 1.0))) {
		AS3_NN(Bitmap *, self->_open)->alpha = 1.0;
	} else if (!self->_overOpen && ((AS3_NN(Bitmap *, self->_open)->alpha != 0.8))) {
		AS3_NN(Bitmap *, self->_open)->alpha = 0.8;
	}
	if (self->_overRecord && ((AS3_NN(Bitmap *, self->_recordOff)->alpha != 1.0))) {
		_t4 = self->_recordOff, AS3_NN(Bitmap *, _t4)->alpha = ((_t5 = self->_recordOn, AS3_NN(Bitmap *, _t5)->alpha = (AS3_NN(Bitmap *, self->_stop)->alpha = 1.0)));
	} else if (!self->_overRecord && ((AS3_NN(Bitmap *, self->_recordOff)->alpha != 0.8))) {
		_t6 = self->_recordOff, AS3_NN(Bitmap *, _t6)->alpha = ((_t7 = self->_recordOn, AS3_NN(Bitmap *, _t7)->alpha = (AS3_NN(Bitmap *, self->_stop)->alpha = 0.8)));
	}
	if (self->_overRestart && ((AS3_NN(Bitmap *, self->_restart)->alpha != 1.0))) {
		AS3_NN(Bitmap *, self->_restart)->alpha = 1.0;
	} else if (!self->_overRestart && ((AS3_NN(Bitmap *, self->_restart)->alpha != 0.8))) {
		AS3_NN(Bitmap *, self->_restart)->alpha = 0.8;
	}
	if (self->_overPause && ((AS3_NN(Bitmap *, self->_pause)->alpha != 1.0))) {
		_t8 = self->_pause, AS3_NN(Bitmap *, _t8)->alpha = (AS3_NN(Bitmap *, self->_play)->alpha = 1.0);
	} else if (!self->_overPause && ((AS3_NN(Bitmap *, self->_pause)->alpha != 0.8))) {
		_t9 = self->_pause, AS3_NN(Bitmap *, _t9)->alpha = (AS3_NN(Bitmap *, self->_play)->alpha = 0.8);
	}
	if (self->_overStep && ((AS3_NN(Bitmap *, self->_step)->alpha != 1.0))) {
		AS3_NN(Bitmap *, self->_step)->alpha = 1.0;
	} else if (!self->_overStep && ((AS3_NN(Bitmap *, self->_step)->alpha != 0.8))) {
		AS3_NN(Bitmap *, self->_step)->alpha = 0.8;
	}
}

bool VCR_inited;
void VCR_static_init(void)
{
	if (VCR_inited)
		return;
	VCR_inited = true;
	Sprite_static_init();
	VCR_FILE_TYPES = LIST(any_obj(FileFilter_new("Flixel Game Recording", "*.fgr", NULL)));
}
