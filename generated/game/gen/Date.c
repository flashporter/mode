/* Date.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */

Number Date_MS_PER_DAY = 86400000;
As3List *Date_DAYS;
As3List *Date_MONTHS;

static const As3GcRef Date_gcRefs[] = {
	{(uint16_t)offsetof(Date, _dyn), 0},
};
const As3Class Date_class = {
	"Date", NULL, NULL,
	.gcRefs = Date_gcRefs,
	.gcRefCount = 1,
};

Date *Date_new(Any yearOrTimevalue, Number month, Number date, Number hour, Number minute, Number second, Number millisecond)
{
	if (!Date_inited)
		Date_static_init();
	Date *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Date_class;
	Date_fields((Date *)self);
	Date_ctor(self, yearOrTimevalue, month, date, hour, minute, second, millisecond);
	return self;
}

void Date_ctor(Date *self, Any yearOrTimevalue, Number month, Number date, Number hour, Number minute, Number second, Number millisecond)
{
	Number y = NAN;
	Number _t1;
	Number _t2;
	/* (by isNaN(month): reading arguments.length here exposed an as3_argc */
	/* quirk in a compound expression - see audit/reports/DATE_AUDIT_2026-12-08.md) */
	if (any_is_null(yearOrTimevalue) && isnan((Number)month)) {
		self->_t = NativeClock_now();
	} else if (isnan((Number)month)) {
		if (any_is_str(yearOrTimevalue)) {
			self->_t = Date_parse(any_String(yearOrTimevalue));
		} else {
			self->_t = Date_timeClip(any_to_num(yearOrTimevalue));
		}
	} else {
		y = any_to_num(yearOrTimevalue);
		if (((y >= 0) && (y <= 99)) && (_t1 = y, (_t1 == as3_floor(y)))) {
			y += 1900;
		}
		self->_t = Date_timeClip((_t2 = Date_makeDay(y, month, date), Date_makeDate(_t2, Date_makeTime(hour, minute, second, millisecond))));
	}
}

/* ---- ECMA-262 15.9.1 ------------------------------------------------------------------------ */
Number Date_floorDiv(Number a, Number b)
{
	return as3_floor(((Number)a / b));
	return NAN;
}

/* ---- ECMA-262 15.9.1 ------------------------------------------------------------------------ */
Number Date_dayNumber(Number t)
{
	return Date_floorDiv(t, Date_MS_PER_DAY);
	return NAN;
}

Number Date_timeWithinDay(Number t)
{
	Number r = NAN;
	r = as3_mod(t, Date_MS_PER_DAY);
	return ((r < 0) ? (r + Date_MS_PER_DAY) : r);
	return NAN;
}

Number Date_daysInYear(Number y)
{
	return (((as3_mod(y, 4) != 0)) ? 365 : (((as3_mod(y, 100) != 0)) ? 366 : (((as3_mod(y, 400) != 0)) ? 365 : 366)));
	return NAN;
}

Number Date_dayFromYear(Number y)
{
	Number _t1;
	Number _t2;
	Number _t3;
	return (_t3 = (_t2 = (_t1 = (365 * ((y - 1970))), (_t1 + Date_floorDiv((y - 1969), 4))), (_t2 - Date_floorDiv((y - 1901), 100))), (_t3 + Date_floorDiv((y - 1601), 400)));
	return NAN;
}

Number Date_timeFromYear(Number y)
{
	Number _t1;
	return (_t1 = Date_MS_PER_DAY, (_t1 * Date_dayFromYear(y)));
	return NAN;
}

Number Date_yearFromTime(Number t)
{
	Number y = NAN;
	y = (as3_floor(((Number)t / ((Date_MS_PER_DAY * 365.2425)))) + 1970);
	while (Date_timeFromYear(y) > t) {
		y--;
	}
	while (Date_timeFromYear((y + 1)) <= t) {
		y++;
	}
	return y;
	return NAN;
}

bool Date_inLeapYear(Number t)
{
	return (Date_daysInYear(Date_yearFromTime(t)) == 366);
	return false;
}

Number Date_dayWithinYear(Number t)
{
	Number _t1;
	return (_t1 = Date_dayNumber(t), (_t1 - Date_dayFromYear(Date_yearFromTime(t))));
	return NAN;
}

int32_t Date_monthStart(int32_t m, bool leap)
{
	As3List *starts = NULL;
	starts = LIST(any_num(0), any_num(31), any_num(59), any_num(90), any_num(120), any_num(151), any_num(181), any_num(212), any_num(243), any_num(273), any_num(304), any_num(334), any_num(365));
	return AS3_INT(any_to_num(any_add(List_get(starts, m), any_num((((leap && (m >= 2)) ? 1 : 0))))));
	return 0;
}

