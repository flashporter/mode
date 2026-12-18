/* flash/events/EventDispatcher.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

Any EventDispatcher__typeCounts = {.tag = ANY_T_NULL};

static const GameVT EventDispatcher_gvt = {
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
static const As3GcRef EventDispatcher_gcRefs[] = {
	{(uint16_t)offsetof(EventDispatcher, _listeners), 1},
	{(uint16_t)offsetof(EventDispatcher, _dispatchTarget), 1},
};
const As3Class EventDispatcher_class = {
	"EventDispatcher", NULL, NULL,
	.gvt = &EventDispatcher_gvt,
	.gcRefs = EventDispatcher_gcRefs,
	.gcRefCount = 2,
};

EventDispatcher *EventDispatcher_new(void *target)
{
	if (!EventDispatcher_inited)
		EventDispatcher_static_init();
	EventDispatcher *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &EventDispatcher_class;
	EventDispatcher_fields((EventDispatcher *)self);
	EventDispatcher_ctor(self, target);
	return self;
}

bool EventDispatcher_hasAnyListener(const char *type)
{
	return (AS3_INT(any_to_num(dyn_index_in(&EventDispatcher_class, EventDispatcher__typeCounts, any_str(type)))) > 0);
	return false;
}

void EventDispatcher_ctor(EventDispatcher *self, void *target)
{
	AS3_STORE_WB_ANY(self->_dispatchTarget, any_obj(target));
}

void EventDispatcher_addEventListener(EventDispatcher *self, const char *type, Any listener, bool useCapture, int32_t priority, bool useWeakReference)
{
	As3List *list = NULL;
	int32_t i = 0;
	ListenerEntry *e = NULL;
	int32_t at = 0;
	Any weak = ANY_UNDEF;
	Any _t1;
	const char *_t2;
	int64_t _t3;
	AS3_SELF(self);
	/* Flash Player: a null listener is an error, nothing is added (it was added and failed later) */
	if (any_is_null(listener)) {
		as3_throw(any_obj(TypeError_new("Error #2007: Parameter listener must be non-null.", 2007)));
	}
	if (any_is_null(self->_listeners)) {
		AS3_STORE_WB_ANY(self->_listeners, any_obj(Dict_new()));
	}
	list = ((As3List *)any_to_obj(dyn_index_in(&EventDispatcher_class, self->_listeners, any_str(type))));
	if (list == NULL) {
		list = List_new();
		dyn_index_set_in(&EventDispatcher_class, self->_listeners, any_str(type), any_obj(list));
	}
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, list))); i++) {
		e = AS3_ITEM_TO(ListenerEntry *, List_get(list, i), List_getObj(list, i), &ListenerEntry_class);
		if (ListenerEntry_matches((ListenerEntry *)e, listener) && (AS3_NN(ListenerEntry *, e)->useCapture == useCapture)) {
			return;
		}
	}
	at = (int32_t)(List_length(AS3_NN(As3List *, list)));
	while ((at > 0) && (AS3_NN(ListenerEntry *, (AS3_AS(any_to_inst(List_getN(list, (Number)(((int64_t)at - 1)))), ListenerEntry)))->priority < priority)) {
		at--;
	}
	/* useWeakReference: the listener's object is not kept alive by this list (a method closure; */
	/* a function expression stays strong, as nothing else may hold it) */
	weak = ((useWeakReference || V_EventDispatcher_holdsMethodsWeakly(self)) ? NativeWeak_hold(listener) : any_obj(NULL));
	List_spliceDrop(AS3_NN(As3List *, list), at, 0, LIST(any_obj(ListenerEntry_new(listener, useCapture, priority, weak))));
	_t1 = EventDispatcher__typeCounts, _t2 = type, _t3 = ((int64_t)(AS3_INT(any_to_num(dyn_index_in(&EventDispatcher_class, EventDispatcher__typeCounts, any_str(type))))) + 1), dyn_index_set_in(&EventDispatcher_class, _t1, any_str(_t2), any_num(_t3));
}

/* ADAPTATION: the Stage keeps its METHOD listeners' objects weakly (Stage.as). Flixel 1's FlxButton */
/* adds stage.addEventListener(MOUSE_UP, onMouseUp) and never removes it: every finished game state */
/* stayed alive through its buttons' callbacks, with all its sprites (Canabalt: +4.6 MB every 1000 */
/* frames, OUT OF MEMORY after a few minutes on the 3DS; Flash had the memory to spare). An object */
/* only the Stage's list holds is gone in Flash's terms too; its listener could only act on a dead state. */
bool EventDispatcher_holdsMethodsWeakly(EventDispatcher *self)
{
	AS3_SELF(self);
	return false;
	return false;
}

