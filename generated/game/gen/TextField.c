/* flash/text/TextField.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT TextField_gvt = {
	.DisplayObject_contentRect = (void *)TextField_contentRect,
	.DisplayObject_contentBox = (void *)TextField_contentBox,
	.DisplayObject_renderContent = (void *)TextField_renderContent,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObject_addBounds,
	.DisplayObject_get_width = (void *)TextField_get_width,
	.DisplayObject_set_width = (void *)TextField_set_width,
	.DisplayObject_get_height = (void *)TextField_get_height,
	.DisplayObject_set_height = (void *)TextField_set_height,
	.DisplayObject_renderTree = (void *)DisplayObject_renderTree,
	.DisplayObject_contentCacheKey = (void *)DisplayObject_contentCacheKey,
	.DisplayObject_pixelContent = (void *)TextField_pixelContent,
	.DisplayObject_contentRecordable = (void *)DisplayObject_contentRecordable,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
const As3Class TextField_class = {
	"TextField", &InteractiveObject_class, (void *(*)(void))TextField_new,
	.gvt = &TextField_gvt,
};

TextField *TextField_new(void)
{
	if (!TextField_inited)
		TextField_static_init();
	TextField *self = as3_alloc_obj(sizeof *self);
	self->klass = &TextField_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	TextField_fields((TextField *)self);
	TextField_ctor(self);
	return self;
}

void TextField_ctor(TextField *self)
{
	SUPER(InteractiveObject_ctor((InteractiveObject *)self));
	AS3_STORE_WB(TextFormat *, self->_default, TextFormat_new("Times New Roman", any_num(12), any_num(0), any_bool(false), any_bool(false), any_bool(false), "", "", "left", any_num(0), any_num(0), any_num(0), any_num(0)));
	AS3_STORE_WB(TextFormat *, self->_format, TextFormat_copy((TextFormat *)self->_default));
}

/* ---- the format ------------------------------------------------------------------------ */
TextFormat *TextField_get_defaultTextFormat(TextField *self)
{
	AS3_SELF(self);
	return TextFormat_copy((TextFormat *)self->_default);
	return NULL;
}

void TextField_set_defaultTextFormat(TextField *self, TextFormat *f)
{
	AS3_SELF(self);
	AS3_STORE_WB(TextFormat *, self->_default, TextFormat_copy((TextFormat *)self->_default));
	TextFormat_mergeFrom((TextFormat *)self->_default, f);
	if (as3_strlen(AS3_NN(const char *, self->_text)) == 0) {
		AS3_STORE_WB(TextFormat *, self->_format, TextFormat_copy((TextFormat *)self->_default));
		self->_formatIsDefault = true;
	} else {
		self->_formatIsDefault = false;
	}
	/* _format is a copy of the default before */
}

void TextField_setTextFormat(TextField *self, TextFormat *format, int32_t beginIndex, int32_t endIndex)
{
	const char *font = NULL;
	int32_t size = 0;
	Any spacing = ANY_NULL;
	AS3_SELF(self);
	font = TextField_fontName((TextField *)self);
	size = TextField_fontSize((TextField *)self);
	spacing = AS3_NN(TextFormat *, self->_format)->letterSpacing;
	TextFormat_mergeFrom((TextFormat *)self->_format, format);
	self->_formatIsDefault = false;
	/* the lines depend on the font, its size and the letter spacing only (layout, widthOf): an alignment or a */
	/* colour keeps them. Flixel 2.5's FlxText.calcFrame sets the format 2-4 times a draw (a centred line drawn */
	/* left aligned, its shadow colour, back): each laid the text out again (Kingdom, 2026-11-27) */
	if ((!as3_streq(TextField_fontName((TextField *)self), font) || (TextField_fontSize((TextField *)self) != size)) || !any_eq(AS3_NN(TextFormat *, self->_format)->letterSpacing, spacing)) {
		AS3_STORE_WB(As3List *, self->_lines, NULL);
	}
	TextField_autoSizeNow((TextField *)self);
}

TextFormat *TextField_getTextFormat(TextField *self, int32_t beginIndex, int32_t endIndex)
{
	AS3_SELF(self);
	return TextFormat_copy((TextFormat *)self->_format);
	return NULL;
}

