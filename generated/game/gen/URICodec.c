/* URICodec.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *URICodec_HEX = "0123456789ABCDEF";

const As3Class URICodec_class = {
	"URICodec", NULL, (void *(*)(void))URICodec_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

URICodec *URICodec_new(void)
{
	URICodec *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &URICodec_class;
	URICodec_fields((URICodec *)self);
	URICodec_ctor(self);
	return self;
}

void URICodec_ctor(URICodec *self)
{
}

const char *URICodec_hex2(int32_t b)
{
	return AS3_CAT("%", as3_str_charAt(AS3_NN(const char *, URICodec_HEX), ((AS3_SAR(b, 4)) & 15)), as3_str_charAt(AS3_NN(const char *, URICodec_HEX), (b & 15)));
	return NULL;
}

/* escape: keeps A-Z a-z 0-9 @ - _ . * + /; other characters below 256 as %XX, the rest as %uXXXX */
const char *URICodec_escape(const char *s)
{
	const char *out = NULL;
	int32_t i = 0;
	int32_t c = 0;
	const char *ch = NULL;
	As3StrOwn out_own = {0};
	out = "";
	for (i = 0; i < as3_strlen(AS3_NN(const char *, s)); i++) {
		c = AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, s), i));
		ch = as3_str_charAt(AS3_NN(const char *, s), i);
		if ((((((c >= 48) && (c <= 57))) || (((c >= 65) && (c <= 90)))) || (((c >= 97) && (c <= 122)))) || (as3_str_indexOf("@-_.*+/", ch, 0) >= 0)) {
			out = AS3_CAT_OWN(&out_own, out, ch);
		} else if (c < 256) {
			out = AS3_CAT_OWN(&out_own, out, URICodec_hex2(c));
		} else {
			out = AS3_CAT_OWN(&out_own, out, AS3_CAT("%u", as3_str_charAt(AS3_NN(const char *, URICodec_HEX), ((AS3_SAR(c, 12)) & 15)), as3_str_charAt(AS3_NN(const char *, URICodec_HEX), ((AS3_SAR(c, 8)) & 15)), as3_str_charAt(AS3_NN(const char *, URICodec_HEX), ((AS3_SAR(c, 4)) & 15)), as3_str_charAt(AS3_NN(const char *, URICodec_HEX), (c & 15))));
		}
	}
	return out;
	return NULL;
}

int32_t URICodec_hexValue(const char *s)
{
	int32_t v = 0;
	int32_t i = 0;
	int32_t d = 0;
	v = 0;
	for (i = 0; i < as3_strlen(AS3_NN(const char *, s)); i++) {
		d = as3_str_indexOf("0123456789abcdef", as3_str_toLowerCase(AS3_NN(const char *, as3_str_charAt(AS3_NN(const char *, s), i))), 0);
		if (d < 0) {
			return (-1);
		}
		v = AS3_INT((((Number)v * 16) + d));
	}
	return v;
	return 0;
}

const char *URICodec_unescape(const char *s)
{
	const char *out = NULL;
	int32_t i = 0;
	const char *ch = NULL;
	As3StrOwn out_own = {0};
	out = "";
	i = 0;
	while (i < as3_strlen(AS3_NN(const char *, s))) {
		ch = as3_str_charAt(AS3_NN(const char *, s), i);
		if (as3_streq(ch, "%")) {
			if (((as3_streq(as3_str_charAt(AS3_NN(const char *, s), (Number)(((int64_t)i + 1))), "u") && (((int64_t)i + 5) < ((int64_t)(as3_strlen(AS3_NN(const char *, s))) + 0))) && (URICodec_hexValue(as3_str_substr(AS3_NN(const char *, s), (Number)(((int64_t)i + 2)), 4)) >= 0)) && (as3_strlen(AS3_NN(const char *, as3_str_substr(AS3_NN(const char *, s), (Number)(((int64_t)i + 2)), 4))) == 4)) {
				out = AS3_CAT_OWN(&out_own, out, as3_fromCharCode(URICodec_hexValue(as3_str_substr(AS3_NN(const char *, s), (Number)(((int64_t)i + 2)), 4))));
				i += 6;
				continue;
			}
			if ((as3_strlen(AS3_NN(const char *, as3_str_substr(AS3_NN(const char *, s), (Number)(((int64_t)i + 1)), 2))) == 2) && (URICodec_hexValue(as3_str_substr(AS3_NN(const char *, s), (Number)(((int64_t)i + 1)), 2)) >= 0)) {
				out = AS3_CAT_OWN(&out_own, out, as3_fromCharCode(URICodec_hexValue(as3_str_substr(AS3_NN(const char *, s), (Number)(((int64_t)i + 1)), 2))));
				i += 3;
				continue;
			}
		}
		out = AS3_CAT_OWN(&out_own, out, ch);
		i++;
	}
	return out;
	return NULL;
}

