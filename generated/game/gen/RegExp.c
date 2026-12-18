/* RegExp.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */

typedef struct RegExp_matchSeq_env RegExp_matchSeq_env;
struct RegExp_matchSeq_env {
	void *up;
	RegExp *self;
	As3List *seq;
	int32_t i;
	Any next;
	RegExp *self_;
};
static int32_t RegExp_fn1(RegExp_matchSeq_env *_penv, int32_t p);
static Any RegExp_fn1_thunk(void *_penv, int argc, const Any *argv);
static int32_t RegExp_fn2(RegExp_matchSeq_env *_penv, int32_t p);
static Any RegExp_fn2_thunk(void *_penv, int argc, const Any *argv);
typedef struct RegExp_matchGroup_env RegExp_matchGroup_env;
struct RegExp_matchGroup_env {
	void *up;
	RegExp *self;
	int32_t pos;
	Any next;
	int32_t capture;
	RegExp *self_;
};
static int32_t RegExp_fn3(RegExp_matchGroup_env *_penv, int32_t p);
static Any RegExp_fn3_thunk(void *_penv, int argc, const Any *argv);
static int32_t RegExp_fn4(RegExp_matchGroup_env *_penv, int32_t p);
static Any RegExp_fn4_thunk(void *_penv, int argc, const Any *argv);
typedef struct RegExp_matchRepeat_env RegExp_matchRepeat_env;
struct RegExp_matchRepeat_env {
	void *up;
	RegExp *self;
	As3List *node;
	int32_t count;
	int32_t pos;
	Any next;
	RegExp *self_;
	As3List *mine;
};
typedef struct RegExp_fn5_env RegExp_fn5_env;
struct RegExp_fn5_env {
	RegExp_matchRepeat_env *up;
	RegExp *self;
};
static int32_t RegExp_fn6(RegExp_fn5_env *_penv, int32_t p);
static Any RegExp_fn6_thunk(void *_penv, int argc, const Any *argv);
static int32_t RegExp_fn5(RegExp_matchRepeat_env *_penv);
static Any RegExp_fn5_thunk(void *_penv, int argc, const Any *argv);
static int32_t RegExp_fn7(RegExp_matchRepeat_env *_penv, int32_t p);
static Any RegExp_fn7_thunk(void *_penv, int argc, const Any *argv);
typedef struct RegExp_run_env RegExp_run_env;
struct RegExp_run_env {
	void *up;
	RegExp *self;
};
static int32_t RegExp_fn8(RegExp_run_env *_penv, int32_t p);
static Any RegExp_fn8_thunk(void *_penv, int argc, const Any *argv);

static const As3GcRef RegExp_gcRefs[] = {
	{(uint16_t)offsetof(RegExp, _dyn), 0},
	{(uint16_t)offsetof(RegExp, source), 0},
	{(uint16_t)offsetof(RegExp, _tree), 0},
	{(uint16_t)offsetof(RegExp, _s), 0},
	{(uint16_t)offsetof(RegExp, _caps), 0},
};
const As3Class RegExp_class = {
	"RegExp", NULL, NULL,
	.gcRefs = RegExp_gcRefs,
	.gcRefCount = 5,
};

RegExp *RegExp_new(Any re, Any flags)
{
	RegExp *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &RegExp_class;
	RegExp_fields((RegExp *)self);
	RegExp_ctor(self, re, flags);
	return self;
}

/* Flash (Ruffle's regexp_constr test): new RegExp() has the source "" (toString "//"); flags given when one */
/* RegExp is made from another, even "", are a TypeError #1100 (T_RegExpCtor) */
void RegExp_ctor(RegExp *self, Any re, Any flags)
{
	RegExp *r = NULL;
	const char *_t1;
	const char *_t2;
	if (as3_is(any_to_inst(re), &RegExp_class)) {
		r = AS3_AS(any_to_inst(re), RegExp);
		if (!any_strict_eq(flags, ANY_UNDEF)) {
			as3_throw(any_obj(TypeError_new("Error #1100: Cannot supply flags when constructing one RegExp from another.", 1100)));
		}
		_t1 = AS3_NN(RegExp *, r)->source, RegExp_init((RegExp *)self, _t1, RegExp_flagText((RegExp *)r));
	} else {
		_t2 = (any_strict_eq(re, ANY_UNDEF) ? "" : any_String(re)), RegExp_init((RegExp *)self, _t2, ((any_strict_eq(flags, ANY_UNDEF) || any_strict_eq(flags, any_obj(NULL))) ? "" : any_String(flags)));
	}
}

const char *RegExp_flagText(RegExp *self)
{
	AS3_SELF(self);
	return AS3_CAT(((self->global ? "g" : "")), ((self->ignoreCase ? "i" : "")), ((self->multiline ? "m" : "")), ((self->dotall ? "s" : "")), ((self->extended ? "x" : "")));
	return NULL;
}