const char *TextField_fontName(TextField *self)
{
	AS3_SELF(self);
	return AS3_NN(TextFormat *, self->_format)->font;
	return NULL;
}

int32_t TextField_fontSize(TextField *self)
{
	AS3_SELF(self);
	return (any_is_null(AS3_NN(TextFormat *, self->_format)->size) ? 12 : AS3_INT(any_to_num(AS3_NN(TextFormat *, self->_format)->size)));
	return 0;
}

/* ---- text -------------------------------------------------------------------------------- */
const char *TextField_get_text(TextField *self)
{
	AS3_SELF(self);
	return self->_text;
	return NULL;
}

void TextField_set_text(TextField *self, const char *value)
{
	const char *cr = NULL;
	AS3_SELF(self);
	if (value == NULL) {
		as3_throw(any_obj(TypeError_new("Error #2007: Parameter text must be non-null.", 2007)));
	}
	/* ADAPTATION: a text of the game's port/texts.json "screen" is shown as the port wrote it (a key */
	/* of the keyboard named as the console's button; as3rt.c NativeText_screen): the whole text, word for word */
	cr = TextField_toCR(NativeText_screen(value));
	/* the same text in the default format: nothing changes, the lines stay laid out. Flixel's FlxText and */
	/* the games set their text every frame; each set laid it out again, character by character (Kingdom: */
	/* ~10% of the 3DS's time in TextField.widthOf / TextRender.advance, azahar_profile.py 2026-11-27) */
	if ((as3_streq(cr, self->_text) && self->_formatIsDefault) && (self->_lines != NULL)) {
		return;
	}
	AS3_STORE_WB(const char *, self->_text, cr);
	if (!self->_formatIsDefault) {
		AS3_STORE_WB(TextFormat *, self->_format, TextFormat_copy((TextFormat *)self->_default));
		self->_formatIsDefault = true;
	}
	AS3_STORE_WB(As3List *, self->_lines, NULL);
	TextField_autoSizeNow((TextField *)self);
}

void TextField_appendText(TextField *self, const char *newText)
{
	AS3_SELF(self);
	AS3_STORE_WB(const char *, self->_text, AS3_CAT(self->_text, TextField_toCR(newText)));
	AS3_STORE_WB(As3List *, self->_lines, NULL);
	TextField_autoSizeNow((TextField *)self);
}

/* line ends as "\r" (Flash keeps them so). A text with no "\n" has nothing to change: it is not */
/* split and joined twice (most texts a game sets each frame; audit SINIR_METIN_SES, 2026-11-26) */
const char *TextField_toCR(const char *s)
{
	if (as3_str_indexOf(AS3_NN(const char *, s), "\n", 0) < 0) {
		return s;
	}
	return List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, s), "\r\n", 0x7fffffff)), "\r")), "\n", 0x7fffffff)), "\r");
	return NULL;
}

/* Flash Player's (undocumented) paste of rich text: the text without its markup */
void TextField_insertXMLText(TextField *self, int32_t beginIndex, int32_t endIndex, const char *richText, bool pasting)
{
	int32_t _t1;
	int32_t _t2;
	AS3_SELF(self);
	_t1 = beginIndex, _t2 = endIndex, TextField_replaceText((TextField *)self, _t1, _t2, RegExp_stringReplace(richText, RegExp_new(any_str("<[^>]*>"), "g"), any_str("")));
}

void TextField_replaceText(TextField *self, int32_t beginIndex, int32_t endIndex, const char *newText)
{
	AS3_SELF(self);
	AS3_STORE_WB(const char *, self->_text, AS3_CAT(as3_str_substring(AS3_NN(const char *, self->_text), 0, beginIndex), newText, as3_str_substring(AS3_NN(const char *, self->_text), endIndex, 0x7fffffff)));
	AS3_STORE_WB(As3List *, self->_lines, NULL);
	TextField_autoSizeNow((TextField *)self);
}

const char *TextField_get_htmlText(TextField *self)
{
	AS3_SELF(self);
	return self->_text;
	return NULL;
}

