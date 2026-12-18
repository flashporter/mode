/* flash/display/MovieClip.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

As3List *MovieClip__moving;
As3Dict *MovieClip__offStage = NULL;
As3List *MovieClip__due;

static const GameVT MovieClip_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)MovieClip_sigOf,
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
	.DisplayObject_renderTree = (void *)MovieClip_renderTree,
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
static const As3GcRef MovieClip_gcRefs[] = {
	{(uint16_t)offsetof(MovieClip, _dyn), 0},
	{(uint16_t)offsetof(MovieClip, _listeners), 1},
	{(uint16_t)offsetof(MovieClip, _dispatchTarget), 1},
	{(uint16_t)offsetof(MovieClip, name), 0},
	{(uint16_t)offsetof(MovieClip, _mask), 0},
	{(uint16_t)offsetof(MovieClip, _maskOwner), 0},
	{(uint16_t)offsetof(MovieClip, _parent), 0},
	{(uint16_t)offsetof(MovieClip, loadedBy), 0},
	{(uint16_t)offsetof(MovieClip, blendMode), 0},
	{(uint16_t)offsetof(MovieClip, filters), 0},
	{(uint16_t)offsetof(MovieClip, scrollRect), 0},
	{(uint16_t)offsetof(MovieClip, opaqueBackground), 1},
	{(uint16_t)offsetof(MovieClip, accessibilityProperties), 1},
	{(uint16_t)offsetof(MovieClip, scale9Grid), 0},
	{(uint16_t)offsetof(MovieClip, _clipBd), 0},
	{(uint16_t)offsetof(MovieClip, _filterBd), 0},
	{(uint16_t)offsetof(MovieClip, _cacheBd), 0},
	{(uint16_t)offsetof(MovieClip, _ct), 0},
	{(uint16_t)offsetof(MovieClip, focusRect), 1},
	{(uint16_t)offsetof(MovieClip, contextMenu), 1},
	{(uint16_t)offsetof(MovieClip, _children), 0},
	{(uint16_t)offsetof(MovieClip, hitArea), 0},
	{(uint16_t)offsetof(MovieClip, soundTransform), 1},
	{(uint16_t)offsetof(MovieClip, _graphics), 0},
	{(uint16_t)offsetof(MovieClip, _swfShow), 1},
	{(uint16_t)offsetof(MovieClip, _swfDraw), 1},
	{(uint16_t)offsetof(MovieClip, _labelNames), 0},
	{(uint16_t)offsetof(MovieClip, _labelFrames), 0},
	{(uint16_t)offsetof(MovieClip, _scripts), 1},
	{(uint16_t)offsetof(MovieClip, currentScene), 1},
	{(uint16_t)offsetof(MovieClip, scenes), 0},
};
const As3Class MovieClip_class = {
	"MovieClip", &Sprite_class, (void *(*)(void))MovieClip_new,
	.gvt = &MovieClip_gvt,
	.gcRefs = MovieClip_gcRefs,
	.gcRefCount = 31,
};

MovieClip *MovieClip_new(void)
{
	if (!MovieClip_inited)
		MovieClip_static_init();
	MovieClip *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MovieClip_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	MovieClip_fields((MovieClip *)self);
	MovieClip_ctor(self);
	return self;
}

void MovieClip_ctor(MovieClip *self)
{
	SUPER(Sprite_ctor((Sprite *)self));
}

int32_t MovieClip_get_currentFrame(MovieClip *self)
{
	AS3_SELF(self);
	return self->_frame;
	return 0;
}

int32_t MovieClip_get_totalFrames(MovieClip *self)
{
	AS3_SELF(self);
	return self->_frames;
	return 0;
}

int32_t MovieClip_get_framesLoaded(MovieClip *self)
{
	AS3_SELF(self);
	return self->_frames;
	return 0;
}

bool MovieClip_get_isPlaying(MovieClip *self)
{
	AS3_SELF(self);
	return self->_playing;
	return false;
}

/* Loader.loadBytes: the frame count of the SWF */
void MovieClip_setTimeline(MovieClip *self, int32_t frames)
{
	AS3_SELF(self);
	self->_frames = ((frames > 1) ? frames : 1);
	self->_frame = 1;
	MovieClip_moving((MovieClip *)self);
}