Number Date_monthFromTime(Number t)
{
	Number d = NAN;
	bool leap = false;
	int32_t m = 0;
	Number _t1;
	d = Date_dayWithinYear(t);
	leap = Date_inLeapYear(t);
	for (m = 0; m < 11; m++) {
		if (_t1 = d, (_t1 < Date_monthStart((int32_t)(uint32_t)(((int64_t)m + 1)), leap))) {
			return m;
		}
	}
	return 11;
	return NAN;
}

Number Date_dateFromTime(Number t)
{
	Number _t1;
	int32_t _t2;
	return ((_t1 = Date_dayWithinYear(t), (_t1 - (_t2 = AS3_INT(Date_monthFromTime(t)), Date_monthStart(_t2, Date_inLeapYear(t))))) + 1);
	return NAN;
}

Number Date_weekDay(Number t)
{
	Number w = NAN;
	w = as3_mod(((Date_dayNumber(t) + 4)), 7);
	return ((w < 0) ? (w + 7) : w);
	return NAN;
}

Number Date_hourFromTime(Number t)
{
	return as3_floor(((Number)(Date_timeWithinDay(t)) / 3600000));
	return NAN;
}

Number Date_minFromTime(Number t)
{
	return as3_mod(as3_floor(((Number)(Date_timeWithinDay(t)) / 60000)), 60);
	return NAN;
}

Number Date_secFromTime(Number t)
{
	return as3_mod(as3_floor(((Number)(Date_timeWithinDay(t)) / 1000)), 60);
	return NAN;
}

Number Date_msFromTime(Number t)
{
	return as3_mod(Date_timeWithinDay(t), 1000);
	return NAN;
}

Number Date_makeTime(Number h, Number m, Number s, Number ms)
{
	Number _t1;
	Number _t2;
	Number _t3;
	if (((!(isfinite((Number)h)) || !(isfinite((Number)m))) || !(isfinite((Number)s))) || !(isfinite((Number)ms))) {
		return NAN;
	}
	return (_t3 = (_t2 = (_t1 = ((Number)(AS3_INT(h)) * 3600000), (_t1 + ((Number)(AS3_INT(m)) * 60000))), (_t2 + ((Number)(AS3_INT(s)) * 1000))), (_t3 + AS3_INT(ms)));
	return NAN;
}

Number Date_makeDay(Number year, Number month, Number date)
{
	Number y = NAN;
	Number mn = NAN;
	Number _t1;
	Number _t2;
	int32_t _t3;
	Number _t4;
	if ((!(isfinite((Number)year)) || !(isfinite((Number)month))) || !(isfinite((Number)date))) {
		return NAN;
	}
	year = as3_floor(year);
	month = as3_floor(month);
	y = (_t1 = year, (_t1 + Date_floorDiv(month, 12)));
	mn = as3_mod(month, 12);
	if (mn < 0) {
		mn += 12;
	}
	return ((_t4 = (_t2 = Date_dayFromYear(y), (_t2 + (_t3 = AS3_INT(mn), Date_monthStart(_t3, (Date_daysInYear(y) == 366))))), (_t4 + as3_floor(date))) - 1);
	return NAN;
}

Number Date_makeDate(Number d, Number time_)
{
	return ((d * Date_MS_PER_DAY) + time_);
	return NAN;
}

Number Date_timeClip(Number t)
{
	if (!(isfinite((Number)t)) || (Math_abs(t) > 8.64e15)) {
		return NAN;
	}
	return ((t < 0) ? ceil(t) : as3_floor(t));
	return NAN;
}

/* ---- static ---------------------------------------------------------------------------------- */
Number Date_UTC(Number year, Number month, Number date, Number hour, Number minute, Number second, Number millisecond)
{
	Number _t1;
	Number _t2;
	if (((year >= 0) && (year <= 99)) && (_t1 = year, (_t1 == as3_floor(year)))) {
		year += 1900;
	}
	return Date_timeClip((_t2 = Date_makeDay(year, month, date), Date_makeDate(_t2, Date_makeTime(hour, minute, second, millisecond))));
	return NAN;
}