/* the text of the HTML without its tags; <br> and </p> end a line; the usual entities */
void TextField_set_htmlText(TextField *self, const char *value)
{
	const char *out = NULL;
	int32_t i = 0;
	const char *ch = NULL;
	int32_t end = 0;
	const char *tag = NULL;
	int32_t semi = 0;
	const char *ent = NULL;
	const char *rep = NULL;
	AS3_SELF(self);
	value = NativeText_screen(value);
	/* port/texts.json "screen", as in set text */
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
			if (((as3_streq(tag, "br") || as3_streq(tag, "br/")) || as3_streq(tag, "br /")) || as3_streq(tag, "/p")) {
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
	TextField_set_text((TextField *)self, out);
}

int32_t TextField_get_length(TextField *self)
{
	AS3_SELF(self);
	return as3_strlen(AS3_NN(const char *, self->_text));
	return 0;
}

uint32_t TextField_get_textColor(TextField *self)
{
	AS3_SELF(self);
	return AS3_UINT((any_is_null(AS3_NN(TextFormat *, self->_format)->color) ? 0 : (Number)(AS3_UINT(any_to_num(AS3_NN(TextFormat *, self->_format)->color)))));
	return 0;
}

void TextField_set_textColor(TextField *self, uint32_t value)
{
	AS3_SELF(self);
	AS3_STORE_WB_ANY(AS3_NN(TextFormat *, self->_format)->color, any_num(value));
	self->_formatIsDefault = false;
}

/* ---- size -------------------------------------------------------------------------------- */
const char *TextField_get_autoSize(TextField *self)
{
	AS3_SELF(self);
	return self->_autoSize;
	return NULL;
}

void TextField_set_autoSize(TextField *self, const char *value)
{
	AS3_SELF(self);
	if (((!as3_streq(value, "none") && !as3_streq(value, "left")) && !as3_streq(value, "center")) && !as3_streq(value, "right")) {
		as3_throw(any_obj(ArgumentError_new("Error #2008: Parameter autoSize must be one of the accepted values.", 2008)));
	}
	AS3_STORE_WB(const char *, self->_autoSize, value);
	TextField_autoSizeNow((TextField *)self);
}

bool TextField_get_wordWrap(TextField *self)
{
	AS3_SELF(self);
	return self->_wordWrap;
	return false;
}

void TextField_set_wordWrap(TextField *self, bool value)
{
	AS3_SELF(self);
	self->_wordWrap = value;
	AS3_STORE_WB(As3List *, self->_lines, NULL);
	TextField_autoSizeNow((TextField *)self);
}

bool TextField_get_multiline(TextField *self)
{
	AS3_SELF(self);
	return self->_multiline;
	return false;
}

void TextField_set_multiline(TextField *self, bool value)
{
	AS3_SELF(self);
	self->_multiline = value;
}

Number TextField_get_width(TextField *self)
{
	AS3_SELF(self);
	return (self->_width * self->scaleX);
	return NAN;
}

void TextField_set_width(TextField *self, Number value)
{
	AS3_SELF(self);
	self->_width = Math_max(0, value);
	AS3_STORE_WB(As3List *, self->_lines, NULL);
	TextField_autoSizeNow((TextField *)self);
}

Number TextField_get_height(TextField *self)
{
	AS3_SELF(self);
	return (self->_height * self->scaleY);
	return NAN;
}

void TextField_set_height(TextField *self, Number value)
{
	AS3_SELF(self);
	self->_height = Math_max(0, value);
}

As3List *TextField_contentRect(TextField *self)
{
	AS3_SELF(self);
	return LIST(any_num(0), any_num(0), any_num(self->_width), any_num(self->_height));
	return NULL;
}

/* contentRect without its Array (bounds are asked every frame; audit SINIR_METIN_SES, 2026-11-26) */
bool TextField_contentBox(TextField *self)
{
	AS3_SELF(self);
	DisplayObject_boxL = 0;
	DisplayObject_boxT = 0;
	DisplayObject_boxR = self->_width;
	DisplayObject_boxB = self->_height;
	return true;
	return false;
}

void TextField_autoSizeNow(TextField *self)
{
	Number w = NAN;
	Number h = NAN;
	AS3_SELF(self);
	if (as3_streq(self->_autoSize, "none")) {
		return;
	}
	w = (TextField_get_textWidth(self) + 4);
	h = (TextField_get_textHeight(self) + 4);
	if (!self->_wordWrap) {
		if (as3_streq(self->_autoSize, "center")) {
			self->x += ((Number)((self->_width - w)) / 2);
		} else if (as3_streq(self->_autoSize, "right")) {
			self->x += (self->_width - w);
		}
		self->_width = w;
	}
	self->_height = h;
}

/* ---- layout ------------------------------------------------------------------------------ */
int32_t TextField_widthOf(TextField *self, const char *s)
{
	int32_t w = 0;
	const char *f = NULL;
	int32_t size = 0;
	int32_t spacing = 0;
	int32_t i = 0;
	const char *_t1;
	int32_t _t2;
	int32_t _t3;
	Number _t4;
	AS3_SELF(self);
	w = 0;
	f = TextField_fontName((TextField *)self);
	size = TextField_fontSize((TextField *)self);
	spacing = (any_is_null(AS3_NN(TextFormat *, self->_format)->letterSpacing) ? 0 : AS3_INT(any_to_num(AS3_NN(TextFormat *, self->_format)->letterSpacing)));
	for (i = 0; i < as3_strlen(AS3_NN(const char *, s)); i++) {
		_t4 = (_t3 = w, ((int64_t)_t3 + ((int64_t)(_t1 = f, _t2 = size, TextRender_advance(_t1, _t2, AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, s), i)))) + spacing))), w = AS3_INT(_t4), _t4;
	}
	return w;
	return 0;
}