/* SwfClip: the clip is a symbol's, with frames of content (frame 1 is shown now) */
void MovieClip_setSwfTimeline(MovieClip *self, int32_t frames, As3List *labelNames, As3List *labelFrames, Any show)
{
	AS3_SELF(self);
	self->_frames = ((frames > 1) ? frames : 1);
	self->_frame = 1;
	AS3_STORE_WB_ANY(self->_swfShow, show);
	AS3_STORE_FIELD(As3List *, self, self->_labelNames, labelNames);
	AS3_STORE_FIELD(As3List *, self, self->_labelFrames, labelFrames);
	any_callv(show, 1, (Any[]){any_num(1)});
	MovieClip_moving((MovieClip *)self);
}

/* a clip of the timeline with no instance names: nothing in it is reached by the code, so its frame says what it */
/* shows (SwfClip.draw) */
void MovieClip_setSwfQuiet(MovieClip *self, bool quiet)
{
	AS3_SELF(self);
	self->_swfQuiet = quiet;
}

Number MovieClip_sigOf(MovieClip *self, Number h)
{
	AS3_SELF(self);
	/* (not the frame's number: what a frame shows is the children. A clip that plays on and shows the same, GROW CUBE's */
	/* dragon, was another picture every frame) */
	if (!self->_swfQuiet) {
		return SUPER(Sprite_sigOf((Sprite *)self, h));
	}
	if (V_DisplayObject_pixelContent(self)) {
		DisplayObject_sigBad = true;
		return h;
	}
	/* pictures put there by the timeline and nothing else: the number stands for all of them (GROW CUBE: the walk over */
	/* 800 bricks and what is in them was 15% of a frame) */
	if ((self->_swfLook != 0) && (DisplayObjectContainer_get_numChildren((DisplayObjectContainer *)self) == self->_swfCount)) {
		return DisplayObject_sigBase((DisplayObject *)self, ((h * 0.97) + self->_swfLook));
	}
	h = DisplayObject_sigBase((DisplayObject *)self, ((h * 0.97) + (DisplayObjectContainer_get_numChildren((DisplayObjectContainer *)self) * 1.9)));
	return (DisplayObject_sigBad ? h : DisplayObjectContainer_sigChildren((DisplayObjectContainer *)self, h));
	return NAN;
}

/* SwfClip.show: what the clip shows from now on */
void MovieClip_setSwfLook(MovieClip *self, Number look, int32_t count)
{
	AS3_SELF(self);
	self->_swfLook = look;
	self->_swfCount = count;
}

/* SwfClip.draw: a clip that stays still is drawn as one picture (true: it drew itself) */
void MovieClip_setSwfDraw(MovieClip *self, Any draw)
{
	AS3_SELF(self);
	AS3_STORE_WB_ANY(self->_swfDraw, draw);
}

void MovieClip_renderTree(MovieClip *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	AS3_SELF(self);
	if (!any_is_null(self->_swfDraw) && any_to_bool(any_callv(self->_swfDraw, 3, (Any[]){any_obj(target), any_raw(m), any_raw(ct)}))) {
		return;
	}
	SUPER(DisplayObjectContainer_renderTree((DisplayObjectContainer *)self, target, m, ct));
}

/* a symbol's clip has come to another frame */
void MovieClip_entered(MovieClip *self, int32_t from)
{
	AS3_SELF(self);
	if (any_is_null(self->_swfShow) || (self->_frame == from)) {
		return;
	}
	any_callv(self->_swfShow, 1, (Any[]){any_num(self->_frame)});
	if (!any_is_null(self->_scripts) && !any_is_null(dyn_index_in(&MovieClip_class, self->_scripts, any_num(self->_frame)))) {
		List_push(AS3_NN(As3List *, MovieClip__due), dyn_index_in(&MovieClip_class, self->_scripts, any_num(self->_frame)));
	}
}

