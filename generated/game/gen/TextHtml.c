/* flash/text/TextHtml.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class TextHtml_class = {
	"TextHtml", NULL, (void *(*)(void))TextHtml_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

TextHtml *TextHtml_new(void)
{
	TextHtml *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TextHtml_class;
	TextHtml_fields((TextHtml *)self);
	TextHtml_ctor(self);
	return self;
}

void TextHtml_ctor(TextHtml *self)
{
}

/* as Flash: each line a paragraph (TextField.htmlText says when this is used) */
const char *TextHtml_toHtml(const char *text, Any formatAlign)
{
	const char *align = NULL;
	As3List *lines = NULL;
	const char *out = NULL;
	int32_t i = 0;
	const char *line = NULL;
	As3StrOwn out_own = {0};
	align = (any_is_null(formatAlign) ? "LEFT" : as3_str_toUpperCase(AS3_NN(const char *, any_String(formatAlign))));
	lines = as3_str_split(AS3_NN(const char *, text), "\r", 0x7fffffff);
	out = "";
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, lines))); i++) {
		line = List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, any_String(List_get(lines, i))), "&", 0x7fffffff)), "&amp;")), "<", 0x7fffffff)), "&lt;")), ">", 0x7fffffff)), "&gt;");
		out = AS3_CAT_OWN(&out_own, out, AS3_CAT("<P ALIGN=\"", align, "\">", line, "</P>"));
	}
	return out;
	return NULL;
}

/* the text of the HTML without its tags; <br> and </p> end a line; the usual entities */
const char *TextHtml_toText(const char *value)
{
	const char *out = NULL;
	int32_t i = 0;
	const char *ch = NULL;
	int32_t end = 0;
	const char *tag = NULL;
	int32_t semi = 0;
	const char *ent = NULL;
	const char *rep = NULL;
	out = "";
	i = 0;
	while (i < as3_strlen(AS3_NN(const char *, value))) {
		ch = as3_str_charAt(AS3_NN(const char *, value), i);
		if (as3_streq(ch, "<")) {
			end = as3_str_indexOf(AS3_NN(const char *, value), ">", i);
			if (end < 0) {
				break;
			}
			tag = as3_str_toLowerCase(AS3_NN(const char *, as3_str_substring(AS3_NN(const char *, value), (Number)(((int64_t)i + 1)), end)));
			if ((((((as3_streq(tag, "br") || as3_streq(tag, "br/")) || as3_streq(tag, "br /")) || as3_streq(tag, "/p")) || as3_streq(tag, "sbr")) || as3_streq(tag, "sbr/")) || as3_streq(tag, "sbr /")) {
				out = AS3_CAT(out, "\r");
			}
			i = (int32_t)(uint32_t)(((int64_t)end + 1));
		} else if (as3_streq(ch, "&")) {
			semi = as3_str_indexOf(AS3_NN(const char *, value), ";", i);
			ent = ((semi > i) ? as3_str_substring(AS3_NN(const char *, value), (Number)(((int64_t)i + 1)), semi) : "");
			rep = (as3_streq(ent, "lt") ? "<" : (as3_streq(ent, "gt") ? ">" : (as3_streq(ent, "amp") ? "&" : (as3_streq(ent, "quot") ? "\"" : (as3_streq(ent, "apos") ? "'" : (as3_streq(ent, "nbsp") ? " " : NULL))))));
			if (rep != NULL) {
				out = AS3_CAT(out, rep);
				i = (int32_t)(uint32_t)(((int64_t)semi + 1));
			} else {
				out = AS3_CAT(out, ch);
				i++;
			}
		} else {
			out = AS3_CAT(out, ch);
			i++;
		}
	}
	if ((as3_strlen(AS3_NN(const char *, out)) > 0) && as3_streq(as3_str_charAt(AS3_NN(const char *, out), (Number)(((int64_t)(as3_strlen(AS3_NN(const char *, out))) - 1))), "\r")) {
		out = as3_str_substring(AS3_NN(const char *, out), 0, (Number)(((int64_t)(as3_strlen(AS3_NN(const char *, out))) - 1)));
	}
	return out;
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TextHtml_fields(TextHtml *self)
{
}

void TextHtml_static_init(void)
{
}