void RegExp_init(RegExp *self, const char *pattern, const char *flags)
{
	RegExpParser *parser = NULL;
	AS3_SELF(self);
	AS3_STORE_FIELD(const char *, self, self->source, pattern);
	self->global = (as3_str_indexOf(AS3_NN(const char *, flags), "g", 0) >= 0);
	self->ignoreCase = (as3_str_indexOf(AS3_NN(const char *, flags), "i", 0) >= 0);
	self->multiline = (as3_str_indexOf(AS3_NN(const char *, flags), "m", 0) >= 0);
	self->dotall = (as3_str_indexOf(AS3_NN(const char *, flags), "s", 0) >= 0);
	self->extended = (as3_str_indexOf(AS3_NN(const char *, flags), "x", 0) >= 0);
	parser = RegExpParser_new(pattern, self->extended);
	AS3_STORE_FIELD(As3List *, self, self->_tree, AS3_NN(RegExpParser *, parser)->tree);
	self->_groups = AS3_NN(RegExpParser *, parser)->groups;
}

const char *RegExp_toString(RegExp *self)
{
	AS3_SELF(self);
	return AS3_CAT("/", self->source, "/", RegExp_flagText((RegExp *)self));
	return NULL;
}

/* ---- matcher ------------------------------------------------------------------------------ */
bool RegExp_inClass(RegExp *self, As3List *node, int32_t c)
{
	As3List *r = NULL;
	bool hit = false;
	int32_t i = 0;
	int32_t f = 0;
	int32_t u = 0;
	int32_t lo = 0;
	int32_t hi = 0;
	bool whole = false;
	AS3_SELF(self);
	r = ((As3List *)List_getObj(node, 1));
	hit = false;
	for (i = 0; ((int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, r)))) && !hit; i += 2) {
		if ((c >= any_to_num(List_get(r, i))) && (c <= any_to_num(List_getN(r, (Number)(((int64_t)i + 1)))))) {
			hit = true;
		} else if (self->ignoreCase) {
			f = ((UnicodeFold_inited ? (void)0 : UnicodeFold_static_init()), UnicodeFold_fold(c));
			/* the upper form of c too: a class written with capitals ([É]) and c lower case */
			u = AS3_INT((((c >= 97) && (c <= 122)) ? (Number)(((int64_t)c - 32)) : (((((c >= 224) && (c <= 254)) && (c != 247)) ? (Number)(((int64_t)c - 32)) : c))));
			/* and the range's own folded ends (Latin Extended-A: [Ā] takes ā), only when the range */
			/* folds as a whole (the same width): [@-Z] folds to 64..122, which would take [ \ ] ^ _ ` */
			lo = ((UnicodeFold_inited ? (void)0 : UnicodeFold_static_init()), UnicodeFold_fold(AS3_INT(any_to_num(List_get(r, i)))));
			hi = ((UnicodeFold_inited ? (void)0 : UnicodeFold_static_init()), UnicodeFold_fold(AS3_INT(any_to_num(List_getN(r, (Number)(((int64_t)i + 1)))))));
			whole = (((int64_t)hi - lo) == (any_to_num(List_getN(r, (Number)(((int64_t)i + 1)))) - any_to_num(List_get(r, i))));
			if (((((f >= any_to_num(List_get(r, i))) && (f <= any_to_num(List_getN(r, (Number)(((int64_t)i + 1))))))) || (((u >= any_to_num(List_get(r, i))) && (u <= any_to_num(List_getN(r, (Number)(((int64_t)i + 1)))))))) || (((whole && (f >= lo)) && (f <= hi)))) {
				hit = true;
			}
		}
	}
	return !any_eq(any_bool(hit), List_get(node, 2));
	return false;
}

bool RegExp_isWord(RegExp *self, int32_t i)
{
	int32_t c = 0;
	AS3_SELF(self);
	if ((i < 0) || (i >= as3_strlen(AS3_NN(const char *, self->_s)))) {
		return false;
	}
	c = AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, self->_s), i));
	return ((((((c >= 48) && (c <= 57))) || (((c >= 65) && (c <= 90)))) || (((c >= 97) && (c <= 122)))) || (c == 95));
	return false;
}

bool RegExp_isLineEnd(RegExp *self, int32_t c)
{
	AS3_SELF(self);
	return ((((c == 10) || (c == 13)) || (c == 0x2028)) || (c == 0x2029));
	return false;
}

/* does node match one step at pos? the end position, or -1 (single-width nodes only) */
int32_t RegExp_single(RegExp *self, As3List *node, int32_t pos)
{
	int32_t k = 0;
	int32_t c = 0;
	int32_t _t1;
	As3List *_t2;
	AS3_SELF(self);
	k = AS3_INT(any_to_num(List_get(node, 0)));
	if (k == 1) {
		if (pos >= as3_strlen(AS3_NN(const char *, self->_s))) {
			return (-1);
		}
		c = AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, self->_s), pos));
		return AS3_INT((((any_eq(any_num(c), List_get(node, 1)) || ((self->ignoreCase && (_t1 = ((UnicodeFold_inited ? (void)0 : UnicodeFold_static_init()), UnicodeFold_fold(c)), (_t1 == ((UnicodeFold_inited ? (void)0 : UnicodeFold_static_init()), UnicodeFold_fold(AS3_INT(any_to_num(List_get(node, 1))))))))))) ? (Number)(((int64_t)pos + 1)) : (-1)));
	}
	if (k == 2) {
		return AS3_INT(((((pos < as3_strlen(AS3_NN(const char *, self->_s))) && ((self->dotall || !(RegExp_isLineEnd((RegExp *)self, AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, self->_s), pos)))))))) ? (Number)(((int64_t)pos + 1)) : (-1)));
	}
	if (k == 3) {
		return AS3_INT(((((pos < as3_strlen(AS3_NN(const char *, self->_s))) && (_t2 = node, RegExp_inClass((RegExp *)self, _t2, AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, self->_s), pos)))))) ? (Number)(((int64_t)pos + 1)) : (-1)));
	}
	return (-2);
	/* not a single-width node */
	return 0;
}