void MovieClip_runFrameScripts(void)
{
	/* Flash Player: an error a frame script does not catch ends that script only, as a listener's (EventDispatcher). */
	/* GROW CUBE's sound menu opened with the sound off: its frame 1 goes to frame 7 and then asks for a button of */
	/* frame 1 (#1009). The game ended there (a person's play, 2026-12-17) */
	while ((int64_t)(List_length(AS3_NN(As3List *, MovieClip__due))) > (int64_t)0) {
		{
			As3Try _try1;
			bool _try1_pass = false;
			as3_try_enter(&_try1);
			if (setjmp(_try1.jb) == 0) {
				any_callv(as3_as_value(List_shift(AS3_NN(As3List *, MovieClip__due)), any_class(&As3Closure_class)), 0, NULL);
				as3_try_leave();
			}
			else if (true) {
				Any err = _try1.error;
				(void)err;
				NativeError_uncaught(err);
			}
			else
				_try1_pass = true; /* no catch for this error: on to the next try, after finally */
			if (_try1_pass)
				as3_throw(_try1.error);
		}
	}
}

void MovieClip_moving(MovieClip *self)
{
	bool want = false;
	AS3_SELF(self);
	want = (self->_playing && (self->_frames > 1));
	if (want && !self->_listed) {
		List_push(AS3_NN(As3List *, MovieClip__moving), any_obj(self));
		self->_listed = true;
	} else if (!want && self->_listed) {
		if (self->_isOffStage) {
			dyn_delete(any_obj(MovieClip__offStage), any_obj(self));
			self->_isOffStage = false;
		} else {
			List_spliceDrop(AS3_NN(As3List *, MovieClip__moving), List_indexOf(AS3_NN(As3List *, MovieClip__moving), any_obj(self)), 1, NULL);
		}
		self->_listed = false;
	}
}

int32_t MovieClip_frameOf(MovieClip *self, Any frame)
{
	int32_t f = 0;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	f = 1;
	if (!(any_is_str(frame))) {
		f = AS3_INT(any_to_num(frame));
	} else if ((self->_labelNames != NULL) && (List_indexOf(AS3_NN(As3List *, self->_labelNames), frame) >= 0)) {
		f = AS3_INT(any_to_num((_t1 = self->_labelFrames, _t2 = List_indexOf(AS3_NN(As3List *, self->_labelNames), frame), List_get(_t1, _t2))));
	} else if (as3_streq(as3_num_str(AS3_INT(any_to_num(frame))), any_to_str(frame))) {
		f = AS3_INT(any_to_num(frame));
	}
	return ((f < 1) ? 1 : (((f > self->_frames) ? self->_frames : f)));
	return 0;
}

void MovieClip_play(MovieClip *self)
{
	AS3_SELF(self);
	self->_playing = true;
	MovieClip_moving((MovieClip *)self);
}

void MovieClip_stop(MovieClip *self)
{
	AS3_SELF(self);
	self->_playing = false;
	MovieClip_moving((MovieClip *)self);
}

void MovieClip_nextFrame(MovieClip *self)
{
	int32_t was = 0;
	AS3_SELF(self);
	was = self->_frame;
	if (self->_frame < self->_frames) {
		self->_frame++;
	}
	self->_playing = false;
	MovieClip_moving((MovieClip *)self);
	MovieClip_entered((MovieClip *)self, was);
}

void MovieClip_prevFrame(MovieClip *self)
{
	int32_t was = 0;
	AS3_SELF(self);
	was = self->_frame;
	if (self->_frame > 1) {
		self->_frame--;
	}
	self->_playing = false;
	MovieClip_moving((MovieClip *)self);
	MovieClip_entered((MovieClip *)self, was);
}

void MovieClip_gotoAndStop(MovieClip *self, Any frame, const char *scene)
{
	int32_t was = 0;
	AS3_SELF(self);
	was = self->_frame;
	self->_frame = MovieClip_frameOf((MovieClip *)self, frame);
	self->_playing = false;
	MovieClip_moving((MovieClip *)self);
	MovieClip_entered((MovieClip *)self, was);
}

