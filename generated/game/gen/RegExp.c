/* RegExp.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */

static const Number _table1[756] = {
	256, 302, 1, 0, 304, 304, 0, (-199), 306, 310, 1, 0, 313, 327, 2, 0,
	330, 374, 1, 0, 376, 376, 0, (-121), 377, 381, 2, 0, 383, 383, 0, (-268),
	385, 385, 0, 210, 386, 388, 1, 0, 390, 390, 0, 206, 391, 391, 2, 0,
	393, 394, 0, 205, 395, 395, 2, 0, 398, 398, 0, 79, 399, 399, 0, 202,
	400, 400, 0, 203, 401, 401, 2, 0, 403, 403, 0, 205, 404, 404, 0, 207,
	406, 406, 0, 211, 407, 407, 0, 209, 408, 408, 1, 0, 412, 412, 0, 211,
	413, 413, 0, 213, 415, 415, 0, 214, 416, 420, 1, 0, 422, 422, 0, 218,
	423, 423, 2, 0, 425, 425, 0, 218, 428, 428, 1, 0, 430, 430, 0, 218,
	431, 431, 2, 0, 433, 434, 0, 217, 435, 437, 2, 0, 439, 439, 0, 219,
	440, 440, 1, 0, 444, 444, 1, 0, 452, 452, 0, 2, 453, 453, 2, 0,
	455, 455, 0, 2, 456, 456, 1, 0, 458, 458, 0, 2, 459, 475, 2, 0,
	478, 494, 1, 0, 497, 497, 0, 2, 498, 500, 1, 0, 502, 502, 0, (-97),
	503, 503, 0, (-56), 504, 542, 1, 0, 544, 544, 0, (-130), 546, 562, 1, 0,
	570, 570, 0, 10795, 571, 571, 2, 0, 573, 573, 0, (-163), 574, 574, 0, 10792,
	577, 577, 2, 0, 579, 579, 0, (-195), 580, 580, 0, 69, 581, 581, 0, 71,
	582, 590, 1, 0, 837, 837, 0, 116, 880, 882, 1, 0, 886, 886, 1, 0,
	895, 895, 0, 116, 902, 902, 0, 38, 904, 906, 0, 37, 908, 908, 0, 64,
	910, 911, 0, 63, 913, 929, 0, 32, 931, 939, 0, 32, 962, 962, 1, 0,
	975, 975, 0, 8, 976, 976, 0, (-30), 977, 977, 0, (-25), 981, 981, 0, (-15),
	982, 982, 0, (-22), 984, 1006, 1, 0, 1008, 1008, 0, (-54), 1009, 1009, 0, (-48),
	1012, 1012, 0, (-60), 1013, 1013, 0, (-64), 1015, 1015, 2, 0, 1017, 1017, 0, (-7),
	1018, 1018, 1, 0, 1021, 1023, 0, (-130), 1024, 1039, 0, 80, 1040, 1071, 0, 32,
	1120, 1152, 1, 0, 1162, 1214, 1, 0, 1216, 1216, 0, 15, 1217, 1229, 2, 0,
	1232, 1326, 1, 0, 1329, 1366, 0, 48, 4256, 4293, 0, 7264, 4295, 4295, 0, 7264,
	4301, 4301, 0, 7264, 5112, 5117, 0, (-8), 7296, 7296, 0, (-6222), 7297, 7297, 0, (-6221),
	7298, 7298, 0, (-6212), 7299, 7300, 0, (-6210), 7301, 7301, 0, (-6211), 7302, 7302, 0, (-6204),
	7303, 7303, 0, (-6180), 7304, 7304, 0, 35267, 7305, 7305, 2, 0, 7312, 7354, 0, (-3008),
	7357, 7359, 0, (-3008), 7680, 7828, 1, 0, 7835, 7835, 0, (-58), 7840, 7934, 1, 0,
	7944, 7951, 0, (-8), 7960, 7965, 0, (-8), 7976, 7983, 0, (-8), 7992, 7999, 0, (-8),
	8008, 8013, 0, (-8), 8025, 8025, 0, (-8), 8027, 8027, 0, (-8), 8029, 8029, 0, (-8),
	8031, 8031, 0, (-8), 8040, 8047, 0, (-8), 8120, 8121, 0, (-8), 8122, 8123, 0, (-74),
	8126, 8126, 0, (-7173), 8136, 8139, 0, (-86), 8152, 8153, 0, (-8), 8154, 8155, 0, (-100),
	8168, 8169, 0, (-8), 8170, 8171, 0, (-112), 8172, 8172, 0, (-7), 8184, 8185, 0, (-128),
	8186, 8187, 0, (-126), 8486, 8486, 0, (-7517), 8490, 8490, 0, (-8383), 8491, 8491, 0, (-8262),
	8498, 8498, 0, 28, 8544, 8559, 0, 16, 8579, 8579, 2, 0, 9398, 9423, 0, 26,
	11264, 11311, 0, 48, 11360, 11360, 1, 0, 11362, 11362, 0, (-10743), 11363, 11363, 0, (-3814),
	11364, 11364, 0, (-10727), 11367, 11371, 2, 0, 11373, 11373, 0, (-10780), 11374, 11374, 0, (-10749),
	11375, 11375, 0, (-10783), 11376, 11376, 0, (-10782), 11378, 11378, 1, 0, 11381, 11381, 2, 0,
	11390, 11391, 0, (-10815), 11392, 11490, 1, 0, 11499, 11501, 2, 0, 11506, 11506, 1, 0,
	42560, 42604, 1, 0, 42624, 42650, 1, 0, 42786, 42798, 1, 0, 42802, 42862, 1, 0,
	42873, 42875, 2, 0, 42877, 42877, 0, (-35332), 42878, 42886, 1, 0, 42891, 42891, 2, 0,
	42893, 42893, 0, (-42280), 42896, 42898, 1, 0, 42902, 42920, 1, 0, 42922, 42922, 0, (-42308),
	42923, 42923, 0, (-42319), 42924, 42924, 0, (-42315), 42925, 42925, 0, (-42305), 42926, 42926, 0, (-42308),
	42928, 42928, 0, (-42258), 42929, 42929, 0, (-42282), 42930, 42930, 0, (-42261), 42931, 42931, 0, 928,
	42932, 42946, 1, 0, 42948, 42948, 0, (-48), 42949, 42949, 0, (-42307), 42950, 42950, 0, (-35384),
	42951, 42953, 2, 0, 42955, 42955, 0, (-42343), 42956, 42956, 1, 0, 42960, 42960, 1, 0,
	42966, 42970, 1, 0, 42972, 42972, 0, (-42561), 42997, 42997, 2, 0, 43888, 43967, 0, (-38864),
	65313, 65338, 0, 32,
};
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

