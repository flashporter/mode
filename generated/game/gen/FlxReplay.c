/* org/flixel/system/FlxReplay.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */

static const As3GcRef FlxReplay_gcRefs[] = {
	{(uint16_t)offsetof(FlxReplay, _frames), 0},
};
const As3Class FlxReplay_class = {
	"FlxReplay", NULL, (void *(*)(void))FlxReplay_new,
	.gcRefs = FlxReplay_gcRefs,
	.gcRefCount = 1,
};

FlxReplay *FlxReplay_new(void)
{
	FlxReplay *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxReplay_class;
	self->seed = NAN;
	FlxReplay_ctor(self);
	return self;
}

/**
 * Instantiate a new replay object.  Doesn't actually do much until you call create() or load().
 */
void FlxReplay_ctor(FlxReplay *self)
{
	self->seed = 0;
	self->frame = 0;
	self->frameCount = 0;
	self->finished = false;
	AS3_STORE_FIELD(As3List *, self, self->_frames, NULL);
	self->_capacity = 0;
	self->_marker = 0;
}

/**
 * Clean up memory.
 */
void FlxReplay_destroy(FlxReplay *self)
{
	int32_t i = 0;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	if (self->_frames == NULL) {
		return;
	}
	i = (int32_t)(uint32_t)(((int64_t)self->frameCount - 1));
	while (i >= 0) {
		FrameRecord_destroy((FrameRecord *)(AS3_AS(any_to_inst((_t1 = self->_frames, _t2 = i--, List_get(_t1, _t2))), FrameRecord)));
	}
	AS3_STORE_FIELD(As3List *, self, self->_frames, NULL);
}

/**
 * Create a new gameplay recording.  Requires the current random number generator seed.
 *
 * @param	Seed	The current seed from the random number generator.
 */
void FlxReplay_create(FlxReplay *self, Number Seed)
{
	AS3_SELF(self);
	FlxReplay_destroy((FlxReplay *)self);
	FlxReplay_init((FlxReplay *)self);
	self->seed = Seed;
	FlxReplay_rewind((FlxReplay *)self);
}

/**
 * Load replay data from a <code>String</code> object.
 * Strings can come from embedded assets or external
 * files loaded through the debugger overlay.
 *
 * @param	FileContents	A <code>String</code> object containing a gameplay recording.
 */
void FlxReplay_load(FlxReplay *self, const char *FileContents)
{
	As3List *lines = NULL;
	const char *line = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	As3List *_t3;
	int32_t _t4;
	FrameRecord *_t5;
	Number _t6;
	AS3_SELF(self);
	FlxReplay_init((FlxReplay *)self);
	lines = as3_str_split(AS3_NN(const char *, FileContents), "\n", 0x7fffffff);
	self->seed = any_to_num(List_get(lines, 0));
	i = 1;
	l = AS3_NN(As3List *, lines)->length;
	while (i < l) {
		line = any_coerce_str(any_as_prim((_t1 = lines, _t2 = i++, List_get(_t1, (int32_t)(_t2))), 's'));
		if (as3_strlen(AS3_NN(const char *, line)) > 3) {
			_t3 = self->_frames, _t4 = self->frameCount++, _t5 = FrameRecord_load((FrameRecord *)(FrameRecord_new()), line), List_set(_t3, _t4, any_obj(_t5));
			if (self->frameCount >= self->_capacity) {
				_t6 = ((Number)self->_capacity * 2), self->_capacity = AS3_INT(_t6), _t6;
				List_setLength(self->_frames, AS3_UINT(self->_capacity), ANY_UNDEF);
			}
		}
	}
	FlxReplay_rewind((FlxReplay *)self);
}

/**
 * Common initialization terms used by both <code>create()</code> and <code>load()</code> to set up the replay object.
 */
