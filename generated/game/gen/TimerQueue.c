/* flash/utils/TimerQueue.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */

As3List *TimerQueue__entries;
uint32_t TimerQueue__nextId = 1;

const As3Class TimerQueue_class = {
	"TimerQueue", NULL, (void *(*)(void))TimerQueue_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

TimerQueue *TimerQueue_new(void)
{
	if (!TimerQueue_inited)
		TimerQueue_static_init();
	TimerQueue *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TimerQueue_class;
	TimerQueue_fields((TimerQueue *)self);
	TimerQueue_ctor(self);
	return self;
}

void TimerQueue_ctor(TimerQueue *self)
{
}

uint32_t TimerQueue_add(Any fn, Number delay, As3List *args, bool repeats)
{
	uint32_t id = 0;
	int32_t _t1;
	Any _t2;
	Any _t3;
	Any _t4;
	Any _t5;
	Any _t6;
	id = TimerQueue__nextId++;
	/* NaN or Infinity as 0: getTimer() + NaN never came, and the entry stayed for ever (audit NK9) */
	if (!(isfinite((Number)delay))) {
		delay = 0;
	}
	List_push(AS3_NN(As3List *, TimerQueue__entries), any_obj((_t2 = any_num(id), _t3 = fn, _t4 = any_obj(args), _t5 = any_num(delay), _t6 = any_num((_t1 = as3_getTimer(), (_t1 + Math_max(delay, 1)))), LIST(_t2, _t3, _t4, _t5, _t6, any_bool(repeats)))));
	return id;
	return 0;
}

void TimerQueue_remove(uint32_t id)
{
	int32_t i = 0;
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, TimerQueue__entries))); i++) {
		if (any_eq(dyn_index_in(&TimerQueue_class, List_get(TimerQueue__entries, i), any_num(0)), any_num(id))) {
			List_spliceDrop(AS3_NN(As3List *, TimerQueue__entries), i, 1, NULL);
			return;
		}
	}
}

void TimerQueue_tick(void)
{
	int32_t now = 0;
	As3List *due = NULL;
	int32_t i = 0;
	As3List *e = NULL;
	As3List *_t1;
	Any _t2;
	As3List *_t3;
	int32_t _t4;
	Number _t5;
	if ((int64_t)(List_length(AS3_NN(As3List *, TimerQueue__entries))) == (int64_t)0) {
		return;
	}
	/* no Array every frame for nothing (Snailiad: 16 500 of 16 580 ticks, audit 2026-11-26) */
	now = as3_getTimer();
	due = NULL;
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, TimerQueue__entries))); i++) {
		if (any_to_num(dyn_index_in(&TimerQueue_class, List_get(TimerQueue__entries, i), any_num(4))) <= now) {
			due = List_new();
			break;
		}
	}
	if (due == NULL) {
		return;
	}
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, TimerQueue__entries))); i++) {
		if (any_to_num(dyn_index_in(&TimerQueue_class, List_get(TimerQueue__entries, i), any_num(4))) <= now) {
			List_push(AS3_NN(As3List *, due), List_get(TimerQueue__entries, i));
		}
	}
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, due))); i++) {
		e = ((As3List *)List_getObj(due, i));
		if (List_indexOf(AS3_NN(As3List *, TimerQueue__entries), any_obj(e)) < 0) {
			continue;
		}
		/* removed by an earlier one */
		if (any_to_bool(List_get(e, 5))) {
			/* the next time from the last one's time, not from now: each frame's lateness was added */
			/* to every interval (50 x 100 ms took 5250 ms at 35 ms frames: audit OT-05, 2026-11-25). */
			/* More than one interval behind: from now (one run per tick, as Flash) */
			_t1 = e, _t2 = any_add(List_get(e, 4), any_num(Math_max(any_to_num(List_get(e, 3)), 1))), List_set(_t1, 4, _t2);
			if (any_to_num(List_get(e, 4)) <= now) {
				_t3 = e, _t5 = (_t4 = now, (_t4 + Math_max(any_to_num(List_get(e, 3)), 1))), List_set(_t3, 4, any_num(_t5));
			}
		} else {
			TimerQueue_remove(AS3_UINT(any_to_num(List_get(e, 0))));
		}
		dyn_callv_site(&_dx1, &TimerQueue_class, (as3_as_value(List_get(e, 1), any_class(&As3Closure_class))), "apply", 2, (Any[]){any_obj(NULL), List_get(e, 2)});
	}
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TimerQueue_fields(TimerQueue *self)
{
}

bool TimerQueue_inited;
void TimerQueue_static_init(void)
{
	if (TimerQueue_inited)
		return;
	TimerQueue_inited = true;
	TimerQueue__entries = List_new();
}