/* the forms toString / toUTCString write, "YYYY/MM/DD [HH:MM[:SS]]" and "Mon DD YYYY [HH:MM:SS]" */
Number Date_parse(const char *s)
{
	Number yy = NAN;
	Number mo = NAN;
	Number dd = NAN;
	Number hh = NAN;
	Number mm = NAN;
	Number ss = NAN;
	Number ms = NAN;
	Number zone = NAN;
	const char *rest = NULL;
	int32_t plus = 0;
	int32_t minus = 0;
	int32_t zAt = 0;
	int32_t zoneAt = 0;
	const char *timePart = NULL;
	As3List *zp = NULL;
	As3List *tp = NULL;
	As3List *words = NULL;
	Number y = NAN;
	Number m = NAN;
	Number d = NAN;
	Number h = NAN;
	Number mi = NAN;
	Number se = NAN;
	int32_t half = 0;
	int32_t i = 0;
	const char *w = NULL;
	As3List *p = NULL;
	bool allNumbers = false;
	int32_t j = 0;
	Number num = NAN;
	const char *up = NULL;
	const char *z = NULL;
	const char *sign = NULL;
	const char *digits = NULL;
	Number zn = NAN;
	const char *name = NULL;
	int32_t mon = 0;
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	Number _t6;
	Number _t7;
	/* ISO 8601 too: "YYYY-MM-DD", "YYYY-MM-DDThh:mm[:ss[.mmm]]", a "Z" or +hh:mm / -hh:mm zone */
	if (((as3_strlen(AS3_NN(const char *, s)) >= 10) && as3_streq(as3_str_charAt(AS3_NN(const char *, s), 4), "-")) && as3_streq(as3_str_charAt(AS3_NN(const char *, s), 7), "-")) {
		yy = as3_str_num(as3_str_substring(AS3_NN(const char *, s), 0, 4));
		mo = (as3_str_num(as3_str_substring(AS3_NN(const char *, s), 5, 7)) - 1);
		dd = as3_str_num(as3_str_substring(AS3_NN(const char *, s), 8, 10));
		hh = 0;
		mm = 0;
		ss = 0;
		ms = 0;
		zone = 0;
		rest = as3_str_substring(AS3_NN(const char *, s), 10, 0x7fffffff);
		if (as3_streq(as3_str_charAt(AS3_NN(const char *, rest), 0), "T") || as3_streq(as3_str_charAt(AS3_NN(const char *, rest), 0), " ")) {
			rest = as3_str_substring(AS3_NN(const char *, rest), 1, 0x7fffffff);
		}
		if (as3_strlen(AS3_NN(const char *, rest)) > 0) {
			plus = as3_str_lastIndexOf(AS3_NN(const char *, rest), "+", 0x7fffffff);
			minus = as3_str_lastIndexOf(AS3_NN(const char *, rest), "-", 0x7fffffff);
			zAt = as3_str_indexOf(AS3_NN(const char *, rest), "Z", 0);
			zoneAt = ((zAt >= 0) ? zAt : ((plus > 0) ? plus : ((minus > 0) ? minus : (-1))));
			timePart = ((zoneAt >= 0) ? as3_str_substring(AS3_NN(const char *, rest), 0, zoneAt) : rest);
			if ((zoneAt >= 0) && !as3_streq(as3_str_charAt(AS3_NN(const char *, rest), zoneAt), "Z")) {
				zp = as3_split_nums(any_str(as3_str_substring(AS3_NN(const char *, rest), (Number)(((int64_t)zoneAt + 1)), 0x7fffffff)), ":", &Date_class);
				zone = (_t2 = ((_t1 = (any_to_num(List_get(zp, 0)) * 60), (_t1 + ((((int64_t)(List_length(AS3_NN(As3List *, zp))) > (int64_t)1) ? any_to_num(List_get(zp, 1)) : 0))))), (_t2 * ((as3_streq(as3_str_charAt(AS3_NN(const char *, rest), zoneAt), "-") ? (-1) : 1))));
			}
			tp = as3_split_nums(any_str(timePart), ":", &Date_class);
			hh = any_to_num(List_get(tp, 0));
			mm = (((int64_t)(List_length(AS3_NN(As3List *, tp))) > (int64_t)1) ? any_to_num(List_get(tp, 1)) : 0);
			ss = (((int64_t)(List_length(AS3_NN(As3List *, tp))) > (int64_t)2) ? any_to_num(List_get(tp, 2)) : 0);
			ms = Math_round((((_t3 = ss, (_t3 - as3_floor(ss)))) * 1000));
			ss = as3_floor(ss);
		}
		return Date_timeClip(((_t4 = Date_makeDay(yy, mo, dd), Date_makeDate(_t4, Date_makeTime(hh, mm, ss, ms))) - (zone * 60000)));
	}
	/* the other form, as Flash reads it (Ruffle's avm2/date_parse): words in any order. A month's name */
	/* (a later one wins), a day's name (left out), a day and a year (the first number up to 31 is the day, */
	/* a year under 100 is 19xx), "h:m[:s]", "m/d/y" or "y/m/d" (or "Apr/03/1988"), AM / PM, and */
	/* "GMT" or "UTC" with a zone "+hhmm" / "-hhmm" (the time is then that zone's). Any other word, a second */
	/* day, year, time or zone, or no month, day or year: NaN. The zone was left out, "77" was the year */
	/* 77, and a word such as "random" was skipped */
	words = as3_str_split(AS3_NN(const char *, List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, s), ",", 0x7fffffff)), " ")), "\t", 0x7fffffff)), " ")), " ", 0x7fffffff);
	y = NAN;
	m = NAN;
	d = NAN;
	h = NAN;
	mi = 0;
	se = 0;
	zone = NAN;
	half = 0;
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, words))); i++) {
		w = any_coerce_str(List_get(words, i));
		if (as3_strlen(AS3_NN(const char *, w)) == 0) {
			continue;
		}
		if (as3_str_indexOf(AS3_NN(const char *, w), "/", 0) > 0) {
			p = as3_str_split(AS3_NN(const char *, w), "/", 0x7fffffff);
			allNumbers = true;
			for (j = 0; (int64_t)j < (int64_t)(List_length(AS3_NN(As3List *, p))); j++) {
				if (any_eq(dyn_get_site(&_dx1, &Date_class, List_get(p, j), "length"), any_num(0)) || isnan((Number)(any_to_num(List_get(p, j))))) {
					allNumbers = false;
				}
			}
			if (!allNumbers) {
				/* "Apr/03/1988": its parts are words */
				for (_t5 = ((int64_t)(List_length(AS3_NN(As3List *, p))) - 1), j = AS3_INT(_t5), _t5; j >= 0; j--) {
					List_spliceDrop(AS3_NN(As3List *, words), (int32_t)(uint32_t)(((int64_t)i + 1)), 0, LIST(List_get(p, j)));
				}
				continue;
			}
			if ((((int64_t)(List_length(AS3_NN(As3List *, p))) != (int64_t)3) || !(isnan((Number)y))) || !(isnan((Number)d))) {
				return NAN;
			}
			if (any_to_num(List_get(p, 0)) > 31) {
				y = any_to_num(List_get(p, 0));
				m = (any_to_num(List_get(p, 1)) - 1);
				d = any_to_num(List_get(p, 2));
			} else {
				m = (any_to_num(List_get(p, 0)) - 1);
				d = any_to_num(List_get(p, 1));
				y = any_to_num(List_get(p, 2));
			}
			continue;
		}
		if (as3_str_indexOf(AS3_NN(const char *, w), ":", 0) > 0) {
			if (!(isnan((Number)h))) {
				return NAN;
			}
			tp = as3_split_nums(any_str(w), ":", &Date_class);
			h = any_to_num(List_get(tp, 0));
			mi = any_to_num(List_get(tp, 1));
			se = (((int64_t)(List_length(AS3_NN(As3List *, tp))) > (int64_t)2) ? any_to_num(List_get(tp, 2)) : 0);
			if (((((int64_t)(List_length(AS3_NN(As3List *, tp))) > (int64_t)3) || isnan((Number)h)) || isnan((Number)mi)) || isnan((Number)se)) {
				return NAN;
			}
			continue;
		}
		num = as3_str_num(w);
		if (!(isnan((Number)num))) {
			if (isnan((Number)d) && (num <= 31)) {
				d = num;
			} else if (isnan((Number)y)) {
				y = num;
			} else {
				return NAN;
			}
			continue;
		}
		up = as3_str_toUpperCase(AS3_NN(const char *, w));
		if (as3_streq(as3_str_substr(AS3_NN(const char *, up), 0, 3), "GMT") || as3_streq(as3_str_substr(AS3_NN(const char *, up), 0, 3), "UTC")) {
			if (!(isnan((Number)zone))) {
				return NAN;
			}
			z = as3_str_substring(AS3_NN(const char *, w), 3, 0x7fffffff);
			if (as3_strlen(AS3_NN(const char *, z)) == 0) {
				zone = 0;
			} else {
				sign = as3_str_charAt(AS3_NN(const char *, z), 0);
				digits = List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, as3_str_substring(AS3_NN(const char *, z), 1, 0x7fffffff)), ":", 0x7fffffff)), "");
				if (((((!as3_streq(sign, "+") && !as3_streq(sign, "-"))) || (as3_strlen(AS3_NN(const char *, digits)) == 0)) || (as3_strlen(AS3_NN(const char *, digits)) > 4)) || isnan((Number)(as3_str_num(digits)))) {
					return NAN;
				}
				zn = as3_str_num(digits);
				zone = ((((as3_strlen(AS3_NN(const char *, digits)) <= 2) ? (zn * 60) : ((as3_floor(((Number)zn / 100)) * 60) + as3_mod(zn, 100)))) * ((as3_streq(sign, "-") ? (-1) : 1)));
			}
			continue;
		}
		if (as3_streq(up, "AM") || as3_streq(up, "PM")) {
			half = (as3_streq(up, "AM") ? 1 : 2);
			continue;
		}
		name = AS3_CAT(as3_str_charAt(AS3_NN(const char *, up), 0), as3_str_toLowerCase(AS3_NN(const char *, as3_str_substr(AS3_NN(const char *, w), 1, 2))));
		mon = List_indexOf(AS3_NN(As3List *, Date_MONTHS), any_str(name));
		if (mon >= 0) {
			m = mon;
			continue;
		}
		if (List_indexOf(AS3_NN(As3List *, Date_DAYS), any_str(name)) >= 0) {
			continue;
		}
		return NAN;
	}
	if ((isnan((Number)y) || isnan((Number)m)) || isnan((Number)d)) {
		return NAN;
	}
	if ((y >= 0) && (y < 100)) {
		y += 1900;
	}
	if (isnan((Number)h)) {
		h = 0;
	}
	if (half != 0) {
		if ((h < 1) || (h > 12)) {
			return NAN;
		}
		h = (as3_mod(h, 12) + (((half == 2) ? 12 : 0)));
	}
	return Date_timeClip((_t7 = (_t6 = Date_makeDay(y, m, d), Date_makeDate(_t6, Date_makeTime(h, mi, se, 0))), (_t7 - ((isnan((Number)zone) ? 0 : (zone * 60000))))));
	return NAN;
}