void FlxReplay_init(FlxReplay *self)
{
	AS3_SELF(self);
	self->_capacity = 100;
	AS3_STORE_FIELD(As3List *, self, self->_frames, List_newLength(self->_capacity));
	self->frameCount = 0;
}

/**
 * Save the current recording data off to a <code>String</code> object.
 * Basically goes through and calls <code>FrameRecord.save()</code> on each frame in the replay.
 *
 * return	The gameplay recording in simple ASCII format.
 */
const char *FlxReplay_save(FlxReplay *self)
{
	const char *output = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	As3StrOwn output_own = {0};
	AS3_SELF(self);
	if (self->frameCount <= 0) {
		return NULL;
	}
	output = AS3_CAT(as3_num_str(self->seed), "\n");
	i = 0;
	while ((int64_t)i < (int64_t)self->frameCount) {
		output = AS3_CAT_OWN(&output_own, output, AS3_CAT(any_to_str(dyn_callv_site(&_dx1, NULL, (_t1 = self->_frames, _t2 = i++, List_get(_t1, (int32_t)(_t2))), "save", 0, NULL)), "\n"));
	}
	return output;
	return NULL;
}

/**
 * Get the current input data from the input managers and store it in a new frame record.
 */
void FlxReplay_recordFrame(FlxReplay *self)
{
	As3List *keysRecord = NULL;
	MouseRecord *mouseRecord = NULL;
	As3List *_t1;
	int32_t _t2;
	FrameRecord *_t3;
	Number _t4;
	FrameRecord *_t5;
	Number _t6;
	AS3_SELF(self);
	keysRecord = Input_record((Input *)FlxG_keys);
	mouseRecord = Mouse_record((Mouse *)FlxG_mouse);
	if (((keysRecord == NULL)) && ((mouseRecord == NULL))) {
		self->frame++;
		return;
	}
	_t1 = self->_frames, _t2 = self->frameCount++, _t5 = (_t3 = FrameRecord_new(), _t4 = self->frame++, FrameRecord_create((FrameRecord *)_t3, _t4, keysRecord, mouseRecord)), List_set(_t1, _t2, any_obj(_t5));
	if (self->frameCount >= self->_capacity) {
		_t6 = ((Number)self->_capacity * 2), self->_capacity = AS3_INT(_t6), _t6;
		List_setLength(self->_frames, AS3_UINT(self->_capacity), ANY_UNDEF);
	}
}

/**
 * Get the current frame record data and load it into the input managers.
 */
void FlxReplay_playNextFrame(FlxReplay *self)
{
	FrameRecord *fr = NULL;
	int32_t _t1;
	As3List *_t2;
	int32_t _t3;
	AS3_SELF(self);
	FlxG_resetInput();
	if (self->_marker >= self->frameCount) {
		self->finished = true;
		return;
	}
	if (_t1 = AS3_NN(FrameRecord *, (AS3_AS(any_to_inst(List_get(self->_frames, self->_marker)), FrameRecord)))->frame, (_t1 != self->frame++)) {
		return;
	}
	fr = AS3_ITEM_TO(FrameRecord *, (_t2 = self->_frames, _t3 = self->_marker++, List_get(_t2, _t3)), (_t2 = self->_frames, _t3 = self->_marker++, List_getObj(_t2, _t3)), &FrameRecord_class);
	if (AS3_NN(FrameRecord *, fr)->keys != NULL) {
		Input_playback((Input *)FlxG_keys, AS3_NN(FrameRecord *, fr)->keys);
	}
	if (AS3_NN(FrameRecord *, fr)->mouse != NULL) {
		Mouse_playback((Mouse *)FlxG_mouse, AS3_NN(FrameRecord *, fr)->mouse);
	}
}

/**
 * Reset the replay back to the first frame.
 */
void FlxReplay_rewind(FlxReplay *self)
{
	AS3_SELF(self);
	self->_marker = 0;
	self->frame = 0;
	self->finished = false;
}

void FlxReplay_static_init(void)
{
}