void MovieClip_gotoAndPlay(MovieClip *self, Any frame, const char *scene)
{
	int32_t was = 0;
	AS3_SELF(self);
	was = self->_frame;
	self->_frame = MovieClip_frameOf((MovieClip *)self, frame);
	self->_playing = true;
	MovieClip_moving((MovieClip *)self);
	MovieClip_entered((MovieClip *)self, was);
}

/* once per stage frame, before ENTER_FRAME (Flash moves the playheads first). At the last frame the */
/* clip stops: its frame scripts (a transition's stop() at the end) do not run here, and looping */
/* played the frame a game waits for again: The Blocks Cometh's game screen started over every */
/* 30 frames (titleScreen/BlocksGameScreen switch state at frame 12 of the transition). */
/* a symbol's clip loops, as in Flash Player; a clip made at this frame moves from the next one on */
void MovieClip_advanceAll(void)
{
	MovieClip *mc = NULL;
	int32_t i = 0;
	Any k = ANY_NULL;
	int32_t there = 0;
	Any o = ANY_NULL;
	uint32_t _i1;
	As3List *_l1;
	uint32_t _i2;
	As3List *_l2;
	/* a clip that left the stage goes to the weak list, one that came back to the ordered one */
	if (MovieClip__offStage != NULL) {
		for (_l1 = any_keys(any_obj(MovieClip__offStage)), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
			k = List_get(_l1, _i1);
			mc = AS3_AS(any_to_inst(k), MovieClip);
			if (DisplayObject_get_stage((DisplayObject *)mc) != NULL) {
				dyn_delete(any_obj(MovieClip__offStage), any_obj(mc));
				AS3_NN(MovieClip *, mc)->_isOffStage = false;
				List_push(AS3_NN(As3List *, MovieClip__moving), any_obj(mc));
			}
		}
	}
	there = (int32_t)(List_length(AS3_NN(As3List *, MovieClip__moving)));
	for (i = 0; ((int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, MovieClip__moving)))) && (i < there); i++) {
		mc = AS3_AS(any_to_inst(List_get(MovieClip__moving, i)), MovieClip);
		if (DisplayObject_get_stage((DisplayObject *)mc) == NULL) {
			if (MovieClip__offStage == NULL) {
				MovieClip__offStage = Dict_newWeak(true);
			}
			Dict_set(MovieClip__offStage, any_obj(mc), any_bool(true));
			AS3_NN(MovieClip *, mc)->_isOffStage = true;
			List_spliceDrop(AS3_NN(As3List *, MovieClip__moving), i, 1, NULL);
			i--;
			there--;
			continue;
		}
		if (!(MovieClip_advance((MovieClip *)mc))) {
			List_spliceDrop(AS3_NN(As3List *, MovieClip__moving), i, 1, NULL);
			i--;
			there--;
		}
	}
	if (MovieClip__offStage != NULL) {
		for (_l2 = any_keys(any_obj(MovieClip__offStage)), _i2 = 0; _l2 != NULL && _i2 < _l2->length; _i2++) {
			o = List_get(_l2, _i2);
			mc = AS3_AS(any_to_inst(o), MovieClip);
			if (AS3_NN(MovieClip *, mc)->_isOffStage && !(MovieClip_advance((MovieClip *)mc))) {
				dyn_delete(any_obj(MovieClip__offStage), any_obj(mc));
			}
		}
	}
}

/* one frame on; false when the clip stopped at its last frame (then it is no longer listed) */
bool MovieClip_advance(MovieClip *self)
{
	int32_t was = 0;
	AS3_SELF(self);
	if (!any_is_null(self->_swfShow)) {
		was = self->_frame;
		self->_frame = AS3_INT(((was < self->_frames) ? (Number)(((int64_t)was + 1)) : 1));
		MovieClip_entered((MovieClip *)self, was);
		return true;
	}
	if (self->_frame < self->_frames) {
		self->_frame++;
	}
	if (self->_frame >= self->_frames) {
		self->_playing = false;
		self->_listed = false;
		self->_isOffStage = false;
		return false;
	}
	return true;
	return false;
}