void EventDispatcher_removeEventListener(EventDispatcher *self, const char *type, Any listener, bool useCapture)
{
	As3List *list = NULL;
	int32_t i = 0;
	ListenerEntry *e = NULL;
	int32_t cnt = 0;
	AS3_SELF(self);
	if (any_is_null(self->_listeners)) {
		return;
	}
	list = ((As3List *)any_to_obj(dyn_index_in(&EventDispatcher_class, self->_listeners, any_str(type))));
	if (list == NULL) {
		return;
	}
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, list))); i++) {
		e = AS3_ITEM_TO(ListenerEntry *, List_get(list, i), List_getObj(list, i), &ListenerEntry_class);
		if (ListenerEntry_matches((ListenerEntry *)e, listener) && (AS3_NN(ListenerEntry *, e)->useCapture == useCapture)) {
			List_spliceDrop(AS3_NN(As3List *, list), i, 1, NULL);
			cnt = (int32_t)(uint32_t)(((int64_t)(AS3_INT(any_to_num(dyn_index_in(&EventDispatcher_class, EventDispatcher__typeCounts, any_str(type))))) - 1));
			dyn_index_set_in(&EventDispatcher_class, EventDispatcher__typeCounts, any_str(type), any_num(((cnt > 0) ? cnt : 0)));
			return;
		}
	}
}

/* the object above this one for capture and bubbling (DisplayObject: its parent) */
EventDispatcher *EventDispatcher_eventParent(EventDispatcher *self)
{
	AS3_SELF(self);
	return NULL;
	return NULL;
}