/* matches seq[i..] at pos, then calls next(pos); the end position or -1 */
int32_t RegExp_matchSeq(RegExp *self, As3List *seq, int32_t i, int32_t pos, Any next)
{
	As3List *node = NULL;
	int32_t k = 0;
	int32_t s = 0;
	bool b = false;
	As3List *cap = NULL;
	const char *text = NULL;
	const char *here = NULL;
	AS3_SELF(self);
	RegExp_matchSeq_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->seq = seq;
	_env->i = i;
	_env->next = next;
	_env->self_ = NULL;
	if ((int64_t)_env->i >= (int64_t)(List_length(AS3_NN(As3List *, _env->seq)))) {
		return AS3_INT(any_to_num(any_callv(_env->next, 1, (Any[]){any_num(pos)})));
	}
	node = ((As3List *)List_getObj(_env->seq, _env->i));
	k = AS3_INT(any_to_num(List_get(node, 0)));
	s = RegExp_single((RegExp *)self, node, pos);
	if (s != (-2)) {
		return ((s < 0) ? (-1) : RegExp_matchSeq((RegExp *)self, _env->seq, (int32_t)(uint32_t)(((int64_t)_env->i + 1)), s, _env->next));
	}
	AS3_STORE_WB(RegExp *, _env->self_, self);
	if (k == 4) {
		if ((pos == 0) || ((self->multiline && RegExp_isLineEnd((RegExp *)self, AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, self->_s), (Number)(((int64_t)pos - 1)))))))) {
			return RegExp_matchSeq((RegExp *)self, _env->seq, (int32_t)(uint32_t)(((int64_t)_env->i + 1)), pos, _env->next);
		}
		return (-1);
	}
	if (k == 5) {
		if ((pos == as3_strlen(AS3_NN(const char *, self->_s))) || ((self->multiline && RegExp_isLineEnd((RegExp *)self, AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, self->_s), pos)))))) {
			return RegExp_matchSeq((RegExp *)self, _env->seq, (int32_t)(uint32_t)(((int64_t)_env->i + 1)), pos, _env->next);
		}
		return (-1);
	}
	if ((k == 6) || (k == 7)) {
		b = (RegExp_isWord((RegExp *)self, (int32_t)(uint32_t)(((int64_t)pos - 1))) != RegExp_isWord((RegExp *)self, pos));
		return (((b == ((k == 6)))) ? RegExp_matchSeq((RegExp *)self, _env->seq, (int32_t)(uint32_t)(((int64_t)_env->i + 1)), pos, _env->next) : (-1));
	}
	if (k == 8) {
		cap = ((As3List *)any_to_obj(List_index_in(&RegExp_class, self->_caps, List_get(node, 1))));
		if ((cap == NULL) || (any_to_num(List_get(cap, 0)) < 0)) {
			return RegExp_matchSeq((RegExp *)self, _env->seq, (int32_t)(uint32_t)(((int64_t)_env->i + 1)), pos, _env->next);
		}
		text = as3_str_substring(AS3_NN(const char *, self->_s), any_to_num(List_get(cap, 0)), any_to_num(List_get(cap, 1)));
		here = as3_str_substr(AS3_NN(const char *, self->_s), pos, as3_strlen(AS3_NN(const char *, text)));
		if (self->ignoreCase ? !((UnicodeFold_inited ? (void)0 : UnicodeFold_static_init()), UnicodeFold_sameFolded(here, text)) : !as3_streq(here, text)) {
			return (-1);
		}
		return RegExp_matchSeq((RegExp *)self, _env->seq, (int32_t)(uint32_t)(((int64_t)_env->i + 1)), (int32_t)(uint32_t)(((int64_t)pos + (as3_strlen(AS3_NN(const char *, text))))), _env->next);
	}
	if (k == 9) {
		return RegExp_matchGroup((RegExp *)self, node, pos, any_fn4(_env, (void *)RegExp_fn1, RegExp_fn1_thunk, 1));
	}
	if (k == 10) {
		return RegExp_matchRepeat((RegExp *)self, node, 0, pos, (-1), any_fn4(_env, (void *)RegExp_fn2, RegExp_fn2_thunk, 1));
	}
	return (-1);
	return 0;
}

