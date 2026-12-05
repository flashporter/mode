/* RegExp.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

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

const As3Class RegExp_class = {
	"RegExp", NULL, NULL,
};

RegExp *RegExp_new(Any re, const char *flags)
{
	RegExp *self = as3_alloc_obj(sizeof *self);
	self->klass = &RegExp_class;
	RegExp_fields((RegExp *)self);
	RegExp_ctor(self, re, flags);
	return self;
}

void RegExp_ctor(RegExp *self, Any re, const char *flags)
{
	RegExp *r = NULL;
	const char *_t1;
	const char *_t2;
	if (as3_is(any_to_inst(re), &RegExp_class)) {
		r = AS3_AS(any_to_inst(re), RegExp);
		_t1 = AS3_NN(RegExp *, r)->source, RegExp_init((RegExp *)self, _t1, (!as3_streq(flags, "") ? flags : RegExp_flagText((RegExp *)r)));
	} else {
		_t2 = (any_strict_eq(re, ANY_UNDEF) ? "(?:)" : any_String(re)), RegExp_init((RegExp *)self, _t2, ((flags == NULL) ? "" : flags));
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
	const char *src = NULL;
	const char *out = NULL;
	bool inClass = false;
	int32_t i = 0;
	const char *c = NULL;
	AS3_SELF(self);
	AS3_STORE_WB(const char *, self->source, pattern);
	self->global = (as3_str_indexOf(AS3_NN(const char *, flags), "g", 0) >= 0);
	self->ignoreCase = (as3_str_indexOf(AS3_NN(const char *, flags), "i", 0) >= 0);
	self->multiline = (as3_str_indexOf(AS3_NN(const char *, flags), "m", 0) >= 0);
	self->dotall = (as3_str_indexOf(AS3_NN(const char *, flags), "s", 0) >= 0);
	self->extended = (as3_str_indexOf(AS3_NN(const char *, flags), "x", 0) >= 0);
	self->_p = 0;
	self->_groups = 0;
	src = pattern;
	if (self->extended) {
		/* x: white space and # comments outside classes are not part of the pattern */
		out = "";
		inClass = false;
		for (i = 0; i < as3_strlen(AS3_NN(const char *, src)); i++) {
			c = as3_str_charAt(AS3_NN(const char *, src), i);
			if (as3_streq(c, "\\")) {
				out = AS3_CAT(out, AS3_CAT(c, as3_str_charAt(AS3_NN(const char *, src), (Number)(((int64_t)i + 1)))));
				i++;
				continue;
			}
			if (as3_streq(c, "[")) {
				inClass = true;
			} else if (as3_streq(c, "]")) {
				inClass = false;
			}
			if (!inClass && ((((as3_streq(c, " ") || as3_streq(c, "\t")) || as3_streq(c, "\n")) || as3_streq(c, "\r")))) {
				continue;
			}
			if (!inClass && as3_streq(c, "#")) {
				while ((i < as3_strlen(AS3_NN(const char *, src))) && !as3_streq(as3_str_charAt(AS3_NN(const char *, src), i), "\n")) {
					i++;
				}
				continue;
			}
			out = AS3_CAT(out, c);
		}
		src = out;
	}
	AS3_STORE_WB(const char *, self->_s, src);
	AS3_STORE_WB(As3List *, self->_tree, RegExp_parseAlternatives((RegExp *)self));
}

const char *RegExp_toString(RegExp *self)
{
	AS3_SELF(self);
	return AS3_CAT("/", self->source, "/", RegExp_flagText((RegExp *)self));
	return NULL;
}

/* ---- parser -------------------------------------------------------------------------------- */
const char *RegExp_peek(RegExp *self)
{
	AS3_SELF(self);
	return as3_str_charAt(AS3_NN(const char *, self->_s), self->_p);
	return NULL;
}

/* ---- parser -------------------------------------------------------------------------------- */
bool RegExp_atEnd(RegExp *self)
{
	AS3_SELF(self);
	return (self->_p >= as3_strlen(AS3_NN(const char *, self->_s)));
	return false;
}