As3List *TextField_layout(TextField *self)
{
	Number maxW = NAN;
	As3List *paragraphs = NULL;
	int32_t start = 0;
	int32_t p = 0;
	const char *para = NULL;
	int32_t from = 0;
	int32_t best = 0;
	int32_t i = 0;
	const char *line = NULL;
	Any _t1;
	Any _t2;
	Any _t3;
	Any _t4;
	Number _t5;
	AS3_SELF(self);
	if (self->_lines != NULL) {
		return self->_lines;
	}
	AS3_STORE_WB(As3List *, self->_lines, List_new());
	maxW = (self->_width - 4);
	paragraphs = as3_str_split(AS3_NN(const char *, self->_text), "\r", 0x7fffffff);
	start = 0;
	for (p = 0; (int64_t)p < (int64_t)(AS3_NN(As3List *, paragraphs)->length); p++) {
		para = any_coerce_str(List_get(paragraphs, p));
		if (!self->_wordWrap || (TextField_widthOf((TextField *)self, para) <= maxW)) {
			List_push(AS3_NN(As3List *, self->_lines), any_obj((_t1 = any_num(start), _t2 = any_num(as3_strlen(AS3_NN(const char *, para))), LIST(_t1, _t2, any_num(TextField_widthOf((TextField *)self, para))))));
		} else {
			/* whole words while they fit; a word longer than the line is broken by characters */
			from = 0;
			while (from < as3_strlen(AS3_NN(const char *, para))) {
				best = (-1);
				for (i = (int32_t)(uint32_t)(((int64_t)from + 1)); i <= as3_strlen(AS3_NN(const char *, para)); i++) {
					if ((i == as3_strlen(AS3_NN(const char *, para))) || as3_streq(as3_str_charAt(AS3_NN(const char *, para), i), " ")) {
						if (TextField_widthOf((TextField *)self, as3_str_substring(AS3_NN(const char *, para), from, i)) <= maxW) {
							best = i;
						} else {
							break;
						}
					}
				}
				if (best < 0) {
					best = (int32_t)(uint32_t)(((int64_t)from + 1));
					while ((best < as3_strlen(AS3_NN(const char *, para))) && (TextField_widthOf((TextField *)self, as3_str_substring(AS3_NN(const char *, para), from, (Number)(((int64_t)best + 1)))) <= maxW)) {
						best++;
					}
				}
				line = as3_str_substring(AS3_NN(const char *, para), from, best);
				List_push(AS3_NN(As3List *, self->_lines), any_obj((_t3 = any_num(((int64_t)start + from)), _t4 = any_num(as3_strlen(AS3_NN(const char *, line))), LIST(_t3, _t4, any_num(TextField_widthOf((TextField *)self, line))))));
				from = best;
				while ((from < as3_strlen(AS3_NN(const char *, para))) && as3_streq(as3_str_charAt(AS3_NN(const char *, para), from), " ")) {
					from++;
				}
			}
		}
		_t5 = ((int64_t)start + ((int64_t)(as3_strlen(AS3_NN(const char *, para))) + 1)), start = AS3_INT(_t5), _t5;
	}
	return self->_lines;
	return NULL;
}