int32_t RegExp_matchGroup(RegExp *self, As3List *node, int32_t pos, Any next)
{
	As3List *alts = NULL;
	int32_t look = 0;
	As3List *saved = NULL;
	bool found = false;
	int32_t a = 0;
	int32_t i = 0;
	As3List *before = NULL;
	int32_t r = 0;
	AS3_SELF(self);
	RegExp_matchGroup_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->pos = pos;
	_env->next = next;
	_env->capture = 0;
	_env->self_ = NULL;
	alts = ((As3List *)List_getObj(node, 1));
	_env->capture = AS3_INT(any_to_num(List_get(node, 2)));
	look = AS3_INT(any_to_num(List_get(node, 3)));
	AS3_STORE_WB(RegExp *, _env->self_, self);
	if (look != 0) {
		saved = RegExp_copyCaps((RegExp *)self);
		found = false;
		for (a = 0; ((int64_t)a < (int64_t)(List_length(AS3_NN(As3List *, alts)))) && !found; a++) {
			if (RegExp_matchSeq((RegExp *)self, ((As3List *)List_getObj(alts, a)), 0, _env->pos, any_fn4(_env, (void *)RegExp_fn3, RegExp_fn3_thunk, 1)) >= 0) {
				found = true;
			}
		}
		if (look == 2) {
			AS3_STORE_FIELD(As3List *, self, self->_caps, saved);
		}
		if (found != ((look == 1))) {
			AS3_STORE_FIELD(As3List *, self, self->_caps, saved);
			return (-1);
		}
		return AS3_INT(any_to_num(any_callv(_env->next, 1, (Any[]){any_num(_env->pos)})));
	}
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, alts))); i++) {
		before = ((As3List *)any_to_obj(((_env->capture >= 0) ? List_get(self->_caps, _env->capture) : any_obj(NULL))));
		r = RegExp_matchSeq((RegExp *)self, ((As3List *)List_getObj(alts, i)), 0, _env->pos, any_fn4(_env, (void *)RegExp_fn4, RegExp_fn4_thunk, 1));
		if (r >= 0) {
			return r;
		}
		if (_env->capture >= 0) {
			List_set(self->_caps, _env->capture, any_obj(before));
		}
	}
	return (-1);
	return 0;
}

int32_t RegExp_matchRepeat(RegExp *self, As3List *node, int32_t count, int32_t pos, int32_t lastPos, Any next)
{
	int32_t min = 0;
	int32_t max = 0;
	bool greedy = false;
	bool canMore = false;
	Any more = ANY_NULL;
	As3List *saved2 = NULL;
	int32_t k2 = 0;
	int32_t r2 = 0;
	int32_t r = 0;
	int32_t e = 0;
	AS3_SELF(self);
	RegExp_matchRepeat_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->node = node;
	_env->count = count;
	_env->pos = pos;
	_env->next = next;
	_env->self_ = NULL;
	_env->mine = NULL;
	min = AS3_INT(any_to_num(List_get(_env->node, 2)));
	max = AS3_INT(any_to_num(List_get(_env->node, 3)));
	greedy = any_to_bool(List_get(_env->node, 4));
	AS3_STORE_WB(RegExp *, _env->self_, self);
	canMore = ((((max < 0) || (_env->count < max))) && (_env->pos != lastPos));
	/* an empty step does not repeat */
	AS3_STORE_WB(As3List *, _env->mine, RegExp_captureIndices((RegExp *)self, ((As3List *)List_getObj(_env->node, 1)), List_new()));
	/* the groups inside: reset at each iteration (ECMA-262) */
	more = any_fn4(_env, (void *)RegExp_fn5, RegExp_fn5_thunk, 0);
	if (_env->count < min) {
		saved2 = RegExp_copyCaps((RegExp *)self);
		for (k2 = 0; (int64_t)k2 < (int64_t)(List_length(AS3_NN(As3List *, _env->mine))); k2++) {
			dyn_index_set_in(&RegExp_class, any_obj(self->_caps), List_get(_env->mine, k2), any_obj(NULL));
		}
		r2 = ((((max < 0) || (_env->count < max))) ? RegExp_matchSeq((RegExp *)self, LIST(List_get(_env->node, 1)), 0, _env->pos, any_fn4(_env, (void *)RegExp_fn7, RegExp_fn7_thunk, 1)) : (-1));
		if (r2 < 0) {
			AS3_STORE_FIELD(As3List *, self, self->_caps, saved2);
		}
		return r2;
	}
	if (greedy) {
		if (canMore) {
			r = AS3_INT(any_to_num(any_callv(more, 0, NULL)));
			if (r >= 0) {
				return r;
			}
		}
		return AS3_INT(any_to_num(any_callv(_env->next, 1, (Any[]){any_num(_env->pos)})));
	}
	e = AS3_INT(any_to_num(any_callv(_env->next, 1, (Any[]){any_num(_env->pos)})));
	if (e >= 0) {
		return e;
	}
	return AS3_INT(any_to_num((canMore ? any_callv(more, 0, NULL) : any_num((-1)))));
	return 0;
}