/* ---- reading --------------------------------------------------------------------------------- */
Number Date_getTime(Date *self)
{
	AS3_SELF(self);
	return self->_t;
	return NAN;
}

/* ---- reading --------------------------------------------------------------------------------- */
Number Date_valueOf(Date *self)
{
	AS3_SELF(self);
	return self->_t;
	return NAN;
}

Number Date_getTimezoneOffset(Date *self)
{
	AS3_SELF(self);
	return 0;
	return NAN;
}

Number Date_getFullYear(Date *self)
{
	AS3_SELF(self);
	return (isnan((Number)self->_t) ? NAN : Date_yearFromTime(self->_t));
	return NAN;
}

Number Date_getMonth(Date *self)
{
	AS3_SELF(self);
	return (isnan((Number)self->_t) ? NAN : Date_monthFromTime(self->_t));
	return NAN;
}

Number Date_getDate(Date *self)
{
	AS3_SELF(self);
	return (isnan((Number)self->_t) ? NAN : Date_dateFromTime(self->_t));
	return NAN;
}

Number Date_getDay(Date *self)
{
	AS3_SELF(self);
	return (isnan((Number)self->_t) ? NAN : Date_weekDay(self->_t));
	return NAN;
}

Number Date_getHours(Date *self)
{
	AS3_SELF(self);
	return (isnan((Number)self->_t) ? NAN : Date_hourFromTime(self->_t));
	return NAN;
}