int32_t TextField_lineHeight(TextField *self)
{
	int32_t leading = 0;
	const char *_t1;
	AS3_SELF(self);
	leading = (any_is_null(AS3_NN(TextFormat *, self->_format)->leading) ? 0 : AS3_INT(any_to_num(AS3_NN(TextFormat *, self->_format)->leading)));
	return (int32_t)(uint32_t)(((int64_t)(_t1 = TextField_fontName((TextField *)self), TextRender_lineHeight(_t1, TextField_fontSize((TextField *)self))) + leading));
	return 0;
}

int32_t TextField_get_numLines(TextField *self)
{
	AS3_SELF(self);
	return (int32_t)(AS3_NN(As3List *, TextField_layout((TextField *)self))->length);
	return 0;
}

Number TextField_get_textWidth(TextField *self)
{
	Number w = NAN;
	As3List *lines = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	w = 0;
	lines = TextField_layout((TextField *)self);
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, lines)->length); i++) {
		w = Math_max(w, any_to_num(dyn_index_in(&TextField_class, List_get(lines, i), any_num(2))));
	}
	return w;
	return NAN;
}

Number TextField_get_textHeight(TextField *self)
{
	As3List *lines = NULL;
	uint32_t _t1;
	AS3_SELF(self);
	lines = TextField_layout((TextField *)self);
	if (as3_strlen(AS3_NN(const char *, self->_text)) == 0) {
		return 0;
	}
	return (_t1 = AS3_NN(As3List *, lines)->length, ((Number)_t1 * (TextField_lineHeight((TextField *)self))));
	return NAN;
}

TextLineMetrics *TextField_getLineMetrics(TextField *self, int32_t lineIndex)
{
	As3List *lines = NULL;
	Number asc = NAN;
	Number desc = NAN;
	Number leading = NAN;
	const char *_t1;
	const char *_t2;
	Number _t3;
	AS3_SELF(self);
	lines = TextField_layout((TextField *)self);
	if ((lineIndex < 0) || ((int64_t)lineIndex >= (int64_t)(AS3_NN(As3List *, lines)->length))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	asc = (_t1 = TextField_fontName((TextField *)self), TextRender_ascent(_t1, TextField_fontSize((TextField *)self)));
	desc = (_t2 = TextField_fontName((TextField *)self), TextRender_descent(_t2, TextField_fontSize((TextField *)self)));
	leading = (any_is_null(AS3_NN(TextFormat *, self->_format)->leading) ? 0 : any_to_num(AS3_NN(TextFormat *, self->_format)->leading));
	return (_t3 = TextField_lineX((TextField *)self, any_to_num(dyn_index_in(&TextField_class, List_get(lines, lineIndex), any_num(2)))), TextLineMetrics_new(_t3, any_to_num(dyn_index_in(&TextField_class, List_get(lines, lineIndex), any_num(2))), ((asc + desc) + leading), asc, desc, leading));
	return NULL;
}

const char *TextField_getLineText(TextField *self, int32_t lineIndex)
{
	As3List *lines = NULL;
	AS3_SELF(self);
	lines = TextField_layout((TextField *)self);
	if ((lineIndex < 0) || ((int64_t)lineIndex >= (int64_t)(AS3_NN(As3List *, lines)->length))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	return as3_str_substr(AS3_NN(const char *, self->_text), any_to_num(dyn_index_in(&TextField_class, List_get(lines, lineIndex), any_num(0))), any_to_num(dyn_index_in(&TextField_class, List_get(lines, lineIndex), any_num(1))));
	return NULL;
}

int32_t TextField_getLineLength(TextField *self, int32_t lineIndex)
{
	AS3_SELF(self);
	return as3_strlen(AS3_NN(const char *, TextField_getLineText((TextField *)self, lineIndex)));
	return 0;
}

int32_t TextField_getLineOffset(TextField *self, int32_t lineIndex)
{
	As3List *lines = NULL;
	AS3_SELF(self);
	lines = TextField_layout((TextField *)self);
	if ((lineIndex < 0) || ((int64_t)lineIndex >= (int64_t)(AS3_NN(As3List *, lines)->length))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	return AS3_INT(any_to_num(dyn_index_in(&TextField_class, List_get(lines, lineIndex), any_num(0))));
	return 0;
}

int32_t TextField_getLineIndexOfChar(TextField *self, int32_t charIndex)
{
	As3List *lines = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	lines = TextField_layout((TextField *)self);
	for (i = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, lines)->length) - 1)); i >= 0; i--) {
		if (charIndex >= any_to_num(dyn_index_in(&TextField_class, List_get(lines, i), any_num(0)))) {
			return i;
		}
	}
	return (-1);
	return 0;
}

