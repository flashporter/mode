/* RegExpParser.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef RegExpParser_gcRefs[] = {
	{(uint16_t)offsetof(RegExpParser, tree), 0},
	{(uint16_t)offsetof(RegExpParser, _pattern), 0},
};
const As3Class RegExpParser_class = {
	"RegExpParser", NULL, NULL,
	.gcRefs = RegExpParser_gcRefs,
	.gcRefCount = 2,
};

RegExpParser *RegExpParser_new(const char *pattern, bool extended)
{
	RegExpParser *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &RegExpParser_class;
	RegExpParser_fields((RegExpParser *)self);
	RegExpParser_ctor(self, pattern, extended);
	return self;
}

void RegExpParser_ctor(RegExpParser *self, const char *pattern, bool extended)
{
	AS3_STORE_FIELD(const char *, self, self->_pattern, (extended ? RegExpParser_stripExtended(pattern) : pattern));
	AS3_STORE_FIELD(As3List *, self, self->tree, RegExpParser_parseAlternatives((RegExpParser *)self));
}

/* x: white space and # comments outside classes are not part of the pattern */
const char *RegExpParser_stripExtended(const char *src)
{
	const char *out = NULL;
	bool inClass = false;
	int32_t i = 0;
	const char *c = NULL;
	As3StrOwn out_own = {0};
	out = "";
	inClass = false;
	for (i = 0; i < as3_strlen(AS3_NN(const char *, src)); i++) {
		c = as3_str_charAt(AS3_NN(const char *, src), i);
		if (as3_streq(c, "\\")) {
			out = AS3_CAT_OWN(&out_own, out, AS3_CAT(c, as3_str_charAt(AS3_NN(const char *, src), (Number)(((int64_t)i + 1)))));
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
		out = AS3_CAT_OWN(&out_own, out, c);
	}
	return out;
	return NULL;
}

const char *RegExpParser_peek(RegExpParser *self)
{
	AS3_SELF(self);
	return as3_str_charAt(AS3_NN(const char *, self->_pattern), self->_p);
	return NULL;
}

bool RegExpParser_atEnd(RegExpParser *self)
{
	AS3_SELF(self);
	return (self->_p >= as3_strlen(AS3_NN(const char *, self->_pattern)));
	return false;
}

As3List *RegExpParser_parseAlternatives(RegExpParser *self)
{
	As3List *alts = NULL;
	AS3_SELF(self);
	alts = LIST(any_obj(RegExpParser_parseSequence((RegExpParser *)self)));
	while (!(RegExpParser_atEnd((RegExpParser *)self)) && as3_streq(RegExpParser_peek((RegExpParser *)self), "|")) {
		self->_p++;
		List_push(AS3_NN(As3List *, alts), any_obj(RegExpParser_parseSequence((RegExpParser *)self)));
	}
	return alts;
	return NULL;
}

As3List *RegExpParser_parseSequence(RegExpParser *self)
{
	As3List *seq = NULL;
	As3List *atom = NULL;
	AS3_SELF(self);
	seq = List_new();
	while (((!(RegExpParser_atEnd((RegExpParser *)self)) && !as3_streq(RegExpParser_peek((RegExpParser *)self), "|")) && !as3_streq(RegExpParser_peek((RegExpParser *)self), ")"))) {
		atom = RegExpParser_parseAtom((RegExpParser *)self);
		if (atom == NULL) {
			continue;
		}
		List_push(AS3_NN(As3List *, seq), any_obj(RegExpParser_parseQuantifier((RegExpParser *)self, atom)));
	}
	return seq;
	return NULL;
}

As3List *RegExpParser_parseQuantifier(RegExpParser *self, As3List *atom)
{
	const char *c = NULL;
	int32_t min = 0;
	int32_t max = 0;
	int32_t close = 0;
	const char *body = NULL;
	As3List *parts = NULL;
	bool greedy = false;
	AS3_SELF(self);
	if (RegExpParser_atEnd((RegExpParser *)self)) {
		return atom;
	}
	c = RegExpParser_peek((RegExpParser *)self);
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
		close = as3_str_indexOf(AS3_NN(const char *, self->_pattern), "}", self->_p);
		body = ((close > 0) ? as3_str_substring(AS3_NN(const char *, self->_pattern), (Number)(((int64_t)self->_p + 1)), close) : "");
		if ((close > 0) && RegExpParser_isCount(body)) {
			parts = as3_str_split(AS3_NN(const char *, body), ",", 0x7fffffff);
			min = AS3_INT(any_to_num(List_get(parts, 0)));
			max = (((int64_t)(List_length(AS3_NN(As3List *, parts))) == (int64_t)1) ? min : ((as3_streq(any_to_str(List_get(parts, 1)), "") ? (-1) : AS3_INT(any_to_num(List_get(parts, 1))))));
			self->_p = (int32_t)(uint32_t)(((int64_t)close + 1));
		}
	}
	if (min == (-2)) {
		return atom;
	}
	greedy = true;
	if (!(RegExpParser_atEnd((RegExpParser *)self)) && as3_streq(RegExpParser_peek((RegExpParser *)self), "?")) {
		greedy = false;
		self->_p++;
	}
	return LIST(any_num(10), any_obj(atom), any_num(min), any_num(max), any_bool(greedy));
	return NULL;
}