Number Date_getMinutes(Date *self)
{
	AS3_SELF(self);
	return (isnan((Number)self->_t) ? NAN : Date_minFromTime(self->_t));
	return NAN;
}

Number Date_getSeconds(Date *self)
{
	AS3_SELF(self);
	return (isnan((Number)self->_t) ? NAN : Date_secFromTime(self->_t));
	return NAN;
}

Number Date_getMilliseconds(Date *self)
{
	AS3_SELF(self);
	return (isnan((Number)self->_t) ? NAN : Date_msFromTime(self->_t));
	return NAN;
}

Number Date_getUTCFullYear(Date *self)
{
	AS3_SELF(self);
	return Date_getFullYear((Date *)self);
	return NAN;
}

Number Date_getUTCMonth(Date *self)
{
	AS3_SELF(self);
	return Date_getMonth((Date *)self);
	return NAN;
}

Number Date_getUTCDate(Date *self)
{
	AS3_SELF(self);
	return Date_getDate((Date *)self);
	return NAN;
}

Number Date_getUTCDay(Date *self)
{
	AS3_SELF(self);
	return Date_getDay((Date *)self);
	return NAN;
}

Number Date_getUTCHours(Date *self)
{
	AS3_SELF(self);
	return Date_getHours((Date *)self);
	return NAN;
}

Number Date_getUTCMinutes(Date *self)
{
	AS3_SELF(self);
	return Date_getMinutes((Date *)self);
	return NAN;
}

Number Date_getUTCSeconds(Date *self)
{
	AS3_SELF(self);
	return Date_getSeconds((Date *)self);
	return NAN;
}

Number Date_getUTCMilliseconds(Date *self)
{
	AS3_SELF(self);
	return Date_getMilliseconds((Date *)self);
	return NAN;
}

/* ---- writing (each returns the new time) ----------------------------------------------------- */
Number Date_setTime(Date *self, Number t)
{
	AS3_SELF(self);
	return (self->_t = Date_timeClip(t));
	return NAN;
}