int32_t TextField_get_scrollV(TextField *self)
{
	AS3_SELF(self);
	return self->_scrollV;
	return 0;
}

void TextField_set_scrollV(TextField *self, int32_t value)
{
	AS3_SELF(self);
	self->_scrollV = AS3_INT(Math_max(1, Math_min(value, TextField_get_maxScrollV(self))));
}

int32_t TextField_get_maxScrollV(TextField *self)
{
	int32_t visible = 0;
	Number _t1;
	AS3_SELF(self);
	visible = AS3_INT(Math_max(1, AS3_INT((_t1 = ((self->_height - 4)), ((Number)_t1 / (Math_max(1, TextField_lineHeight((TextField *)self))))))));
	return AS3_INT(Math_max(1, (Number)(((int64_t)((int64_t)(TextField_get_numLines(self)) - visible) + 1))));
	return 0;
}

int32_t TextField_get_bottomScrollV(TextField *self)
{
	int32_t visible = 0;
	Number _t1;
	AS3_SELF(self);
	visible = AS3_INT(Math_max(1, AS3_INT((_t1 = ((self->_height - 4)), ((Number)_t1 / (Math_max(1, TextField_lineHeight((TextField *)self))))))));
	return AS3_INT(Math_min(TextField_get_numLines(self), (Number)(((int64_t)((int64_t)self->_scrollV + visible) - 1))));
	return 0;
}

int32_t TextField_get_maxScrollH(TextField *self)
{
	AS3_SELF(self);
	return AS3_INT(Math_max(0, AS3_INT(((TextField_get_textWidth(self) + 4) - self->_width))));
	return 0;
}

void TextField_setSelection(TextField *self, int32_t beginIndex, int32_t endIndex)
{
	AS3_SELF(self);
}

int32_t TextField_get_selectionBeginIndex(TextField *self)
{
	AS3_SELF(self);
	return 0;
	return 0;
}

int32_t TextField_get_selectionEndIndex(TextField *self)
{
	AS3_SELF(self);
	return 0;
	return 0;
}

int32_t TextField_get_caretIndex(TextField *self)
{
	AS3_SELF(self);
	return 0;
	return 0;
}

Number TextField_lineX(TextField *self, Number lineWidth)
{
	const char *align = NULL;
	AS3_SELF(self);
	align = AS3_NN(TextFormat *, self->_format)->align;
	if (as3_streq(align, "center")) {
		return (2 + floor(((Number)(((self->_width - 4) - lineWidth)) / 2)));
	}
	if (as3_streq(align, "right") || as3_streq(align, "end")) {
		return ((self->_width - 2) - lineWidth);
	}
	return 2;
	return NAN;
}

/* ---- drawing ----------------------------------------------------------------------------- */
bool TextField_pixelContent(TextField *self)
{
	AS3_SELF(self);
	return true;
	return false;
}