/* the capture group numbers inside a node (a quantified atom resets them each time) */
As3List *RegExp_captureIndices(RegExp *self, As3List *node, As3List *out)
{
	As3List *alts = NULL;
	int32_t i = 0;
	int32_t j = 0;
	AS3_SELF(self);
	if (node == NULL) {
		return out;
	}
	if (any_eq(List_get(node, 0), any_num(9))) {
		if (any_to_num(List_get(node, 2)) >= 0) {
			List_push(AS3_NN(As3List *, out), List_get(node, 2));
		}
		alts = ((As3List *)List_getObj(node, 1));
		for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, alts))); i++) {
			for (j = 0; j < any_to_num(dyn_get_site(&_dx1, &RegExp_class, List_get(alts, i), "length")); j++) {
				RegExp_captureIndices((RegExp *)self, ((As3List *)any_to_obj(dyn_index_in(&RegExp_class, List_get(alts, i), any_num(j)))), out);
			}
		}
	} else if (any_eq(List_get(node, 0), any_num(10))) {
		RegExp_captureIndices((RegExp *)self, ((As3List *)List_getObj(node, 1)), out);
	}
	return out;
	return NULL;
}

As3List *RegExp_copyCaps(RegExp *self)
{
	As3List *c = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	c = List_new();
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->_caps))); i++) {
		List_push(AS3_NN(As3List *, c), any_obj((any_is_null(List_get(self->_caps, i)) ? NULL : LIST(dyn_index_in(&RegExp_class, List_get(self->_caps, i), any_num(0)), dyn_index_in(&RegExp_class, List_get(self->_caps, i), any_num(1))))));
	}
	return c;
	return NULL;
}

/* the first match at or after `from`: [start, end, caps] or null */
As3List *RegExp_run(RegExp *self, const char *s, int32_t from)
{
	int32_t start = 0;
	int32_t g = 0;
	int32_t end = 0;
	int32_t a = 0;
	AS3_SELF(self);
	RegExp_run_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	AS3_STORE_FIELD(const char *, self, self->_s, s);
	for (start = from; start <= as3_strlen(AS3_NN(const char *, s)); start++) {
		AS3_STORE_FIELD(As3List *, self, self->_caps, List_new());
		for (g = 0; g <= self->_groups; g++) {
			List_push(AS3_NN(As3List *, self->_caps), any_obj(NULL));
		}
		end = (-1);
		for (a = 0; ((int64_t)a < (int64_t)(List_length(AS3_NN(As3List *, self->_tree)))) && (end < 0); a++) {
			end = RegExp_matchSeq((RegExp *)self, ((As3List *)List_getObj(self->_tree, a)), 0, start, any_fn4(_env, (void *)RegExp_fn8, RegExp_fn8_thunk, 1));
		}
		if (end >= 0) {
			return LIST(any_num(start), any_num(end), any_obj(self->_caps));
		}
	}
	return NULL;
	return NULL;
}

As3List *RegExp_result(RegExp *self, const char *s, As3List *m)
{
	As3List *out = NULL;
	int32_t g = 0;
	As3List *c = NULL;
	AS3_SELF(self);
	out = LIST(any_str(as3_str_substring(AS3_NN(const char *, s), any_to_num(List_get(m, 0)), any_to_num(List_get(m, 1)))));
	for (g = 1; g <= self->_groups; g++) {
		c = ((As3List *)any_to_obj(dyn_index_in(&RegExp_class, List_get(m, 2), any_num(g))));
		List_push(AS3_NN(As3List *, out), ((c == NULL) ? ANY_UNDEF : any_str(as3_str_substring(AS3_NN(const char *, s), any_to_num(List_get(c, 0)), any_to_num(List_get(c, 1))))));
	}
	/* as Flash (and ECMA-262): the match Array also has the match's place and the input */
	dyn_set_site(&_dx2, &RegExp_class, any_obj(out), "index", List_get(m, 0));
	dyn_set_site(&_dx3, &RegExp_class, any_obj(out), "input", any_str(s));
	return out;
	return NULL;
}

/* ---- AS3 API -------------------------------------------------------------------------------- */
Any RegExp_exec(RegExp *self, const char *str)
{
	int32_t from = 0;
	As3List *m = NULL;
	AS3_SELF(self);
	if (str == NULL) {
		str = "null";
	}
	from = (self->global ? self->lastIndex : 0);
	if (from > as3_strlen(AS3_NN(const char *, str))) {
		self->lastIndex = 0;
		return any_obj(NULL);
	}
	m = RegExp_run((RegExp *)self, str, from);
	if (m == NULL) {
		if (self->global) {
			self->lastIndex = 0;
		}
		return any_obj(NULL);
	}
	if (self->global) {
		self->lastIndex = AS3_INT(any_to_num((any_eq(List_get(m, 1), List_get(m, 0)) ? any_add(List_get(m, 1), any_num(1)) : List_get(m, 1))));
	}
	return any_obj(RegExp_result((RegExp *)self, str, m));
	return ANY_NULL;
}

bool RegExp_test(RegExp *self, const char *str)
{
	AS3_SELF(self);
	return !any_is_null(RegExp_exec((RegExp *)self, str));
	return false;
}