As3List *RegExp_parseAlternatives(RegExp *self)
{
	As3List *alts = NULL;
	AS3_SELF(self);
	alts = LIST(any_obj(RegExp_parseSequence((RegExp *)self)));
	while (!(RegExp_atEnd((RegExp *)self)) && as3_streq(RegExp_peek((RegExp *)self), "|")) {
		self->_p++;
		List_push(AS3_NN(As3List *, alts), any_obj(RegExp_parseSequence((RegExp *)self)));
	}
	return alts;
	return NULL;
}

As3List *RegExp_parseSequence(RegExp *self)
{
	As3List *seq = NULL;
	As3List *atom = NULL;
	AS3_SELF(self);
	seq = List_new();
	while (((!(RegExp_atEnd((RegExp *)self)) && !as3_streq(RegExp_peek((RegExp *)self), "|")) && !as3_streq(RegExp_peek((RegExp *)self), ")"))) {
		atom = RegExp_parseAtom((RegExp *)self);
		if (atom == NULL) {
			continue;
		}
		List_push(AS3_NN(As3List *, seq), any_obj(RegExp_parseQuantifier((RegExp *)self, atom)));
	}
	return seq;
	return NULL;
}

As3List *RegExp_parseQuantifier(RegExp *self, As3List *atom)
{
	const char *c = NULL;
	int32_t min = 0;
	int32_t max = 0;
	int32_t close = 0;
	const char *body = NULL;
	As3List *parts = NULL;
	bool greedy = false;
	AS3_SELF(self);
	if (RegExp_atEnd((RegExp *)self)) {
		return atom;
	}
	c = RegExp_peek((RegExp *)self);
	min = (-2);
	max = (-1);
	if (as3_streq(c, "*")) {
		min = 0;
		max = (-1);
		self->_p++;
	} else if (as3_streq(c, "+")) {
		min = 1;
		max = (-1);
		self->_p++;
	} else if (as3_streq(c, "?")) {
		min = 0;
		max = 1;
		self->_p++;
	} else if (as3_streq(c, "{")) {
		close = as3_str_indexOf(AS3_NN(const char *, self->_s), "}", self->_p);
		body = ((close > 0) ? as3_str_substring(AS3_NN(const char *, self->_s), (Number)(((int64_t)self->_p + 1)), close) : "");
		if ((close > 0) && RegExp_isCount(body)) {
			parts = as3_str_split(AS3_NN(const char *, body), ",", 0x7fffffff);
			min = AS3_INT(any_to_num(List_get(parts, 0)));
			max = (((int64_t)(AS3_NN(As3List *, parts)->length) == (int64_t)1) ? min : ((as3_streq(any_to_str(List_get(parts, 1)), "") ? (-1) : AS3_INT(any_to_num(List_get(parts, 1))))));
			self->_p = (int32_t)(uint32_t)(((int64_t)close + 1));
		}
	}
	if (min == (-2)) {
		return atom;
	}
	greedy = true;
	if (!(RegExp_atEnd((RegExp *)self)) && as3_streq(RegExp_peek((RegExp *)self), "?")) {
		greedy = false;
		self->_p++;
	}
	return LIST(any_num(10), any_obj(atom), any_num(min), any_num(max), any_bool(greedy));
	return NULL;
}

/* "3", "3,", "3,5" (the inside of a {n,m} quantifier) */
bool RegExp_isCount(const char *b)
{
	int32_t comma = 0;
	const char *a = NULL;
	const char *c = NULL;
	int32_t i = 0;
	comma = as3_str_indexOf(AS3_NN(const char *, b), ",", 0);
	a = ((comma < 0) ? b : as3_str_substring(AS3_NN(const char *, b), 0, comma));
	c = ((comma < 0) ? "0" : as3_str_substring(AS3_NN(const char *, b), (Number)(((int64_t)comma + 1)), 0x7fffffff));
	if (as3_strlen(AS3_NN(const char *, a)) == 0) {
		return false;
	}
	for (i = 0; i < as3_strlen(AS3_NN(const char *, a)); i++) {
		if ((as3_str_compare(as3_str_charAt(AS3_NN(const char *, a), i), "0") < 0) || (as3_str_compare(as3_str_charAt(AS3_NN(const char *, a), i), "9") > 0)) {
			return false;
		}
	}
	for (i = 0; i < as3_strlen(AS3_NN(const char *, c)); i++) {
		if ((as3_str_compare(as3_str_charAt(AS3_NN(const char *, c), i), "0") < 0) || (as3_str_compare(as3_str_charAt(AS3_NN(const char *, c), i), "9") > 0)) {
			return false;
		}
	}
	return true;
	return false;
}