void TextField_renderContent(TextField *self, BitmapData *target, As3List *m, As3List *ct)
{
	As3List *lines = NULL;
	int32_t lh = 0;
	uint32_t color = 0;
	int32_t i = 0;
	Number y = NAN;
	const char *s = NULL;
	BitmapData *_t1;
	const char *_t2;
	int32_t _t3;
	const char *_t4;
	Number _t5;
	AS3_SELF(self);
	if (self->background) {
		TextField_fillBox(target, m, ct, 0, 0, self->_width, self->_height, self->backgroundColor);
	}
	if (self->border) {
		TextField_fillBox(target, m, ct, 0, 0, self->_width, 1, self->borderColor);
		TextField_fillBox(target, m, ct, 0, (self->_height - 1), self->_width, 1, self->borderColor);
		TextField_fillBox(target, m, ct, 0, 0, 1, self->_height, self->borderColor);
		TextField_fillBox(target, m, ct, (self->_width - 1), 0, 1, self->_height, self->borderColor);
	}
	lines = TextField_layout((TextField *)self);
	lh = TextField_lineHeight((TextField *)self);
	color = TextField_get_textColor(self);
	for (i = (int32_t)(uint32_t)(((int64_t)self->_scrollV - 1)); (int64_t)i < (int64_t)(AS3_NN(As3List *, lines)->length); i++) {
		y = (2 + ((Number)(((int64_t)i - (((int64_t)self->_scrollV - 1)))) * lh));
		if (y > self->_height) {
			break;
		}
		s = as3_str_substr(AS3_NN(const char *, self->_text), any_to_num(dyn_index_in(&TextField_class, List_get(lines, i), any_num(0))), any_to_num(dyn_index_in(&TextField_class, List_get(lines, i), any_num(1))));
		if (self->displayAsPassword) {
			s = List_join(AS3_NN(As3List *, List_newLength((Number)(((int64_t)(as3_strlen(AS3_NN(const char *, s))) + 1)))), "*");
		}
		_t1 = target, _t2 = TextField_fontName((TextField *)self), _t3 = TextField_fontSize((TextField *)self), _t4 = s, _t5 = (TextField_lineX((TextField *)self, any_to_num(dyn_index_in(&TextField_class, List_get(lines, i), any_num(2)))) - self->scrollH), TextRender_drawText(_t1, _t2, _t3, _t4, _t5, y, color, any_to_num(List_get(m, 0)), any_to_num(List_get(m, 1)), any_to_num(List_get(m, 2)), any_to_num(List_get(m, 3)), any_to_num(List_get(m, 4)), any_to_num(List_get(m, 5)), any_to_num(List_get(ct, 0)), any_to_num(List_get(ct, 1)), any_to_num(List_get(ct, 2)), any_to_num(List_get(ct, 3)), any_to_num(List_get(ct, 4)), any_to_num(List_get(ct, 5)), any_to_num(List_get(ct, 6)), any_to_num(List_get(ct, 7)));
	}
}

/* an axis-aligned box of the field (background, border) into the target */
void TextField_fillBox(BitmapData *target, As3List *m, As3List *ct, Number x, Number y, Number w, Number h, uint32_t color)
{
	Number x0 = NAN;
	Number y0_ = NAN;
	Number x1 = NAN;
	Number y1_ = NAN;
	int32_t r = 0;
	int32_t g = 0;
	int32_t b = 0;
	int32_t a = 0;
	int32_t left = 0;
	int32_t top = 0;
	int32_t right = 0;
	int32_t bottom = 0;
	uint32_t argb = 0;
	int32_t py = 0;
	int32_t px = 0;
	Rectangle _t1;
	int32_t _t2;
	int32_t _t3;
	uint32_t _t4;
	x0 = any_to_num(any_add(any_num(((any_to_num(List_get(m, 0)) * x) + (any_to_num(List_get(m, 2)) * y))), List_get(m, 4)));
	y0_ = any_to_num(any_add(any_num(((any_to_num(List_get(m, 1)) * x) + (any_to_num(List_get(m, 3)) * y))), List_get(m, 5)));
	x1 = any_to_num(any_add(any_num(((any_to_num(List_get(m, 0)) * ((x + w))) + (any_to_num(List_get(m, 2)) * ((y + h))))), List_get(m, 4)));
	y1_ = any_to_num(any_add(any_num(((any_to_num(List_get(m, 1)) * ((x + w))) + (any_to_num(List_get(m, 3)) * ((y + h))))), List_get(m, 5)));
	r = AS3_INT(Math_max(0, Math_min(255, any_to_num(any_add(any_num(((((AS3_SAR((int32_t)(color), 16)) & 255)) * any_to_num(List_get(ct, 0)))), List_get(ct, 4))))));
	g = AS3_INT(Math_max(0, Math_min(255, any_to_num(any_add(any_num(((((AS3_SAR((int32_t)(color), 8)) & 255)) * any_to_num(List_get(ct, 1)))), List_get(ct, 5))))));
	b = AS3_INT(Math_max(0, Math_min(255, any_to_num(any_add(any_num(((((int32_t)(color) & 255)) * any_to_num(List_get(ct, 2)))), List_get(ct, 6))))));
	a = AS3_INT(Math_max(0, Math_min(255, any_to_num(any_add(any_num((255 * any_to_num(List_get(ct, 3)))), List_get(ct, 7))))));
	if (a == 0) {
		return;
	}
	left = AS3_INT(Math_round(Math_min(x0, x1)));
	top = AS3_INT(Math_round(Math_min(y0_, y1_)));
	right = AS3_INT(Math_round(Math_max(x0, x1)));
	bottom = AS3_INT(Math_round(Math_max(y0_, y1_)));
	argb = AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(a)) << (24 & 31)))) | (((int32_t)((uint32_t)r << (16 & 31))))) | (((int32_t)((uint32_t)g << (8 & 31))))) | b));
	if (a == 255) {
		_t1 = (*Rectangle_alloc(left, top, (Number)(((int64_t)right - left)), (Number)(((int64_t)bottom - top)))), BitmapData_fillRect((BitmapData *)target, _t1, argb);
		return;
	}
	for (py = top; py < bottom; py++) {
		for (px = left; px < right; px++) {
			_t2 = px, _t3 = py, BitmapData_setPixel32((BitmapData *)target, _t2, _t3, (_t4 = argb, TextField_blend(_t4, BitmapData_getPixel32((BitmapData *)target, px, py))));
		}
	}
}