/* String.match(re) */
As3List *RegExp_stringMatch(const char *s, RegExp *re)
{
	Any one = ANY_NULL;
	As3List *all = NULL;
	int32_t from = 0;
	As3List *m = NULL;
	if (!(AS3_NN(RegExp *, re)->global)) {
		one = RegExp_exec((RegExp *)re, s);
		return (any_is_null(one) ? NULL : (As3List *)as3_as(any_to_inst(one), &As3List_class));
	}
	all = List_new();
	from = 0;
	while (from <= as3_strlen(AS3_NN(const char *, s))) {
		m = RegExp_run((RegExp *)re, s, from);
		if (m == NULL) {
			break;
		}
		List_push(AS3_NN(As3List *, all), any_str(as3_str_substring(AS3_NN(const char *, s), any_to_num(List_get(m, 0)), any_to_num(List_get(m, 1)))));
		from = AS3_INT(any_to_num(((any_to_num(List_get(m, 1)) > any_to_num(List_get(m, 0))) ? List_get(m, 1) : any_add(List_get(m, 1), any_num(1)))));
	}
	AS3_NN(RegExp *, re)->lastIndex = 0;
	return all;
	/* an empty Array, not null, when nothing matched (Flash: Ruffle string.rs) */
	return NULL;
}

/* String.search(re) */
int32_t RegExp_stringSearch(const char *s, RegExp *re)
{
	As3List *m = NULL;
	m = RegExp_run((RegExp *)re, s, 0);
	return AS3_INT(any_to_num(((m == NULL) ? any_num((-1)) : List_get(m, 0))));
	return 0;
}

/* String.replace(re, String with $& $1..$99 $` $' $$ | Function(match, groups..., index, input)) */
const char *RegExp_stringReplace(const char *s, RegExp *re, Any repl)
{
	const char *out = NULL;
	int32_t from = 0;
	int32_t last = 0;
	As3List *m = NULL;
	As3List *r = NULL;
	As3List *args = NULL;
	const char *_t1;
	out = "";
	from = 0;
	last = 0;
	while (from <= as3_strlen(AS3_NN(const char *, s))) {
		m = RegExp_run((RegExp *)re, s, from);
		if (m == NULL) {
			break;
		}
		out = AS3_CAT(out, as3_str_substring(AS3_NN(const char *, s), last, any_to_num(List_get(m, 0))));
		r = RegExp_result((RegExp *)re, s, m);
		if (as3_is(any_to_inst(repl), &As3Closure_class)) {
			args = List_slice(AS3_NN(As3List *, r), 0, 16777215);
			List_pushAll(AS3_NN(As3List *, args), 2, (Any[]){List_get(m, 0), any_str(s)});
			out = AS3_CAT(out, any_String(dyn_callv_site(&_dx4, &RegExp_class, (as3_as_value(repl, any_class(&As3Closure_class))), "apply", 2, (Any[]){any_obj(NULL), any_obj(args)})));
		} else {
			out = AS3_CAT(out, (_t1 = any_String(repl), RegExp_expand(_t1, r, s, AS3_INT(any_to_num(List_get(m, 0))), AS3_INT(any_to_num(List_get(m, 1))))));
		}
		last = AS3_INT(any_to_num(List_get(m, 1)));
		if (!(AS3_NN(RegExp *, re)->global)) {
			break;
		}
		from = AS3_INT(any_to_num(((any_to_num(List_get(m, 1)) > any_to_num(List_get(m, 0))) ? List_get(m, 1) : any_add(List_get(m, 1), any_num(1)))));
		if (any_eq(List_get(m, 1), List_get(m, 0)) && (any_to_num(List_get(m, 0)) < as3_strlen(AS3_NN(const char *, s)))) {
			out = AS3_CAT(out, as3_str_charAt(AS3_NN(const char *, s), any_to_num(List_get(m, 0))));
			last = AS3_INT(any_to_num(any_add(List_get(m, 0), any_num(1))));
		}
	}
	AS3_NN(RegExp *, re)->lastIndex = 0;
	return AS3_CAT(out, as3_str_substring(AS3_NN(const char *, s), last, 0x7fffffff));
	return NULL;
}

const char *RegExp_expand(const char *t, As3List *r, const char *s, int32_t start, int32_t end)
{
	const char *out = NULL;
	int32_t i = 0;
	const char *c = NULL;
	const char *d = NULL;
	int32_t n = 0;
	int32_t len = 0;
	As3StrOwn out_own = {0};
	out = "";
	for (i = 0; i < as3_strlen(AS3_NN(const char *, t)); i++) {
		c = as3_str_charAt(AS3_NN(const char *, t), i);
		if (!as3_streq(c, "$") || (((int64_t)i + 1) >= as3_strlen(AS3_NN(const char *, t)))) {
			out = AS3_CAT_OWN(&out_own, out, c);
			continue;
		}
		d = as3_str_charAt(AS3_NN(const char *, t), (Number)(((int64_t)i + 1)));
		if (as3_streq(d, "$")) {
			out = AS3_CAT_OWN(&out_own, out, "$");
			i++;
		} else if (as3_streq(d, "&")) {
			out = AS3_CAT(as3_str_add_any(out, List_get(r, 0)));
			i++;
		} else if (as3_streq(d, "`")) {
			out = AS3_CAT_OWN(&out_own, out, as3_str_substring(AS3_NN(const char *, s), 0, start));
			i++;
		} else if (as3_streq(d, "'")) {
			out = AS3_CAT_OWN(&out_own, out, as3_str_substring(AS3_NN(const char *, s), end, 0x7fffffff));
			i++;
		} else if ((as3_str_compare(d, "0") >= 0) && (as3_str_compare(d, "9") <= 0)) {
			n = AS3_INT(as3_str_num(d));
			len = 1;
			if ((((((int64_t)i + 2) < as3_strlen(AS3_NN(const char *, t))) && (as3_str_compare(as3_str_charAt(AS3_NN(const char *, t), (Number)(((int64_t)i + 2))), "0") >= 0)) && (as3_str_compare(as3_str_charAt(AS3_NN(const char *, t), (Number)(((int64_t)i + 2))), "9") <= 0)) && ((int64_t)(AS3_INT(as3_str_num(as3_str_substr(AS3_NN(const char *, t), (Number)(((int64_t)i + 1)), 2)))) < (int64_t)(List_length(AS3_NN(As3List *, r))))) {
				n = AS3_INT(as3_str_num(as3_str_substr(AS3_NN(const char *, t), (Number)(((int64_t)i + 1)), 2)));
				len = 2;
			}
			if ((n > 0) && ((int64_t)n < (int64_t)(List_length(AS3_NN(As3List *, r))))) {
				out = AS3_CAT(as3_str_add_any(out, (any_strict_eq(List_get(r, n), ANY_UNDEF) ? any_str("") : List_get(r, n))));
				i += len;
			} else {
				out = AS3_CAT_OWN(&out_own, out, c);
			}
		} else {
			out = AS3_CAT_OWN(&out_own, out, c);
		}
	}
	return out;
	return NULL;
}