Number Date_setParts(Date *self, Number y, Number mo, Number d, Number h, Number mi, Number s, Number ms)
{
	Number _t1;
	AS3_SELF(self);
	return (self->_t = Date_timeClip((_t1 = Date_makeDay(y, mo, d), Date_makeDate(_t1, Date_makeTime(h, mi, s, ms)))));
	return NAN;
}

Number Date_setFullYear(Date *self, Number year, Number month, Number day)
{
	Number t = NAN;
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	Number _t6;
	AS3_SELF(self);
	t = (isnan((Number)self->_t) ? 0 : self->_t);
	return (_t1 = year, _t2 = (isnan((Number)month) ? Date_monthFromTime(t) : month), _t3 = (isnan((Number)day) ? Date_dateFromTime(t) : day), _t4 = Date_hourFromTime(t), _t5 = Date_minFromTime(t), _t6 = Date_secFromTime(t), Date_setParts((Date *)self, _t1, _t2, _t3, _t4, _t5, _t6, Date_msFromTime(t)));
	return NAN;
}

Number Date_setMonth(Date *self, Number month, Number day)
{
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	Number _t6;
	AS3_SELF(self);
	return (_t1 = Date_yearFromTime(self->_t), _t2 = month, _t3 = (isnan((Number)day) ? Date_dateFromTime(self->_t) : day), _t4 = Date_hourFromTime(self->_t), _t5 = Date_minFromTime(self->_t), _t6 = Date_secFromTime(self->_t), Date_setParts((Date *)self, _t1, _t2, _t3, _t4, _t5, _t6, Date_msFromTime(self->_t)));
	return NAN;
}

Number Date_setDate(Date *self, Number day)
{
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	Number _t6;
	AS3_SELF(self);
	return (_t1 = Date_yearFromTime(self->_t), _t2 = Date_monthFromTime(self->_t), _t3 = day, _t4 = Date_hourFromTime(self->_t), _t5 = Date_minFromTime(self->_t), _t6 = Date_secFromTime(self->_t), Date_setParts((Date *)self, _t1, _t2, _t3, _t4, _t5, _t6, Date_msFromTime(self->_t)));
	return NAN;
}

Number Date_setHours(Date *self, Number hour, Number minute, Number second, Number millisecond)
{
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	Number _t6;
	AS3_SELF(self);
	return (_t1 = Date_yearFromTime(self->_t), _t2 = Date_monthFromTime(self->_t), _t3 = Date_dateFromTime(self->_t), _t4 = hour, _t5 = (isnan((Number)minute) ? Date_minFromTime(self->_t) : minute), _t6 = (isnan((Number)second) ? Date_secFromTime(self->_t) : second), Date_setParts((Date *)self, _t1, _t2, _t3, _t4, _t5, _t6, (isnan((Number)millisecond) ? Date_msFromTime(self->_t) : millisecond)));
	return NAN;
}

Number Date_setMinutes(Date *self, Number minute, Number second, Number millisecond)
{
	Number _t1;
	AS3_SELF(self);
	return (_t1 = Date_hourFromTime(self->_t), Date_setHours((Date *)self, _t1, minute, second, millisecond));
	return NAN;
}

Number Date_setSeconds(Date *self, Number second, Number millisecond)
{
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	return (_t1 = Date_hourFromTime(self->_t), _t2 = Date_minFromTime(self->_t), Date_setHours((Date *)self, _t1, _t2, second, millisecond));
	return NAN;
}

Number Date_setMilliseconds(Date *self, Number millisecond)
{
	Number _t1;
	Number _t2;
	Number _t3;
	AS3_SELF(self);
	return (_t1 = Date_hourFromTime(self->_t), _t2 = Date_minFromTime(self->_t), _t3 = Date_secFromTime(self->_t), Date_setHours((Date *)self, _t1, _t2, _t3, millisecond));
	return NAN;
}

Number Date_setUTCFullYear(Date *self, Number year, Number month, Number day)
{
	AS3_SELF(self);
	return Date_setFullYear((Date *)self, year, month, day);
	return NAN;
}

Number Date_setUTCMonth(Date *self, Number month, Number day)
{
	AS3_SELF(self);
	return Date_setMonth((Date *)self, month, day);
	return NAN;
}

Number Date_setUTCDate(Date *self, Number day)
{
	AS3_SELF(self);
	return Date_setDate((Date *)self, day);
	return NAN;
}

Number Date_setUTCHours(Date *self, Number hour, Number minute, Number second, Number millisecond)
{
	AS3_SELF(self);
	return Date_setHours((Date *)self, hour, minute, second, millisecond);
	return NAN;
}