uint32_t TextField_blend(uint32_t src, uint32_t dst)
{
	Number sa = NAN;
	Number da = NAN;
	Number oa = NAN;
	int32_t r = 0;
	int32_t g = 0;
	int32_t b = 0;
	sa = ((Number)(AS3_SHR((int32_t)(src), 24)) / 255);
	da = ((Number)(AS3_SHR((int32_t)(dst), 24)) / 255);
	oa = (sa + (da * ((1 - sa))));
	if (oa <= 0) {
		return 0;
	}
	r = AS3_INT(Math_round(((Number)((((((AS3_SAR((int32_t)(src), 16)) & 255)) * sa) + (((((AS3_SAR((int32_t)(dst), 16)) & 255)) * da) * ((1 - sa))))) / oa)));
	g = AS3_INT(Math_round(((Number)((((((AS3_SAR((int32_t)(src), 8)) & 255)) * sa) + (((((AS3_SAR((int32_t)(dst), 8)) & 255)) * da) * ((1 - sa))))) / oa)));
	b = AS3_INT(Math_round(((Number)((((((int32_t)(src) & 255)) * sa) + (((((int32_t)(dst) & 255)) * da) * ((1 - sa))))) / oa)));
	return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(Math_round((oa * 255)))) << (24 & 31)))) | (((int32_t)((uint32_t)r << (16 & 31))))) | (((int32_t)((uint32_t)g << (8 & 31))))) | b));
	return 0;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TextField_fields(TextField *self)
{
	AS3_STORE_WB(const char *, self->antiAliasType, "normal");
	AS3_STORE_WB(const char *, self->gridFitType, "pixel");
	self->sharpness = 0;
	self->thickness = 0;
	self->embedFonts = false;
	self->selectable = true;
	AS3_STORE_WB(const char *, self->type, "dynamic");
	self->background = false;
	self->backgroundColor = AS3_UINT(0xFFFFFF);
	self->border = false;
	self->borderColor = AS3_UINT(0x000000);
	self->maxChars = 0;
	self->displayAsPassword = false;
	self->condenseWhite = false;
	self->mouseWheelEnabled = true;
	self->alwaysShowSelection = false;
	self->useRichTextClipboard = false;
	self->styleSheet = ANY_NULL;
	self->scrollH = 0;
	AS3_STORE_WB(const char *, self->_text, "");
	self->_formatIsDefault = true;
	AS3_STORE_WB(const char *, self->_autoSize, "none");
	self->_wordWrap = false;
	self->_multiline = false;
	self->_width = 100;
	self->_height = 100;
	self->_scrollV = 1;
}

bool TextField_inited;
void TextField_static_init(void)
{
	if (TextField_inited)
		return;
	TextField_inited = true;
	InteractiveObject_static_init();
}