As3List *RegExp_FOLD;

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

RegExp *RegExp_new(Any re, const char *flags)
{
	if (!RegExp_inited)
		RegExp_static_init();
	RegExp *self = as3_alloc_class_obj(sizeof *self);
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
		/* Flash: no flags when one RegExp is made from another (Error #1100) */
		if ((flags != NULL) && !as3_streq(flags, "")) {
			as3_throw(any_obj(Error_new("Error #1100: Cannot supply flags when constructing one RegExp from another.", 1100)));
		}
		_t1 = AS3_NN(RegExp *, r)->source, RegExp_init((RegExp *)self, _t1, RegExp_flagText((RegExp *)r));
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
	AS3_STORE_FIELD(const char *, self, self->source, pattern);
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
	AS3_STORE_FIELD(const char *, self, self->_s, src);
	AS3_STORE_FIELD(As3List *, self, self->_tree, RegExp_parseAlternatives((RegExp *)self));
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
			/* no ">": the pattern is broken; go to its end (with -1 the position went back to 0 */
			/* and the whole parse began again for ever) */
			self->_p = AS3_INT(((gt >= 0) ? (Number)(((int64_t)gt + 1)) : as3_strlen(AS3_NN(const char *, self->_s))));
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
	/* \s: ECMA-262 (3rd ed.) WhiteSpace + LineTerminator: TAB VT FF SP NBSP BOM, */
	/* every other Unicode space separator (<USP>, e.g. U+2003) and the line ends */
	if (as3_streq(e, "s")) {
		return LIST(any_num(9), any_num(13), any_num(32), any_num(32), any_num(160), any_num(160), any_num(0x1680), any_num(0x1680), any_num(0x2000), any_num(0x200A), any_num(0x2028), any_num(0x2029), any_num(0x202F), any_num(0x202F), any_num(0x205F), any_num(0x205F), any_num(0x3000), any_num(0x3000), any_num(0xFEFF), any_num(0xFEFF));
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
	const char *nc = NULL;
	const char *up = NULL;
	const char *oct = NULL;
	int32_t need = 0;
	const char *hx = NULL;
	bool isHex = false;
	int32_t h = 0;
	const char *hc = NULL;
	As3List *r = NULL;
	const char *n = NULL;
	Any _t1;
	AS3_SELF(self);
	e = as3_str_charAt(AS3_NN(const char *, self->_s), self->_p++);
	if (as3_streq(e, "c")) {
		/* \cA: the control character (ECMA-262 CharacterEscape: ControlLetter) */
		if (self->_p < as3_strlen(AS3_NN(const char *, self->_s))) {
			nc = as3_str_charAt(AS3_NN(const char *, self->_s), self->_p);
			up = as3_str_toUpperCase(AS3_NN(const char *, nc));
			if ((as3_str_compare(up, "A") >= 0) && (as3_str_compare(up, "Z") <= 0)) {
				self->_p++;
				return LIST(any_num(1), any_num(as3_mod(as3_str_charCodeAt(AS3_NN(const char *, up), 0), 32)));
			}
			if (inClass && (((((as3_str_compare(nc, "0") >= 0) && (as3_str_compare(nc, "9") <= 0))) || as3_streq(nc, "_")))) {
				self->_p++;
				return LIST(any_num(1), any_num((AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, nc), 0)) & 31)));
			}
		}
		/* not a control escape: the backslash and the c are two literal characters (Ruffle/Flash) */
		self->_p--;
		return LIST(any_num(1), any_num(92));
	}
	if (as3_streq(e, "0")) {
		/* \0 and up to two more octal digits (ES3 legacy DecimalEscape): \012 is the line feed */
		oct = "0";
		while ((((as3_strlen(AS3_NN(const char *, oct)) < 3) && !(RegExp_atEnd((RegExp *)self))) && (as3_str_compare(RegExp_peek((RegExp *)self), "0") >= 0)) && (as3_str_compare(RegExp_peek((RegExp *)self), "7") <= 0)) {
			oct = AS3_CAT(oct, as3_str_charAt(AS3_NN(const char *, self->_s), self->_p++));
		}
		return LIST(any_num(1), any_num(parseIntRadix(oct, 8)));
	}
	if (as3_streq(e, "x") || as3_streq(e, "u")) {
		/* \xHH / \uHHHH; an incomplete one is an identity escape: x / u, then the text as it is */
		/* (Ruffle regress, non-unicode mode) */
		need = (as3_streq(e, "x") ? 2 : 4);
		hx = as3_str_substr(AS3_NN(const char *, self->_s), self->_p, need);
		isHex = (as3_strlen(AS3_NN(const char *, hx)) == need);
		for (h = 0; (h < as3_strlen(AS3_NN(const char *, hx))) && isHex; h++) {
			hc = as3_str_toLowerCase(AS3_NN(const char *, as3_str_charAt(AS3_NN(const char *, hx), h)));
			isHex = ((((as3_str_compare(hc, "0") >= 0) && (as3_str_compare(hc, "9") <= 0))) || (((as3_str_compare(hc, "a") >= 0) && (as3_str_compare(hc, "f") <= 0))));
		}
		if (isHex) {
			self->_p += need;
			return LIST(any_num(1), any_num(parseIntRadix(hx, 16)));
		}
		return LIST(any_num(1), any_num(as3_str_charCodeAt(AS3_NN(const char *, e), 0)));
	}
	r = RegExp_classEscape((RegExp *)self, as3_str_toLowerCase(AS3_NN(const char *, e)));
	if (r != NULL) {
		return (_t1 = any_obj(r), LIST(any_num(3), _t1, any_bool(!as3_streq(e, as3_str_toLowerCase(AS3_NN(const char *, e))))));
	}
	/* \b is the backspace character inside a class, a word boundary outside (ECMA-262 15.10.2.19) */
	if (as3_streq(e, "b")) {
		return (inClass ? LIST(any_num(1), any_num(8)) : LIST(any_num(6)));
	}
	if (!inClass) {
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
	/* an empty class is allowed: [] matches nothing, [^] any character (ECMA-262 15.10.2.11); */
	/* the first ] closes it too (it was read as a member: /[]/ matched a ]) */
	while (!(RegExp_atEnd((RegExp *)self)) && !as3_streq(RegExp_peek((RegExp *)self), "]")) {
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

int32_t RegExp_fold(int32_t c)
{
	int32_t lo = 0;
	int32_t hi = 0;
	int32_t mid = 0;
	int32_t at = 0;
	int32_t k = 0;
	if ((c >= 65) && (c <= 90)) {
		return (int32_t)(uint32_t)(((int64_t)c + 32));
	}
	if (((c >= 192) && (c <= 222)) && (c != 215)) {
		return (int32_t)(uint32_t)(((int64_t)c + 32));
	}
	if (c < 0x100) {
		return c;
	}
	lo = 0;
	hi = (int32_t)(uint32_t)(((int64_t)(AS3_INT(((Number)(AS3_NN(As3List *, RegExp_FOLD)->length) / 4))) - 1));
	while (lo <= hi) {
		mid = AS3_SAR((int32_t)(uint32_t)((((int64_t)lo + hi))), 1);
		at = AS3_INT(((Number)mid * 4));
		if (c < any_to_num(List_get(RegExp_FOLD, at))) {
			hi = (int32_t)(uint32_t)(((int64_t)mid - 1));
		} else if (c > any_to_num(List_get(RegExp_FOLD, (int32_t)(uint32_t)(((int64_t)at + 1))))) {
			lo = (int32_t)(uint32_t)(((int64_t)mid + 1));
		} else {
			k = AS3_INT(any_to_num(List_get(RegExp_FOLD, (int32_t)(uint32_t)(((int64_t)at + 2)))));
			if (k == 1) {
				return (((c & (~1))) | 1);
			}
			if (k == 2) {
				return ((int32_t)(uint32_t)((((int64_t)c + 1))) & (~1));
			}
			return AS3_INT(any_to_num(any_add(any_num(c), List_get(RegExp_FOLD, (int32_t)(uint32_t)(((int64_t)at + 3))))));
		}
	}
	return c;
	return 0;
}

/* ignoreCase, two strings: each character folded (a backreference: ECMA-262 canonicalization) */
bool RegExp_sameFolded(const char *a, const char *b)
{
	int32_t i = 0;
	int32_t _t1;
	if (as3_strlen(AS3_NN(const char *, a)) != as3_strlen(AS3_NN(const char *, b))) {
		return false;
	}
	for (i = 0; i < as3_strlen(AS3_NN(const char *, a)); i++) {
		if (_t1 = RegExp_fold(AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, a), i))), (_t1 != RegExp_fold(AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, b), i))))) {
			return false;
		}
	}
	return true;
	return false;
}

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
	for (i = 0; ((int64_t)i < (int64_t)(AS3_NN(As3List *, r)->length)) && !hit; i += 2) {
		if ((c >= any_to_num(List_get(r, i))) && (c <= any_to_num(List_get(r, (int32_t)(uint32_t)(((int64_t)i + 1)))))) {
			hit = true;
		} else if (self->ignoreCase) {
			f = RegExp_fold(c);
			/* the upper form of c too: a class written with capitals ([É]) and c lower case */
			u = AS3_INT((((c >= 97) && (c <= 122)) ? (Number)(((int64_t)c - 32)) : (((((c >= 224) && (c <= 254)) && (c != 247)) ? (Number)(((int64_t)c - 32)) : c))));
			/* and the range's own folded ends (Latin Extended-A: [Ā] takes ā), only when the range */
			/* folds as a whole (the same width): [@-Z] folds to 64..122, which would take [ \ ] ^ _ ` */
			lo = RegExp_fold(AS3_INT(any_to_num(List_get(r, i))));
			hi = RegExp_fold(AS3_INT(any_to_num(List_get(r, (int32_t)(uint32_t)(((int64_t)i + 1))))));
			whole = (((int64_t)hi - lo) == (any_to_num(List_get(r, (int32_t)(uint32_t)(((int64_t)i + 1)))) - any_to_num(List_get(r, i))));
			if (((((f >= any_to_num(List_get(r, i))) && (f <= any_to_num(List_get(r, (int32_t)(uint32_t)(((int64_t)i + 1))))))) || (((u >= any_to_num(List_get(r, i))) && (u <= any_to_num(List_get(r, (int32_t)(uint32_t)(((int64_t)i + 1)))))))) || (((whole && (f >= lo)) && (f <= hi)))) {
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
		if (self->ignoreCase ? !(RegExp_sameFolded(here, text)) : !as3_streq(here, text)) {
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
			AS3_STORE_FIELD(As3List *, self, self->_caps, saved);
		}
		if (found != ((look == 1))) {
			AS3_STORE_FIELD(As3List *, self, self->_caps, saved);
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
		for (k2 = 0; (int64_t)k2 < (int64_t)(AS3_NN(As3List *, _env->mine)->length); k2++) {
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
		for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, alts)->length); i++) {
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
	AS3_STORE_FIELD(const char *, self, self->_s, s);
	for (start = from; start <= as3_strlen(AS3_NN(const char *, s)); start++) {
		AS3_STORE_FIELD(As3List *, self, self->_caps, List_new());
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
			out = AS3_CAT(out, any_String(dyn_callv_site(&_dx4, &RegExp_class, (repl), "apply", 2, (Any[]){any_obj(NULL), any_obj(args)})));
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
		for (g = 1; (g < any_to_num(dyn_get_site(&_dx5, &RegExp_class, List_get(m, 2), "length"))) && (AS3_NN(As3List *, out)->length < limit); g++) {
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

bool RegExp_inited;
void RegExp_static_init(void)
{
	if (RegExp_inited)
		return;
	RegExp_inited = true;
	RegExp_FOLD = List_ofNums(_table1, 756);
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
	for (k = 0; (int64_t)k < (int64_t)(AS3_NN(As3List *, _penv->mine)->length); k++) {
		dyn_index_set_in(&RegExp_class, any_obj(AS3_NN(RegExp *, _penv->self_)->_caps), List_get(_penv->mine, k), any_obj(NULL));
	}
	r = RegExp_matchSeq((RegExp *)_penv->self_, LIST(List_get(_penv->node, 1)), 0, _penv->pos, any_fn4(_env, (void *)RegExp_fn6, RegExp_fn6_thunk, 1));
	if (r < 0) {
		AS3_STORE_WB(As3List *, AS3_NN(RegExp *, _penv->self_)->_caps, saved);
	}
	return r;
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

