/* flash/display/MovieClip.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

As3List *MovieClip__moving;

static const GameVT MovieClip_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
const As3Class MovieClip_class = {
	"MovieClip", &Sprite_class, (void *(*)(void))MovieClip_new,
	.gvt = &MovieClip_gvt,
};

MovieClip *MovieClip_new(void)
{
	if (!MovieClip_inited)
		MovieClip_static_init();
	MovieClip *self = as3_alloc_obj(sizeof *self);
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

void MovieClip_moving(MovieClip *self)
{
	bool want = false;
	AS3_SELF(self);
	want = (self->_playing && (self->_frames > 1));
	if (want && !self->_listed) {
		List_push(AS3_NN(As3List *, MovieClip__moving), any_obj(self));
		self->_listed = true;
	} else if (!want && self->_listed) {
		List_spliceDrop(AS3_NN(As3List *, MovieClip__moving), List_indexOf(AS3_NN(As3List *, MovieClip__moving), any_obj(self)), 1, NULL);
		self->_listed = false;
	}
}

int32_t MovieClip_frameOf(MovieClip *self, Any frame)
{
	int32_t f = 0;
	AS3_SELF(self);
	f = (any_is_str(frame) ? 1 : AS3_INT(any_to_num(frame)));
	/* a label: no labels without the timeline */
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
	AS3_SELF(self);
	if (self->_frame < self->_frames) {
		self->_frame++;
	}
	self->_playing = false;
	MovieClip_moving((MovieClip *)self);
}

void MovieClip_prevFrame(MovieClip *self)
{
	AS3_SELF(self);
	if (self->_frame > 1) {
		self->_frame--;
	}
	self->_playing = false;
	MovieClip_moving((MovieClip *)self);
}

void MovieClip_gotoAndStop(MovieClip *self, Any frame, const char *scene)
{
	AS3_SELF(self);
	self->_frame = MovieClip_frameOf((MovieClip *)self, frame);
	self->_playing = false;
	MovieClip_moving((MovieClip *)self);
}

void MovieClip_gotoAndPlay(MovieClip *self, Any frame, const char *scene)
{
	AS3_SELF(self);
	self->_frame = MovieClip_frameOf((MovieClip *)self, frame);
	self->_playing = true;
	MovieClip_moving((MovieClip *)self);
}

/* once per stage frame, before ENTER_FRAME (Flash moves the playheads first). At the last frame the */
/* clip stops: its frame scripts (a transition's stop() at the end) do not run here, and looping */
/* played the frame a game waits for again: The Blocks Cometh's game screen started over every */
/* 30 frames (titleScreen/BlocksGameScreen switch state at frame 12 of the transition). */
void MovieClip_advanceAll(void)
{
	int32_t i = 0;
	MovieClip *mc = NULL;
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, MovieClip__moving)->length); i++) {
		mc = AS3_AS(any_to_inst(List_get(MovieClip__moving, i)), MovieClip);
		if (AS3_NN(MovieClip *, mc)->_frame < AS3_NN(MovieClip *, mc)->_frames) {
			AS3_NN(MovieClip *, mc)->_frame++;
		}
		if (AS3_NN(MovieClip *, mc)->_frame >= AS3_NN(MovieClip *, mc)->_frames) {
			AS3_NN(MovieClip *, mc)->_playing = false;
			AS3_NN(MovieClip *, mc)->_listed = false;
			List_spliceDrop(AS3_NN(As3List *, MovieClip__moving), i, 1, NULL);
			i--;
		}
	}
}

/* a frame script (the timeline code of a compiled SWF): the one frame there is runs it once, */
/* when the clip enters it (the next frame) */
void MovieClip_addFrameScript(MovieClip *self, As3List *args)
{
	int32_t i = 0;
	AS3_SELF(self);
	for (i = 0; (int64_t)((int64_t)i + 1) < (int64_t)(AS3_NN(As3List *, args)->length); i += 2) {
		if ((AS3_INT(any_to_num(List_get(args, i))) == 0) && as3_is(any_to_inst(List_get(args, (int32_t)(uint32_t)(((int64_t)i + 1)))), &As3Closure_class)) {
			(TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(List_get(args, (int32_t)(uint32_t)(((int64_t)i + 1))), 0, List_new(), false);
		}
	}
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void MovieClip_fields(MovieClip *self)
{
	self->enabled = true;
	self->_playing = true;
	self->_frame = 1;
	self->_frames = 1;
	self->_listed = false;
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
}