Number Date_setUTCMinutes(Date *self, Number minute, Number second, Number millisecond)
{
	AS3_SELF(self);
	return Date_setMinutes((Date *)self, minute, second, millisecond);
	return NAN;
}

Number Date_setUTCSeconds(Date *self, Number second, Number millisecond)
{
	AS3_SELF(self);
	return Date_setSeconds((Date *)self, second, millisecond);
	return NAN;
}

Number Date_setUTCMilliseconds(Date *self, Number millisecond)
{
	AS3_SELF(self);
	return Date_setMilliseconds((Date *)self, millisecond);
	return NAN;
}

/* ---- properties -------------------------------------------------------------------------------- */
Number Date_get_time(Date *self)
{
	AS3_SELF(self);
	return self->_t;
	return NAN;
}

/* ---- properties -------------------------------------------------------------------------------- */
void Date_set_time(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setTime((Date *)self, v);
}

Number Date_get_fullYear(Date *self)
{
	AS3_SELF(self);
	return Date_getFullYear((Date *)self);
	return NAN;
}

void Date_set_fullYear(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setFullYear((Date *)self, v, NAN, NAN);
}

Number Date_get_month(Date *self)
{
	AS3_SELF(self);
	return Date_getMonth((Date *)self);
	return NAN;
}

void Date_set_month(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setMonth((Date *)self, v, NAN);
}

Number Date_get_date(Date *self)
{
	AS3_SELF(self);
	return Date_getDate((Date *)self);
	return NAN;
}

void Date_set_date(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setDate((Date *)self, v);
}

Number Date_get_day(Date *self)
{
	AS3_SELF(self);
	return Date_getDay((Date *)self);
	return NAN;
}

Number Date_get_hours(Date *self)
{
	AS3_SELF(self);
	return Date_getHours((Date *)self);
	return NAN;
}

void Date_set_hours(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setHours((Date *)self, v, NAN, NAN, NAN);
}

Number Date_get_minutes(Date *self)
{
	AS3_SELF(self);
	return Date_getMinutes((Date *)self);
	return NAN;
}

void Date_set_minutes(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setMinutes((Date *)self, v, NAN, NAN);
}

Number Date_get_seconds(Date *self)
{
	AS3_SELF(self);
	return Date_getSeconds((Date *)self);
	return NAN;
}

void Date_set_seconds(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setSeconds((Date *)self, v, NAN);
}

Number Date_get_milliseconds(Date *self)
{
	AS3_SELF(self);
	return Date_getMilliseconds((Date *)self);
	return NAN;
}

void Date_set_milliseconds(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setMilliseconds((Date *)self, v);
}

Number Date_get_timezoneOffset(Date *self)
{
	AS3_SELF(self);
	return 0;
	return NAN;
}

Number Date_get_fullYearUTC(Date *self)
{
	AS3_SELF(self);
	return Date_getFullYear((Date *)self);
	return NAN;
}

void Date_set_fullYearUTC(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setUTCFullYear((Date *)self, v, NAN, NAN);
}

Number Date_get_monthUTC(Date *self)
{
	AS3_SELF(self);
	return Date_getMonth((Date *)self);
	return NAN;
}

void Date_set_monthUTC(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setUTCMonth((Date *)self, v, NAN);
}

Number Date_get_dateUTC(Date *self)
{
	AS3_SELF(self);
	return Date_getDate((Date *)self);
	return NAN;
}

void Date_set_dateUTC(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setUTCDate((Date *)self, v);
}

Number Date_get_dayUTC(Date *self)
{
	AS3_SELF(self);
	return Date_getDay((Date *)self);
	return NAN;
}

Number Date_get_hoursUTC(Date *self)
{
	AS3_SELF(self);
	return Date_getHours((Date *)self);
	return NAN;
}

void Date_set_hoursUTC(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setUTCHours((Date *)self, v, NAN, NAN, NAN);
}

Number Date_get_minutesUTC(Date *self)
{
	AS3_SELF(self);
	return Date_getMinutes((Date *)self);
	return NAN;
}

void Date_set_minutesUTC(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setUTCMinutes((Date *)self, v, NAN, NAN);
}

Number Date_get_secondsUTC(Date *self)
{
	AS3_SELF(self);
	return Date_getSeconds((Date *)self);
	return NAN;
}

void Date_set_secondsUTC(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setUTCSeconds((Date *)self, v, NAN);
}

Number Date_get_millisecondsUTC(Date *self)
{
	AS3_SELF(self);
	return Date_getMilliseconds((Date *)self);
	return NAN;
}

void Date_set_millisecondsUTC(Date *self, Number v)
{
	AS3_SELF(self);
	Date_setUTCMilliseconds((Date *)self, v);
}