/* "3", "3,", "3,5" (the inside of a {n,m} quantifier) */
bool RegExpParser_isCount(const char *b)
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

As3List *RegExpParser_parseAtom(RegExpParser *self)
{
	const char *c = NULL;
	int32_t look = 0;
	int32_t capture = 0;
	int32_t gt = 0;
	As3List *alts = NULL;
	AS3_SELF(self);
	c = as3_str_charAt(AS3_NN(const char *, self->_pattern), self->_p++);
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
		return RegExpParser_parseClass((RegExpParser *)self);
	}
	if (as3_streq(c, "(")) {
		look = 0;
		capture = (-1);
		if (as3_streq(as3_str_substr(AS3_NN(const char *, self->_pattern), self->_p, 2), "?:")) {
			self->_p += 2;
		} else if (as3_streq(as3_str_substr(AS3_NN(const char *, self->_pattern), self->_p, 2), "?=")) {
			self->_p += 2;
			look = 1;
		} else if (as3_streq(as3_str_substr(AS3_NN(const char *, self->_pattern), self->_p, 2), "?!")) {
			self->_p += 2;
			look = 2;
		} else if (as3_streq(as3_str_substr(AS3_NN(const char *, self->_pattern), self->_p, 2), "?P") || as3_streq(as3_str_substr(AS3_NN(const char *, self->_pattern), self->_p, 2), "?<")) {
			/* named group: (?P<name>...) / (?<name>...) */
			gt = as3_str_indexOf(AS3_NN(const char *, self->_pattern), ">", self->_p);
			/* no ">": the pattern is broken; go to its end (with -1 the position went back to 0 */
			/* and the whole parse began again for ever) */
			self->_p = AS3_INT(((gt >= 0) ? (Number)(((int64_t)gt + 1)) : as3_strlen(AS3_NN(const char *, self->_pattern))));
			capture = ++self->groups;
		} else {
			capture = ++self->groups;
		}
		alts = RegExpParser_parseAlternatives((RegExpParser *)self);
		if ((!(RegExpParser_atEnd((RegExpParser *)self)) && as3_streq(RegExpParser_peek((RegExpParser *)self), ")"))) {
			self->_p++;
		}
		return LIST(any_num(9), any_obj(alts), any_num(capture), any_num(look));
	}
	if (as3_streq(c, "\\")) {
		return RegExpParser_parseEscape((RegExpParser *)self, false);
	}
	return LIST(any_num(1), any_num(as3_str_charCodeAt(AS3_NN(const char *, c), 0)));
	return NULL;
}

As3List *RegExpParser_classEscape(RegExpParser *self, const char *e)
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

int32_t RegExpParser_escapeCode(RegExpParser *self, const char *e)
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
		h = AS3_INT(parseIntRadix(as3_str_substr(AS3_NN(const char *, self->_pattern), self->_p, 2), 16));
		self->_p += 2;
		return h;
	}
	if (as3_streq(e, "u")) {
		u = AS3_INT(parseIntRadix(as3_str_substr(AS3_NN(const char *, self->_pattern), self->_p, 4), 16));
		self->_p += 4;
		return u;
	}
	return AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, e), 0));
	return 0;
}