/* a frame script (the timeline code of a compiled SWF). A clip of a SWF symbol keeps one per frame and runs it when */
/* the playhead enters that frame; one for the frame it is on runs with the next frame scripts (runFrameScripts). */
/* A code-made clip has one frame: only a frame 0 script counts, and it runs once after the current frame, */
/* whether the clip plays or not; each call adds it again (audit YM4) */
void MovieClip_addFrameScript(MovieClip *self, As3List *args)
{
	int32_t i = 0;
	Any _t1;
	int64_t _t2;
	Any _t3;
	AS3_SELF(self);
	for (i = 0; (int64_t)((int64_t)i + 1) < (int64_t)(List_length(AS3_NN(As3List *, args))); i += 2) {
		if (!any_is_null(self->_swfShow)) {
			if (any_is_null(self->_scripts)) {
				AS3_STORE_WB_ANY(self->_scripts, any_obj(Dict_new()));
			}
			_t1 = self->_scripts, _t2 = ((int64_t)(AS3_INT(any_to_num(List_get(args, i)))) + 1), _t3 = List_getN(args, (Number)(((int64_t)i + 1))), dyn_index_set_in(&MovieClip_class, _t1, any_num(_t2), _t3);
			if ((((int64_t)(AS3_INT(any_to_num(List_get(args, i)))) + 1) == self->_frame) && as3_is(any_to_inst(List_getN(args, (Number)(((int64_t)i + 1)))), &As3Closure_class)) {
				List_push(AS3_NN(As3List *, MovieClip__due), List_getN(args, (Number)(((int64_t)i + 1))));
			}
		} else if ((AS3_INT(any_to_num(List_get(args, i))) == 0) && as3_is(any_to_inst(List_getN(args, (Number)(((int64_t)i + 1)))), &As3Closure_class)) {
			(TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(as3_as_value(List_getN(args, (Number)(((int64_t)i + 1))), any_class(&As3Closure_class)), 0, List_new(), false);
		}
	}
}

/* the label of the playhead's frame, or of the last labelled frame before it */
const char *MovieClip_get_currentLabel(MovieClip *self)
{
	const char *out = NULL;
	int32_t best = 0;
	int32_t i = 0;
	AS3_SELF(self);
	out = NULL;
	best = 0;
	for (i = 0; (self->_labelNames != NULL) && ((int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->_labelNames)))); i++) {
		if ((any_to_num(List_get(self->_labelFrames, i)) <= self->_frame) && (any_to_num(List_get(self->_labelFrames, i)) >= best)) {
			best = AS3_INT(any_to_num(List_get(self->_labelFrames, i)));
			out = any_coerce_str(List_get(self->_labelNames, i));
		}
	}
	return out;
	return NULL;
}

const char *MovieClip_get_currentFrameLabel(MovieClip *self)
{
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	if ((self->_labelNames == NULL) || (List_indexOf(AS3_NN(As3List *, self->_labelFrames), any_num(self->_frame)) < 0)) {
		return NULL;
	}
	return any_coerce_str((_t1 = self->_labelNames, _t2 = List_indexOf(AS3_NN(As3List *, self->_labelFrames), any_num(self->_frame)), List_get(_t1, _t2)));
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void MovieClip_fields(MovieClip *self)
{
	self->enabled = true;
	self->_playing = true;
	self->_frame = 1;
	self->_frames = 1;
	self->_listed = false;
	self->_isOffStage = false;
	self->_swfShow = ANY_NULL;
	self->_swfDraw = ANY_NULL;
	self->_swfQuiet = false;
	self->_swfLook = 0;
	self->_swfCount = 0;
	self->_scripts = ANY_NULL;
	self->currentScene = ANY_NULL;
	AS3_STORE_FIELD(As3List *, self, self->scenes, List_new());
	self->trackAsMenu = false;
}

bool MovieClip_inited;
void MovieClip_static_init(void)
{
	if (MovieClip_inited)
		return;
	MovieClip_inited = true;
	Sprite_static_init();
	MovieClip__moving = List_new();
	MovieClip__due = List_new();
}