As3List *RegExp_parseAtom(RegExp *self)
{
	const char *c = NULL;
	int32_t look = 0;
	int32_t capture = 0;
	int32_t gt = 0;
	As3List *alts = NULL;
	AS3_SELF(self);
	c = as3_str_charAt(AS3_NN(const char *, self->_s), self->_p++);
	if (as3_streq(c, ".")) {
		return LIST(any_num(2));
	}
	if (as3_streq(c, "^")) {
		return LIST(any_num(4));
	}
	if (as3_streq(c, "$")) {
		return LIST(any_num(5));
	}
	if (as3_streq(c, "[")) {
		return RegExp_parseClass((RegExp *)self);
	}
	if (as3_streq(c, "(")) {
		look = 0;
		capture = (-1);
		if (as3_streq(as3_str_substr(AS3_NN(const char *, self->_s), self->_p, 2), "?:")) {
			self->_p += 2;
		} else if (as3_streq(as3_str_substr(AS3_NN(const char *, self->_s), self->_p, 2), "?=")) {
			self->_p += 2;
			look = 1;
		} else if (as3_streq(as3_str_substr(AS3_NN(const char *, self->_s), self->_p, 2), "?!")) {
			self->_p += 2;
			look = 2;
		} else if (as3_streq(as3_str_substr(AS3_NN(const char *, self->_s), self->_p, 2), "?P") || as3_streq(as3_str_substr(AS3_NN(const char *, self->_s), self->_p, 2), "?<")) {
			/* named group: (?P<name>...) / (?<name>...) */
			gt = as3_str_indexOf(AS3_NN(const char *, self->_s), ">", self->_p);
			self->_p = (int32_t)(uint32_t)(((int64_t)gt + 1));
			capture = ++self->_groups;
		} else {
			capture = ++self->_groups;
		}
		alts = RegExp_parseAlternatives((RegExp *)self);
		if ((!(RegExp_atEnd((RegExp *)self)) && as3_streq(RegExp_peek((RegExp *)self), ")"))) {
			self->_p++;
		}
		return LIST(any_num(9), any_obj(alts), any_num(capture), any_num(look));
	}
	if (as3_streq(c, "\\")) {
		return RegExp_parseEscape((RegExp *)self, false);
	}
	return LIST(any_num(1), any_num(as3_str_charCodeAt(AS3_NN(const char *, c), 0)));
	return NULL;
}

As3List *RegExp_classEscape(RegExp *self, const char *e)
{
	AS3_SELF(self);
	/* ranges [lo, hi, lo, hi...] for \d \w \s */
	if (as3_streq(e, "d")) {
		return LIST(any_num(48), any_num(57));
	}
	if (as3_streq(e, "w")) {
		return LIST(any_num(48), any_num(57), any_num(65), any_num(90), any_num(95), any_num(95), any_num(97), any_num(122));
	}
	if (as3_streq(e, "s")) {
		return LIST(any_num(9), any_num(13), any_num(32), any_num(32), any_num(160), any_num(160), any_num(0x2028), any_num(0x2029), any_num(0xFEFF), any_num(0xFEFF));
	}
	return NULL;
	return NULL;
}

