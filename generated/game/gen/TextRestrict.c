/* flash/text/TextRestrict.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class TextRestrict_class = {
	"TextRestrict", NULL, (void *(*)(void))TextRestrict_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

TextRestrict *TextRestrict_new(void)
{
	TextRestrict *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TextRestrict_class;
	TextRestrict_fields((TextRestrict *)self);
	TextRestrict_ctor(self);
	return self;
}

void TextRestrict_ctor(TextRestrict *self)
{
}

/* restrict: the characters allowed, ranges "a-z"; ^ first: all but them; \ escapes */
bool TextRestrict_allows(const char *restrict_, const char *s)
{
	const char *pat = NULL;
	bool negate = false;
	int32_t i = 0;
	const char *_t1;
	if ((restrict_ == NULL) || (as3_strlen(AS3_NN(const char *, restrict_)) == 0)) {
		return true;
	}
	pat = restrict_;
	negate = as3_streq(as3_str_charAt(AS3_NN(const char *, pat), 0), "^");
	if (negate) {
		pat = as3_str_substring(AS3_NN(const char *, pat), 1, 0x7fffffff);
	}
	for (i = 0; i < as3_strlen(AS3_NN(const char *, s)); i++) {
		if ((_t1 = as3_str_charAt(AS3_NN(const char *, s), i), TextRestrict_allowedOne(_t1, pat)) == negate) {
			return false;
		}
	}
	return true;
	return false;
}

bool TextRestrict_allowedOne(const char *ch, const char *pat)
{
	int32_t k = 0;
	const char *c = NULL;
	for (k = 0; k < as3_strlen(AS3_NN(const char *, pat)); k++) {
		c = as3_str_charAt(AS3_NN(const char *, pat), k);
		if (as3_streq(c, "\\") && (((int64_t)k + 1) < as3_strlen(AS3_NN(const char *, pat)))) {
			k++;
			if (as3_streq(as3_str_charAt(AS3_NN(const char *, pat), k), ch)) {
				return true;
			}
		} else if ((((int64_t)k + 2) < as3_strlen(AS3_NN(const char *, pat))) && as3_streq(as3_str_charAt(AS3_NN(const char *, pat), (Number)(((int64_t)k + 1))), "-")) {
			if ((as3_str_compare(ch, c) >= 0) && (as3_str_compare(ch, as3_str_charAt(AS3_NN(const char *, pat), (Number)(((int64_t)k + 2)))) <= 0)) {
				return true;
			}
			k += 2;
		} else if (as3_streq(c, ch)) {
			return true;
		}
	}
	return false;
	return false;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TextRestrict_fields(TextRestrict *self)
{
}

void TextRestrict_static_init(void)
{
}