/* String.split(re, limit) */
/* Flash's split with a RegExp (avmplus RegExpObject::split and StringClass::_split; Ruffle's regexp.rs split, */
/* which SWFRecomp-CC's avm2_regexp.c ports, agrees on Ruffle's string_split test): the scan stops at the */
/* first match of nothing, wherever it is, so a match of nothing never splits ("abc".split(/x* /) and */
/* "abc".split(/(?=b)/) are ["abc"]); an empty source splits every character; an empty String is [""] */
/* whatever the RegExp; and the limit stops the captures of one match but not the scan, so */
/* "aXXbXXc".split(/(X)X/, 2) has 3 pieces, as in Flash (T_SplitRegExp) */
As3List *RegExp_stringSplit(const char *s, RegExp *re, uint32_t limit)
{
	As3List *out = NULL;
	int32_t i = 0;
	int32_t start = 0;
	As3List *m = NULL;
	int32_t g = 0;
	out = List_new();
	if ((int64_t)limit == (int64_t)0) {
		return out;
	}
	if (as3_strlen(AS3_NN(const char *, s)) == 0) {
		return LIST(any_str(""));
	}
	if (as3_strlen(AS3_NN(const char *, AS3_NN(RegExp *, re)->source)) == 0) {
		for (i = 0; (i < as3_strlen(AS3_NN(const char *, s))) && (List_length(AS3_NN(As3List *, out)) < limit); i++) {
			List_push(AS3_NN(As3List *, out), any_str(as3_str_charAt(AS3_NN(const char *, s), i)));
		}
		return out;
	}
	start = 0;
	while (true) {
		m = RegExp_run((RegExp *)re, s, start);
		if ((m == NULL) || any_eq(List_get(m, 1), List_get(m, 0))) {
			break;
		}
		List_push(AS3_NN(As3List *, out), any_str(as3_str_substring(AS3_NN(const char *, s), start, any_to_num(List_get(m, 0)))));
		if (List_length(AS3_NN(As3List *, out)) >= limit) {
			break;
		}
		for (g = 1; g < any_to_num(dyn_get_site(&_dx5, &RegExp_class, List_get(m, 2), "length")); g++) {
			List_push(AS3_NN(As3List *, out), (any_is_null(dyn_index_in(&RegExp_class, List_get(m, 2), any_num(g))) ? ANY_UNDEF : any_str(as3_str_substring(AS3_NN(const char *, s), any_to_num(dyn_index_in(&RegExp_class, dyn_index_in(&RegExp_class, List_get(m, 2), any_num(g)), any_num(0))), any_to_num(dyn_index_in(&RegExp_class, dyn_index_in(&RegExp_class, List_get(m, 2), any_num(g)), any_num(1)))))));
			if (List_length(AS3_NN(As3List *, out)) >= limit) {
				break;
			}
		}
		start = AS3_INT(any_to_num(List_get(m, 1)));
	}
	if (List_length(AS3_NN(As3List *, out)) < limit) {
		List_push(AS3_NN(As3List *, out), any_str(as3_str_substring(AS3_NN(const char *, s), start, 0x7fffffff)));
	}
	return out;
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void RegExp_fields(RegExp *self)
{
	self->lastIndex = 0;
	self->_groups = 0;
}

void RegExp_static_init(void)
{
}

static int32_t RegExp_fn1(RegExp_matchSeq_env *_penv, int32_t p)
{
	(void)_penv;
	RegExp *self = _penv->self;
	(void)self;
	return RegExp_matchSeq((RegExp *)_penv->self_, _penv->seq, (int32_t)(uint32_t)(((int64_t)_penv->i + 1)), p, _penv->next);
	return 0;
}

static Any RegExp_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	return any_num(RegExp_fn1(_penv, (argc > 0 ? AS3_INT(any_to_num(argv[0])) : AS3_INT(any_to_num(ANY_UNDEF)))));
}