int32_t RegExp_escapeCode(RegExp *self, const char *e)
{
	int32_t h = 0;
	int32_t u = 0;
	AS3_SELF(self);
	if (as3_streq(e, "n")) {
		return 10;
	}
	if (as3_streq(e, "r")) {
		return 13;
	}
	if (as3_streq(e, "t")) {
		return 9;
	}
	if (as3_streq(e, "f")) {
		return 12;
	}
	if (as3_streq(e, "v")) {
		return 11;
	}
	if (as3_streq(e, "0")) {
		return 0;
	}
	if (as3_streq(e, "x")) {
		h = AS3_INT(parseIntRadix(as3_str_substr(AS3_NN(const char *, self->_s), self->_p, 2), 16));
		self->_p += 2;
		return h;
	}
	if (as3_streq(e, "u")) {
		u = AS3_INT(parseIntRadix(as3_str_substr(AS3_NN(const char *, self->_s), self->_p, 4), 16));
		self->_p += 4;
		return u;
	}
	return AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, e), 0));
	return 0;
}

As3List *RegExp_parseEscape(RegExp *self, bool inClass)
{
	const char *e = NULL;
	As3List *r = NULL;
	const char *n = NULL;
	Any _t1;
	AS3_SELF(self);
	e = as3_str_charAt(AS3_NN(const char *, self->_s), self->_p++);
	r = RegExp_classEscape((RegExp *)self, as3_str_toLowerCase(AS3_NN(const char *, e)));
	if (r != NULL) {
		return (_t1 = any_obj(r), LIST(any_num(3), _t1, any_bool(!as3_streq(e, as3_str_toLowerCase(AS3_NN(const char *, e))))));
	}
	if (!inClass) {
		if (as3_streq(e, "b")) {
			return LIST(any_num(6));
		}
		if (as3_streq(e, "B")) {
			return LIST(any_num(7));
		}
		if ((as3_str_compare(e, "1") >= 0) && (as3_str_compare(e, "9") <= 0)) {
			n = e;
			while (((!(RegExp_atEnd((RegExp *)self)) && (as3_str_compare(RegExp_peek((RegExp *)self), "0") >= 0)) && (as3_str_compare(RegExp_peek((RegExp *)self), "9") <= 0)) && (AS3_INT(as3_str_num(AS3_CAT(n, RegExp_peek((RegExp *)self)))) <= self->_groups)) {
				n = AS3_CAT(n, as3_str_charAt(AS3_NN(const char *, self->_s), self->_p++));
			}
			return LIST(any_num(8), any_num(AS3_INT(as3_str_num(n))));
		}
	}
	return LIST(any_num(1), any_num(RegExp_escapeCode((RegExp *)self, e)));
	return NULL;
}

As3List *RegExp_parseClass(RegExp *self)
{
	bool negate = false;
	As3List *ranges = NULL;
	bool first = false;
	int32_t lo = 0;
	const char *c = NULL;
	As3List *e = NULL;
	int32_t hi = 0;
	const char *c2 = NULL;
	AS3_SELF(self);
	negate = false;
	if (as3_streq(RegExp_peek((RegExp *)self), "^")) {
		negate = true;
		self->_p++;
	}
	ranges = List_new();
	first = true;
	while (!(RegExp_atEnd((RegExp *)self)) && ((!as3_streq(RegExp_peek((RegExp *)self), "]") || first))) {
		first = false;
		c = as3_str_charAt(AS3_NN(const char *, self->_s), self->_p++);
		if (as3_streq(c, "\\")) {
			e = RegExp_parseEscape((RegExp *)self, true);
			if (any_eq(List_get(e, 0), any_num(3))) {
				if (any_to_bool(List_get(e, 2))) {
					/* \D \W \S inside a class: the complement */
					ranges = List_concat(AS3_NN(As3List *, ranges), any_obj(RegExp_complement(((As3List *)List_getObj(e, 1)))));
				} else {
					ranges = List_concat(AS3_NN(As3List *, ranges), List_get(e, 1));
				}
				continue;
			}
			lo = AS3_INT(any_to_num(List_get(e, 1)));
		} else {
			lo = AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, c), 0));
		}
		hi = lo;
		if ((as3_streq(RegExp_peek((RegExp *)self), "-") && !as3_streq(as3_str_charAt(AS3_NN(const char *, self->_s), (Number)(((int64_t)self->_p + 1))), "]")) && (((int64_t)self->_p + 1) < as3_strlen(AS3_NN(const char *, self->_s)))) {
			self->_p++;
			c2 = as3_str_charAt(AS3_NN(const char *, self->_s), self->_p++);
			hi = AS3_INT(any_to_num((as3_streq(c2, "\\") ? List_get(RegExp_parseEscape((RegExp *)self, true), 1) : any_num(as3_str_charCodeAt(AS3_NN(const char *, c2), 0)))));
		}
		List_pushAll(AS3_NN(As3List *, ranges), 2, (Any[]){any_num(lo), any_num(hi)});
	}
	self->_p++;
	/* ] */
	return LIST(any_num(3), any_obj(ranges), any_bool(negate));
	return NULL;
}