/* ---- text (the forms Flash Player writes) ------------------------------------------------------ */
const char *Date_two(Number n)
{
	return ((n < 10) ? AS3_CAT("0", as3_num_str(n)) : as3_num_str(n));
	return NULL;
}

const char *Date_toTimeString(Date *self)
{
	AS3_SELF(self);
	if (isnan((Number)self->_t)) {
		return "Invalid Date";
	}
	return AS3_CAT(Date_two(Date_getHours((Date *)self)), ":", Date_two(Date_getMinutes((Date *)self)), ":", Date_two(Date_getSeconds((Date *)self)), " GMT+0000");
	return NULL;
}

const char *Date_toDateString(Date *self)
{
	As3List *_t1;
	Number _t2;
	As3List *_t3;
	Number _t4;
	AS3_SELF(self);
	if (isnan((Number)self->_t)) {
		return "Invalid Date";
	}
	return AS3_CAT(any_to_str((_t1 = Date_DAYS, _t2 = Date_getDay((Date *)self), List_getN(_t1, _t2))), " ", any_to_str((_t3 = Date_MONTHS, _t4 = Date_getMonth((Date *)self), List_getN(_t3, _t4))), " ", as3_num_str(Date_getDate((Date *)self)), " ", as3_num_str(Date_getFullYear((Date *)self)));
	return NULL;
}

const char *Date_toString(Date *self)
{
	As3List *_t1;
	Number _t2;
	As3List *_t3;
	Number _t4;
	AS3_SELF(self);
	if (isnan((Number)self->_t)) {
		return "Invalid Date";
	}
	return AS3_CAT(any_to_str((_t1 = Date_DAYS, _t2 = Date_getDay((Date *)self), List_getN(_t1, _t2))), " ", any_to_str((_t3 = Date_MONTHS, _t4 = Date_getMonth((Date *)self), List_getN(_t3, _t4))), " ", as3_num_str(Date_getDate((Date *)self)), " ", Date_two(Date_getHours((Date *)self)), ":", Date_two(Date_getMinutes((Date *)self)), ":", Date_two(Date_getSeconds((Date *)self)), " GMT+0000 ", as3_num_str(Date_getFullYear((Date *)self)));
	return NULL;
}

const char *Date_toUTCString(Date *self)
{
	As3List *_t1;
	Number _t2;
	As3List *_t3;
	Number _t4;
	AS3_SELF(self);
	if (isnan((Number)self->_t)) {
		return "Invalid Date";
	}
	return AS3_CAT(any_to_str((_t1 = Date_DAYS, _t2 = Date_getDay((Date *)self), List_getN(_t1, _t2))), " ", any_to_str((_t3 = Date_MONTHS, _t4 = Date_getMonth((Date *)self), List_getN(_t3, _t4))), " ", as3_num_str(Date_getDate((Date *)self)), " ", Date_two(Date_getHours((Date *)self)), ":", Date_two(Date_getMinutes((Date *)self)), ":", Date_two(Date_getSeconds((Date *)self)), " ", as3_num_str(Date_getFullYear((Date *)self)), " UTC");
	return NULL;
}

const char *Date_toLocaleString(Date *self)
{
	AS3_SELF(self);
	return Date_toString((Date *)self);
	return NULL;
}

/* JSON.stringify writes a Date as its toString() text (AS3 Date.toJSON; there is no toISOString in AS3) */
Any Date_toJSON(Date *self, const char *k)
{
	AS3_SELF(self);
	return any_str(Date_toString((Date *)self));
	return ANY_UNDEF;
}

/* JSON.stringify writes a Date as its toString() text (AS3 Date.toJSON; there is no toISOString in AS3) */
const char *Date_toLocaleDateString(Date *self)
{
	AS3_SELF(self);
	return Date_toDateString((Date *)self);
	return NULL;
}

const char *Date_toLocaleTimeString(Date *self)
{
	AS3_SELF(self);
	return AS3_CAT(Date_two(Date_getHours((Date *)self)), ":", Date_two(Date_getMinutes((Date *)self)), ":", Date_two(Date_getSeconds((Date *)self)));
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Date_fields(Date *self)
{
	self->_t = NAN;
}

bool Date_inited;
void Date_static_init(void)
{
	if (Date_inited)
		return;
	Date_inited = true;
	Date_DAYS = LIST(any_str("Sun"), any_str("Mon"), any_str("Tue"), any_str("Wed"), any_str("Thu"), any_str("Fri"), any_str("Sat"));
	Date_MONTHS = LIST(any_str("Jan"), any_str("Feb"), any_str("Mar"), any_str("Apr"), any_str("May"), any_str("Jun"), any_str("Jul"), any_str("Aug"), any_str("Sep"), any_str("Oct"), any_str("Nov"), any_str("Dec"));
}