As3List *RegExpParser_parseEscape(RegExpParser *self, bool inClass)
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
	e = as3_str_charAt(AS3_NN(const char *, self->_pattern), self->_p++);
	if (as3_streq(e, "c")) {
		/* \cA: the control character (ECMA-262 CharacterEscape: ControlLetter) */
		if (self->_p < as3_strlen(AS3_NN(const char *, self->_pattern))) {
			nc = as3_str_charAt(AS3_NN(const char *, self->_pattern), self->_p);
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
		while ((((as3_strlen(AS3_NN(const char *, oct)) < 3) && !(RegExpParser_atEnd((RegExpParser *)self))) && (as3_str_compare(RegExpParser_peek((RegExpParser *)self), "0") >= 0)) && (as3_str_compare(RegExpParser_peek((RegExpParser *)self), "7") <= 0)) {
			oct = AS3_CAT(oct, as3_str_charAt(AS3_NN(const char *, self->_pattern), self->_p++));
		}
		return LIST(any_num(1), any_num(parseIntRadix(oct, 8)));
	}
	if (as3_streq(e, "x") || as3_streq(e, "u")) {
		/* \xHH / \uHHHH; an incomplete one is an identity escape: x / u, then the text as it is */
		/* (Ruffle regress, non-unicode mode) */
		need = (as3_streq(e, "x") ? 2 : 4);
		hx = as3_str_substr(AS3_NN(const char *, self->_pattern), self->_p, need);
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
	r = RegExpParser_classEscape((RegExpParser *)self, as3_str_toLowerCase(AS3_NN(const char *, e)));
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
			while (((!(RegExpParser_atEnd((RegExpParser *)self)) && (as3_str_compare(RegExpParser_peek((RegExpParser *)self), "0") >= 0)) && (as3_str_compare(RegExpParser_peek((RegExpParser *)self), "9") <= 0)) && (AS3_INT(as3_str_num(AS3_CAT(n, RegExpParser_peek((RegExpParser *)self)))) <= self->groups)) {
				n = AS3_CAT(n, as3_str_charAt(AS3_NN(const char *, self->_pattern), self->_p++));
			}
			return LIST(any_num(8), any_num(AS3_INT(as3_str_num(n))));
		}
	}
	return LIST(any_num(1), any_num(RegExpParser_escapeCode((RegExpParser *)self, e)));
	return NULL;
}

As3List *RegExpParser_parseClass(RegExpParser *self)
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
	if (as3_streq(RegExpParser_peek((RegExpParser *)self), "^")) {
		negate = true;
		self->_p++;
	}
	ranges = List_new();
	/* an empty class is allowed: [] matches nothing, [^] any character (ECMA-262 15.10.2.11); */
	/* the first ] closes it too (it was read as a member: /[]/ matched a ]) */
	while (!(RegExpParser_atEnd((RegExpParser *)self)) && !as3_streq(RegExpParser_peek((RegExpParser *)self), "]")) {
		c = as3_str_charAt(AS3_NN(const char *, self->_pattern), self->_p++);
		if (as3_streq(c, "\\")) {
			e = RegExpParser_parseEscape((RegExpParser *)self, true);
			if (any_eq(List_get(e, 0), any_num(3))) {
				if (any_to_bool(List_get(e, 2))) {
					/* \D \W \S inside a class: the complement */
					ranges = List_concat(AS3_NN(As3List *, ranges), any_obj(RegExpParser_complement(((As3List *)List_getObj(e, 1)))));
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
		if ((as3_streq(RegExpParser_peek((RegExpParser *)self), "-") && !as3_streq(as3_str_charAt(AS3_NN(const char *, self->_pattern), (Number)(((int64_t)self->_p + 1))), "]")) && (((int64_t)self->_p + 1) < as3_strlen(AS3_NN(const char *, self->_pattern)))) {
			self->_p++;
			c2 = as3_str_charAt(AS3_NN(const char *, self->_pattern), self->_p++);
			hi = AS3_INT(any_to_num((as3_streq(c2, "\\") ? List_get(RegExpParser_parseEscape((RegExpParser *)self, true), 1) : any_num(as3_str_charCodeAt(AS3_NN(const char *, c2), 0)))));
		}
		List_pushAll(AS3_NN(As3List *, ranges), 2, (Any[]){any_num(lo), any_num(hi)});
	}
	self->_p++;
	/* ] */
	return LIST(any_num(3), any_obj(ranges), any_bool(negate));
	return NULL;
}

As3List *RegExpParser_complement(As3List *r)
{
	As3List *out = NULL;
	int32_t from = 0;
	As3List *sorted = NULL;
	int32_t i = 0;
	out = List_new();
	from = 0;
	sorted = List_new();
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, r))); i += 2) {
		List_push(AS3_NN(As3List *, sorted), any_obj(LIST(List_get(r, i), List_getN(r, (Number)(((int64_t)i + 1))))));
	}
	List_sortOn(AS3_NN(As3List *, sorted), 2, any_str("0"), any_num(Array_NUMERIC));
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, sorted))); i++) {
		if (any_to_num(dyn_index_in(&RegExpParser_class, List_get(sorted, i), any_num(0))) > from) {
			List_pushAll(AS3_NN(As3List *, out), 2, (Any[]){any_num(from), any_num((any_to_num(dyn_index_in(&RegExpParser_class, List_get(sorted, i), any_num(0))) - 1))});
		}
		from = AS3_INT(Math_max(from, any_to_num(any_add(dyn_index_in(&RegExpParser_class, List_get(sorted, i), any_num(1)), any_num(1)))));
	}
	List_pushAll(AS3_NN(As3List *, out), 2, (Any[]){any_num(from), any_num(0xFFFF)});
	return out;
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void RegExpParser_fields(RegExpParser *self)
{
	self->groups = 0;
	self->_p = 0;
}

void RegExpParser_static_init(void)
{
}