As3List *RegExp_complement(As3List *r)
{
	As3List *out = NULL;
	int32_t from = 0;
	As3List *sorted = NULL;
	int32_t i = 0;
	out = List_new();
	from = 0;
	sorted = List_new();
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, r)->length); i += 2) {
		List_push(AS3_NN(As3List *, sorted), any_obj(LIST(List_get(r, i), List_get(r, (int32_t)(uint32_t)(((int64_t)i + 1))))));
	}
	List_sortOn(AS3_NN(As3List *, sorted), 2, any_str("0"), any_num(Array_NUMERIC));
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, sorted)->length); i++) {
		if (any_to_num(dyn_index_in(&RegExp_class, List_get(sorted, i), any_num(0))) > from) {
			List_pushAll(AS3_NN(As3List *, out), 2, (Any[]){any_num(from), any_num((any_to_num(dyn_index_in(&RegExp_class, List_get(sorted, i), any_num(0))) - 1))});
		}
		from = AS3_INT(Math_max(from, any_to_num(any_add(dyn_index_in(&RegExp_class, List_get(sorted, i), any_num(1)), any_num(1)))));
	}
	List_pushAll(AS3_NN(As3List *, out), 2, (Any[]){any_num(from), any_num(0xFFFF)});
	return out;
	return NULL;
}

/* ---- matcher ------------------------------------------------------------------------------ */
int32_t RegExp_fold(int32_t c)
{
	if ((c >= 65) && (c <= 90)) {
		return (int32_t)(uint32_t)(((int64_t)c + 32));
	}
	if (((c >= 192) && (c <= 222)) && (c != 215)) {
		return (int32_t)(uint32_t)(((int64_t)c + 32));
	}
	return c;
	return 0;
}