/* UTF-8 bytes as %XX, except the characters in `keep` and A-Z a-z 0-9 */
const char *URICodec_encode(const char *s, const char *keep)
{
	const char *out = NULL;
	int32_t i = 0;
	int32_t c = 0;
	const char *ch = NULL;
	int32_t low = 0;
	int32_t cp = 0;
	As3StrOwn out_own = {0};
	out = "";
	for (i = 0; i < as3_strlen(AS3_NN(const char *, s)); i++) {
		c = AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, s), i));
		ch = as3_str_charAt(AS3_NN(const char *, s), i);
		if ((((((c >= 48) && (c <= 57))) || (((c >= 65) && (c <= 90)))) || (((c >= 97) && (c <= 122)))) || (((c < 128) && (as3_str_indexOf(AS3_NN(const char *, keep), ch, 0) >= 0)))) {
			out = AS3_CAT_OWN(&out_own, out, ch);
		} else if (c < 0x80) {
			out = AS3_CAT_OWN(&out_own, out, URICodec_hex2(c));
		} else if (c < 0x800) {
			out = AS3_CAT_OWN(&out_own, out, AS3_CAT(URICodec_hex2((0xC0 | (AS3_SAR(c, 6)))), URICodec_hex2((0x80 | ((c & 63))))));
		} else if ((c >= 0xD800) && (c <= 0xDFFF)) {
			/* a surrogate pair is ONE character, 4 UTF-8 bytes (each half was encoded alone: audit, */
			/* T_AuditLib); a lone half is Flash's URIError */
			low = AS3_INT(((((int64_t)i + 1) < as3_strlen(AS3_NN(const char *, s))) ? as3_str_charCodeAt(AS3_NN(const char *, s), (Number)(((int64_t)i + 1))) : 0));
			if (((c > 0xDBFF) || (low < 0xDC00)) || (low > 0xDFFF)) {
				as3_throw(any_obj(URIError_new("Error #1052: Invalid URI passed to encodeURI function.", 1052)));
			}
			cp = (int32_t)(uint32_t)(((int64_t)((int64_t)0x10000 + (((int32_t)((uint32_t)(int32_t)(uint32_t)((((int64_t)c - 0xD800))) << (10 & 31))))) + (((int64_t)low - 0xDC00))));
			out = AS3_CAT_OWN(&out_own, out, AS3_CAT(URICodec_hex2((0xF0 | (AS3_SAR(cp, 18)))), URICodec_hex2((0x80 | (((AS3_SAR(cp, 12)) & 63)))), URICodec_hex2((0x80 | (((AS3_SAR(cp, 6)) & 63)))), URICodec_hex2((0x80 | ((cp & 63))))));
			i++;
		} else {
			out = AS3_CAT_OWN(&out_own, out, AS3_CAT(URICodec_hex2((0xE0 | (AS3_SAR(c, 12)))), URICodec_hex2((0x80 | (((AS3_SAR(c, 6)) & 63)))), URICodec_hex2((0x80 | ((c & 63))))));
		}
	}
	return out;
	return NULL;
}

/* %XX sequences as UTF-8, except bytes that decode to a character in `reserved` */
const char *URICodec_decode(const char *s, const char *reserved)
{
	const char *out = NULL;
	int32_t i = 0;
	const char *ch = NULL;
	int32_t b = 0;
	int32_t n = 0;
	int32_t c = 0;
	int32_t start = 0;
	int32_t k = 0;
	int32_t cb = 0;
	const char *decoded = NULL;
	As3StrOwn out_own = {0};
	out = "";
	i = 0;
	while (i < as3_strlen(AS3_NN(const char *, s))) {
		ch = as3_str_charAt(AS3_NN(const char *, s), i);
		if (!as3_streq(ch, "%")) {
			out = AS3_CAT_OWN(&out_own, out, ch);
			i++;
			continue;
		}
		b = URICodec_hexValue(as3_str_substr(AS3_NN(const char *, s), (Number)(((int64_t)i + 1)), 2));
		if ((b < 0) || (as3_strlen(AS3_NN(const char *, as3_str_substr(AS3_NN(const char *, s), (Number)(((int64_t)i + 1)), 2))) < 2)) {
			as3_throw(any_obj(URIError_new("Error #1052: Invalid URI passed to decodeURI function.", 1052)));
		}
		n = ((b < 0x80) ? 0 : ((b < 0xE0) ? 1 : ((b < 0xF0) ? 2 : 3)));
		c = ((n == 0) ? b : ((n == 1) ? (b & 0x1F) : ((n == 2) ? (b & 0x0F) : (b & 0x07))));
		start = i;
		i += 3;
		for (k = 0; k < n; k++) {
			cb = (as3_streq(as3_str_charAt(AS3_NN(const char *, s), i), "%") ? URICodec_hexValue(as3_str_substr(AS3_NN(const char *, s), (Number)(((int64_t)i + 1)), 2)) : (-1));
			if ((cb < 0x80) || (cb > 0xBF)) {
				as3_throw(any_obj(URIError_new("Error #1052: Invalid URI passed to decodeURI function.", 1052)));
			}
			c = ((((int32_t)((uint32_t)c << (6 & 31)))) | ((cb & 63)));
			i += 3;
		}
		/* a character outside the BMP (4 bytes) is a surrogate pair in AS3's UTF-16 strings */
		decoded = ((c > 0xFFFF) ? AS3_CAT(as3_fromCharCode((int32_t)(uint32_t)(((int64_t)0xD800 + (AS3_SAR((int32_t)(uint32_t)((((int64_t)c - 0x10000))), 10))))), as3_fromCharCode((int32_t)(uint32_t)(((int64_t)0xDC00 + (((int32_t)(uint32_t)((((int64_t)c - 0x10000))) & 0x3FF)))))) : as3_fromCharCode(c));
		out = AS3_CAT_OWN(&out_own, out, ((((n == 0) && (as3_str_indexOf(AS3_NN(const char *, reserved), decoded, 0) >= 0))) ? as3_str_substring(AS3_NN(const char *, s), start, i) : decoded));
	}
	return out;
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void URICodec_fields(URICodec *self)
{
}

void URICodec_static_init(void)
{
}