static int32_t RegExp_fn2(RegExp_matchSeq_env *_penv, int32_t p)
{
	(void)_penv;
	RegExp *self = _penv->self;
	(void)self;
	return RegExp_matchSeq((RegExp *)_penv->self_, _penv->seq, (int32_t)(uint32_t)(((int64_t)_penv->i + 1)), p, _penv->next);
	return 0;
}

static Any RegExp_fn2_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	return any_num(RegExp_fn2(_penv, (argc > 0 ? AS3_INT(any_to_num(argv[0])) : AS3_INT(any_to_num(ANY_UNDEF)))));
}

static int32_t RegExp_fn3(RegExp_matchGroup_env *_penv, int32_t p)
{
	(void)_penv;
	RegExp *self = _penv->self;
	(void)self;
	return p;
	return 0;
}

static Any RegExp_fn3_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	return any_num(RegExp_fn3(_penv, (argc > 0 ? AS3_INT(any_to_num(argv[0])) : AS3_INT(any_to_num(ANY_UNDEF)))));
}

static int32_t RegExp_fn4(RegExp_matchGroup_env *_penv, int32_t p)
{
	(void)_penv;
	As3List *old = NULL;
	int32_t e = 0;
	RegExp *self = _penv->self;
	(void)self;
	old = ((As3List *)any_to_obj(((_penv->capture >= 0) ? List_get(AS3_NN(RegExp *, _penv->self_)->_caps, _penv->capture) : any_obj(NULL))));
	if (_penv->capture >= 0) {
		List_set(AS3_NN(RegExp *, _penv->self_)->_caps, _penv->capture, any_obj(LIST(any_num(_penv->pos), any_num(p))));
	}
	e = AS3_INT(any_to_num(any_callv(_penv->next, 1, (Any[]){any_num(p)})));
	if ((e < 0) && (_penv->capture >= 0)) {
		List_set(AS3_NN(RegExp *, _penv->self_)->_caps, _penv->capture, any_obj(old));
	}
	return e;
	return 0;
}

static Any RegExp_fn4_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	return any_num(RegExp_fn4(_penv, (argc > 0 ? AS3_INT(any_to_num(argv[0])) : AS3_INT(any_to_num(ANY_UNDEF)))));
}

static int32_t RegExp_fn6(RegExp_fn5_env *_penv, int32_t p)
{
	(void)_penv;
	RegExp *self = _penv->self;
	(void)self;
	return RegExp_matchRepeat((RegExp *)_penv->up->self_, _penv->up->node, (int32_t)(uint32_t)(((int64_t)_penv->up->count + 1)), p, _penv->up->pos, _penv->up->next);
	return 0;
}

static Any RegExp_fn6_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	return any_num(RegExp_fn6(_penv, (argc > 0 ? AS3_INT(any_to_num(argv[0])) : AS3_INT(any_to_num(ANY_UNDEF)))));
}

static int32_t RegExp_fn5(RegExp_matchRepeat_env *_penv)
{
	(void)_penv;
	As3List *saved = NULL;
	int32_t k = 0;
	int32_t r = 0;
	RegExp *self = _penv->self;
	(void)self;
	RegExp_fn5_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = _penv;
	_env->self = self;
	saved = RegExp_copyCaps((RegExp *)_penv->self_);
	/* a failed iteration gives the captures of the last one back */
	for (k = 0; (int64_t)k < (int64_t)(List_length(AS3_NN(As3List *, _penv->mine))); k++) {
		dyn_index_set_in(&RegExp_class, any_obj(AS3_NN(RegExp *, _penv->self_)->_caps), List_get(_penv->mine, k), any_obj(NULL));
	}
	r = RegExp_matchSeq((RegExp *)_penv->self_, LIST(List_get(_penv->node, 1)), 0, _penv->pos, any_fn4(_env, (void *)RegExp_fn6, RegExp_fn6_thunk, 1));
	if (r < 0) {
		AS3_STORE_WB(As3List *, AS3_NN(RegExp *, _penv->self_)->_caps, saved);
	}
	return r;
	return 0;
}

static Any RegExp_fn5_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	return any_num(RegExp_fn5(_penv));
}

static int32_t RegExp_fn7(RegExp_matchRepeat_env *_penv, int32_t p)
{
	(void)_penv;
	RegExp *self = _penv->self;
	(void)self;
	return RegExp_matchRepeat((RegExp *)_penv->self_, _penv->node, (int32_t)(uint32_t)(((int64_t)_penv->count + 1)), p, (-1), _penv->next);
	return 0;
}

static Any RegExp_fn7_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	return any_num(RegExp_fn7(_penv, (argc > 0 ? AS3_INT(any_to_num(argv[0])) : AS3_INT(any_to_num(ANY_UNDEF)))));
}

static int32_t RegExp_fn8(RegExp_run_env *_penv, int32_t p)
{
	(void)_penv;
	RegExp *self = _penv->self;
	(void)self;
	return p;
	return 0;
}

static Any RegExp_fn8_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	return any_num(RegExp_fn8(_penv, (argc > 0 ? AS3_INT(any_to_num(argv[0])) : AS3_INT(any_to_num(ANY_UNDEF)))));
}