bool RegExp_inClass(RegExp *self, As3List *node, int32_t c)
{
	As3List *r = NULL;
	bool hit = false;
	int32_t i = 0;
	int32_t f = 0;
	int32_t u = 0;
	AS3_SELF(self);
	r = ((As3List *)List_getObj(node, 1));
	hit = false;
	for (i = 0; ((int64_t)i < (int64_t)(AS3_NN(As3List *, r)->length)) && !hit; i += 2) {
		if ((c >= any_to_num(List_get(r, i))) && (c <= any_to_num(List_get(r, (int32_t)(uint32_t)(((int64_t)i + 1)))))) {
			hit = true;
		} else if (self->ignoreCase) {
			f = RegExp_fold(c);
			u = AS3_INT(((((c >= 97) && (c <= 122))) ? (Number)(((int64_t)c - 32)) : c));
			if ((((f >= any_to_num(List_get(r, i))) && (f <= any_to_num(List_get(r, (int32_t)(uint32_t)(((int64_t)i + 1))))))) || (((u >= any_to_num(List_get(r, i))) && (u <= any_to_num(List_get(r, (int32_t)(uint32_t)(((int64_t)i + 1)))))))) {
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
		return AS3_INT((((any_eq(any_num(c), List_get(node, 1)) || ((self->ignoreCase && (_t1 = RegExp_fold(c), (_t1 == RegExp_fold(AS3_INT(any_to_num(List_get(node, 1)))))))))) ? (Number)(((int64_t)pos + 1)) : (-1)));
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
	if ((int64_t)_env->i >= (int64_t)(AS3_NN(As3List *, _env->seq)->length)) {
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
		cap = ((As3List *)any_to_obj(dyn_index_in(&RegExp_class, any_obj(self->_caps), List_get(node, 1))));
		if ((cap == NULL) || (any_to_num(List_get(cap, 0)) < 0)) {
			return RegExp_matchSeq((RegExp *)self, _env->seq, (int32_t)(uint32_t)(((int64_t)_env->i + 1)), pos, _env->next);
		}
		text = as3_str_substring(AS3_NN(const char *, self->_s), any_to_num(List_get(cap, 0)), any_to_num(List_get(cap, 1)));
		here = as3_str_substr(AS3_NN(const char *, self->_s), pos, as3_strlen(AS3_NN(const char *, text)));
		if (self->ignoreCase ? !as3_streq(as3_str_toLowerCase(AS3_NN(const char *, here)), as3_str_toLowerCase(AS3_NN(const char *, text))) : !as3_streq(here, text)) {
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
		for (a = 0; ((int64_t)a < (int64_t)(AS3_NN(As3List *, alts)->length)) && !found; a++) {
			if (RegExp_matchSeq((RegExp *)self, ((As3List *)List_getObj(alts, a)), 0, _env->pos, any_fn4(_env, (void *)RegExp_fn3, RegExp_fn3_thunk, 1)) >= 0) {
				found = true;
			}
		}
		if (look == 2) {
			AS3_STORE_WB(As3List *, self->_caps, saved);
		}
		if (found != ((look == 1))) {
			AS3_STORE_WB(As3List *, self->_caps, saved);
			return (-1);
		}
		return AS3_INT(any_to_num(any_callv(_env->next, 1, (Any[]){any_num(_env->pos)})));
	}
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, alts)->length); i++) {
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
	min = AS3_INT(any_to_num(List_get(_env->node, 2)));
	max = AS3_INT(any_to_num(List_get(_env->node, 3)));
	greedy = any_to_bool(List_get(_env->node, 4));
	AS3_STORE_WB(RegExp *, _env->self_, self);
	canMore = ((((max < 0) || (_env->count < max))) && (_env->pos != lastPos));
	/* an empty step does not repeat */
	more = any_fn4(_env, (void *)RegExp_fn5, RegExp_fn5_thunk, 0);
	if (_env->count < min) {
		return ((((max < 0) || (_env->count < max))) ? RegExp_matchSeq((RegExp *)_env->self_, LIST(List_get(_env->node, 1)), 0, _env->pos, any_fn4(_env, (void *)RegExp_fn7, RegExp_fn7_thunk, 1)) : (-1));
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

As3List *RegExp_copyCaps(RegExp *self)
{
	As3List *c = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	c = List_new();
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, self->_caps)->length); i++) {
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
	AS3_STORE_WB(const char *, self->_s, s);
	for (start = from; start <= as3_strlen(AS3_NN(const char *, s)); start++) {
		AS3_STORE_WB(As3List *, self->_caps, List_new());
		for (g = 0; g <= self->_groups; g++) {
			List_push(AS3_NN(As3List *, self->_caps), any_obj(NULL));
		}
		end = (-1);
		for (a = 0; ((int64_t)a < (int64_t)(AS3_NN(As3List *, self->_tree)->length)) && (end < 0); a++) {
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
		self->lastIndex = AS3_INT(any_to_num(((any_eq(List_get(m, 1), List_get(m, 0)) && any_eq(List_get(m, 1), any_num(from))) ? List_get(m, 1) : List_get(m, 1))));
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
		return (any_is_null(one) ? NULL : ((As3List *)any_to_obj(one)));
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
	return (((int64_t)(AS3_NN(As3List *, all)->length) == (int64_t)0) ? NULL : all);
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
	static As3DynSite _ds1;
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
			out = AS3_CAT(out, any_String(dyn_callv_site(&_ds1, &RegExp_class, (repl), "apply", 2, (Any[]){any_obj(NULL), any_obj(args)})));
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
			if ((((((int64_t)i + 2) < as3_strlen(AS3_NN(const char *, t))) && (as3_str_compare(as3_str_charAt(AS3_NN(const char *, t), (Number)(((int64_t)i + 2))), "0") >= 0)) && (as3_str_compare(as3_str_charAt(AS3_NN(const char *, t), (Number)(((int64_t)i + 2))), "9") <= 0)) && ((int64_t)(AS3_INT(as3_str_num(as3_str_substr(AS3_NN(const char *, t), (Number)(((int64_t)i + 1)), 2)))) < (int64_t)(AS3_NN(As3List *, r)->length))) {
				n = AS3_INT(as3_str_num(as3_str_substr(AS3_NN(const char *, t), (Number)(((int64_t)i + 1)), 2)));
				len = 2;
			}
			if ((n > 0) && ((int64_t)n < (int64_t)(AS3_NN(As3List *, r)->length))) {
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
As3List *RegExp_stringSplit(const char *s, RegExp *re, uint32_t limit)
{
	static As3DynSite _ds1;
	As3List *out = NULL;
	int32_t last = 0;
	int32_t from = 0;
	As3List *m = NULL;
	int32_t g = 0;
	out = List_new();
	if (as3_strlen(AS3_NN(const char *, s)) == 0) {
		return ((RegExp_run((RegExp *)re, s, 0) != NULL) ? List_new() : LIST(any_str("")));
	}
	last = 0;
	from = 0;
	while ((from < as3_strlen(AS3_NN(const char *, s))) && (AS3_NN(As3List *, out)->length < limit)) {
		m = RegExp_run((RegExp *)re, s, from);
		if ((m == NULL) || (any_to_num(List_get(m, 0)) >= as3_strlen(AS3_NN(const char *, s)))) {
			break;
		}
		if (any_eq(List_get(m, 1), List_get(m, 0)) && any_eq(List_get(m, 0), any_num(last))) {
			from = AS3_INT(any_to_num(any_add(List_get(m, 0), any_num(1))));
			continue;
		}
		List_push(AS3_NN(As3List *, out), any_str(as3_str_substring(AS3_NN(const char *, s), last, any_to_num(List_get(m, 0)))));
		for (g = 1; (g < any_to_num(dyn_get_site(&_ds1, &RegExp_class, List_get(m, 2), "length"))) && (AS3_NN(As3List *, out)->length < limit); g++) {
			List_push(AS3_NN(As3List *, out), (any_is_null(dyn_index_in(&RegExp_class, List_get(m, 2), any_num(g))) ? ANY_UNDEF : any_str(as3_str_substring(AS3_NN(const char *, s), any_to_num(dyn_index_in(&RegExp_class, dyn_index_in(&RegExp_class, List_get(m, 2), any_num(g)), any_num(0))), any_to_num(dyn_index_in(&RegExp_class, dyn_index_in(&RegExp_class, List_get(m, 2), any_num(g)), any_num(1)))))));
		}
		last = AS3_INT(any_to_num(List_get(m, 1)));
		from = AS3_INT(any_to_num(((any_to_num(List_get(m, 1)) > any_to_num(List_get(m, 0))) ? List_get(m, 1) : any_add(List_get(m, 1), any_num(1)))));
	}
	if (AS3_NN(As3List *, out)->length < limit) {
		List_push(AS3_NN(As3List *, out), any_str(as3_str_substring(AS3_NN(const char *, s), last, 0x7fffffff)));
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
	RegExp *self = _penv->self;
	(void)self;
	RegExp_fn5_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = _penv;
	_env->self = self;
	return RegExp_matchSeq((RegExp *)_penv->self_, LIST(List_get(_penv->node, 1)), 0, _penv->pos, any_fn4(_env, (void *)RegExp_fn6, RegExp_fn6_thunk, 1));
	return 0;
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
	return 0;
}

static Any RegExp_fn8_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	return any_num(RegExp_fn8(_penv, (argc > 0 ? AS3_INT(any_to_num(argv[0])) : AS3_INT(any_to_num(ANY_UNDEF)))));
}