/* calls this object's listeners of one phase (capture = the useCapture ones) */
void EventDispatcher_fireListeners(EventDispatcher *self, Event *volatile event, bool volatile capture)
{
	As3List *volatile list = NULL;
	As3List *volatile now = NULL;
	int32_t volatile i = 0;
	ListenerEntry *volatile e = NULL;
	Any volatile f = ANY_NULL;
	int32_t volatile gone = 0;
	AS3_SELF(self);
	if (any_is_null(self->_listeners)) {
		return;
	}
	list = ((As3List *)any_to_obj(dyn_index_in(&EventDispatcher_class, self->_listeners, any_str(AS3_NN(Event *, event)->type))));
	if ((list == NULL) || ((int64_t)(List_length(AS3_NN(As3List *, list))) == (int64_t)0)) {
		return;
	}
	AS3_STORE_WB_ANY(AS3_NN(Event *, event)->currentTarget, (!any_is_null(self->_dispatchTarget) ? self->_dispatchTarget : any_obj(self)));
	if ((int64_t)(List_length(AS3_NN(As3List *, list))) == (int64_t)1) {
		/* one listener: no copy of the list is needed for "the list as it was" (a copy for every */
		/* event was 3.9 MB in Snailiad's play, nearly all of an empty or a one-item list, audit 2026-11-26) */
		EventDispatcher_fireOne((EventDispatcher *)self, list, AS3_ITEM_TO(ListenerEntry *, List_get(list, 0), List_getObj(list, 0), &ListenerEntry_class), event, capture);
		return;
	}
	now = List_slice(AS3_NN(As3List *, list), 0, 16777215);
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, now))); i++) {
		e = AS3_ITEM_TO(ListenerEntry *, List_get(now, i), List_getObj(now, i), &ListenerEntry_class);
		if (AS3_NN(ListenerEntry *, e)->useCapture != capture) {
			continue;
		}
		f = ListenerEntry_fn((ListenerEntry *)e);
		if (any_is_null(f)) {
			/* a weak listener whose object was collected */
			gone = List_indexOf(AS3_NN(As3List *, list), any_obj(e));
			if (gone >= 0) {
				List_spliceDrop(AS3_NN(As3List *, list), gone, 1, NULL);
			}
			continue;
		}
		/* Flash Player: an error a listener does not catch ends that listener only; the event goes on */
		/* to the next listeners and the program to its next frame (a null member read, TypeError #1009, */
		/* is the usual one: Anodyne updating an object it destroyed) */
		{
			As3Try _try1;
			bool _try1_pass = false;
			as3_try_enter(&_try1);
			if (setjmp(_try1.jb) == 0) {
				any_callv(f, 1, (Any[]){any_obj(event)});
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
		if (AS3_NN(Event *, event)->immediateStopped) {
			return;
		}
	}
}

/* fireListeners with a list of one: the same steps */
void EventDispatcher_fireOne(EventDispatcher *self, As3List *volatile list, ListenerEntry *volatile e, Event *volatile event, bool volatile capture)
{
	Any volatile f = ANY_NULL;
	int32_t volatile gone = 0;
	AS3_SELF(self);
	if (AS3_NN(ListenerEntry *, e)->useCapture != capture) {
		return;
	}
	f = ListenerEntry_fn((ListenerEntry *)e);
	if (any_is_null(f)) {
		gone = List_indexOf(AS3_NN(As3List *, list), any_obj(e));
		if (gone >= 0) {
			List_spliceDrop(AS3_NN(As3List *, list), gone, 1, NULL);
		}
		return;
	}
	{
		As3Try _try1;
		bool _try1_pass = false;
		as3_try_enter(&_try1);
		if (setjmp(_try1.jb) == 0) {
			any_callv(f, 1, (Any[]){any_obj(event)});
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

bool EventDispatcher_dispatchEvent(EventDispatcher *self, Event *event)
{
	As3List *path = NULL;
	EventDispatcher *p = NULL;
	int32_t i = 0;
	Number _t1;
	AS3_SELF(self);
	if (event == NULL) {
		/* Flash's error (it was #1009 from event.target: audit, T_AuditLib) */
		as3_throw(any_obj(TypeError_new("Error #2007: Parameter event must be non-null.", 2007)));
	}
	if (!any_is_null(AS3_NN(Event *, event)->target)) {
		event = V_Event_clone(event);
	}
	AS3_STORE_WB_ANY(AS3_NN(Event *, event)->target, (!any_is_null(self->_dispatchTarget) ? self->_dispatchTarget : any_obj(self)));
	path = List_new();
	for (p = V_EventDispatcher_eventParent(self); p != NULL; p = V_EventDispatcher_eventParent(p)) {
		List_push(AS3_NN(As3List *, path), any_obj(p));
	}
	AS3_NN(Event *, event)->eventPhase = EventPhase_CAPTURING_PHASE;
	for (_t1 = ((int64_t)(List_length(AS3_NN(As3List *, path))) - 1), i = AS3_INT(_t1), _t1; (i >= 0) && !(AS3_NN(Event *, event)->propagationStopped); i--) {
		EventDispatcher_fireListeners((EventDispatcher *)(AS3_AS(any_to_inst(List_get(path, i)), EventDispatcher)), event, true);
	}
	if (!(AS3_NN(Event *, event)->propagationStopped)) {
		AS3_NN(Event *, event)->eventPhase = EventPhase_AT_TARGET;
		EventDispatcher_fireListeners((EventDispatcher *)self, event, false);
	}
	if (AS3_NN(Event *, event)->bubbles) {
		AS3_NN(Event *, event)->eventPhase = EventPhase_BUBBLING_PHASE;
		for (i = 0; ((int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, path)))) && !(AS3_NN(Event *, event)->propagationStopped); i++) {
			EventDispatcher_fireListeners((EventDispatcher *)(AS3_AS(any_to_inst(List_get(path, i)), EventDispatcher)), event, false);
		}
	}
	AS3_STORE_WB_ANY(AS3_NN(Event *, event)->currentTarget, any_obj(NULL));
	AS3_NN(Event *, event)->eventPhase = 0;
	return !(Event_isDefaultPrevented((Event *)event));
	return false;
}

bool EventDispatcher_hasEventListener(EventDispatcher *self, const char *type)
{
	As3List *list = NULL;
	AS3_SELF(self);
	if (any_is_null(self->_listeners)) {
		return false;
	}
	list = ((As3List *)any_to_obj(dyn_index_in(&EventDispatcher_class, self->_listeners, any_str(type))));
	return ((list != NULL) && ((int64_t)(List_length(AS3_NN(As3List *, list))) > (int64_t)0));
	return false;
}

/* was a listener ever added to it */
bool EventDispatcher_hasListeners(EventDispatcher *self)
{
	AS3_SELF(self);
	return !any_is_null(self->_listeners);
	return false;
}

bool EventDispatcher_hasStrongListener(EventDispatcher *self, const char *type)
{
	As3List *list = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	if (any_is_null(self->_listeners)) {
		return false;
	}
	list = ((As3List *)any_to_obj(dyn_index_in(&EventDispatcher_class, self->_listeners, any_str(type))));
	if (list == NULL) {
		return false;
	}
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, list))); i++) {
		if (any_is_null(AS3_NN(ListenerEntry *, (AS3_AS(any_to_inst(List_get(list, i)), ListenerEntry)))->weak)) {
			return true;
		}
	}
	return false;
	return false;
}

bool EventDispatcher_willTrigger(EventDispatcher *self, const char *type)
{
	EventDispatcher *d = NULL;
	AS3_SELF(self);
	for (d = self; d != NULL; d = V_EventDispatcher_eventParent(d)) {
		if (EventDispatcher_hasEventListener((EventDispatcher *)d, type)) {
			return true;
		}
	}
	return false;
	return false;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void EventDispatcher_fields(EventDispatcher *self)
{
	AS3_STORE_WB_ANY(self->_listeners, any_obj(NULL));
	self->_dispatchTarget = ANY_NULL;
}

bool EventDispatcher_inited;
void EventDispatcher_static_init(void)
{
	if (EventDispatcher_inited)
		return;
	EventDispatcher_inited = true;
	EventDispatcher__typeCounts = any_obj(Dict_new());
}
