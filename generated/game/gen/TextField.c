/* flash/text/TextField.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT TextField_gvt = {
	.DisplayObject_contentRect = (void *)TextField_contentRect,
	.DisplayObject_contentBox = (void *)TextField_contentBox,
	.DisplayObject_renderContent = (void *)TextField_renderContent,
	.DisplayObject_sigOf = (void *)DisplayObject_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObject_addBounds,
	.DisplayObject_get_width = (void *)TextField_get_width,
	.DisplayObject_set_width = (void *)TextField_set_width,
	.DisplayObject_get_height = (void *)TextField_get_height,
	.DisplayObject_set_height = (void *)TextField_set_height,
	.DisplayObject_contentHitTest = (void *)DisplayObject_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObject_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObject_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObject_renderTree,
	.DisplayObject_contentCacheKey = (void *)DisplayObject_contentCacheKey,
	.DisplayObject_pixelContent = (void *)TextField_pixelContent,
	.DisplayObject_contentRecordable = (void *)DisplayObject_contentRecordable,
	.DisplayObject_drawContent = (void *)DisplayObject_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef TextField_gcRefs[] = {
	{(uint16_t)offsetof(TextField, _listeners), 1},
	{(uint16_t)offsetof(TextField, _dispatchTarget), 1},
	{(uint16_t)offsetof(TextField, name), 0},
	{(uint16_t)offsetof(TextField, _mask), 0},
	{(uint16_t)offsetof(TextField, _maskOwner), 0},
	{(uint16_t)offsetof(TextField, _parent), 0},
	{(uint16_t)offsetof(TextField, loadedBy), 0},
	{(uint16_t)offsetof(TextField, blendMode), 0},
	{(uint16_t)offsetof(TextField, filters), 0},
	{(uint16_t)offsetof(TextField, scrollRect), 0},
	{(uint16_t)offsetof(TextField, opaqueBackground), 1},
	{(uint16_t)offsetof(TextField, accessibilityProperties), 1},
	{(uint16_t)offsetof(TextField, scale9Grid), 0},
	{(uint16_t)offsetof(TextField, _cacheBd), 0},
	{(uint16_t)offsetof(TextField, _ct), 0},
	{(uint16_t)offsetof(TextField, focusRect), 1},
	{(uint16_t)offsetof(TextField, contextMenu), 1},
	{(uint16_t)offsetof(TextField, antiAliasType), 0},
	{(uint16_t)offsetof(TextField, gridFitType), 0},
	{(uint16_t)offsetof(TextField, type), 0},
	{(uint16_t)offsetof(TextField, restrict_), 0},
	{(uint16_t)offsetof(TextField, styleSheet), 1},
	{(uint16_t)offsetof(TextField, _text), 0},
	{(uint16_t)offsetof(TextField, _format), 0},
	{(uint16_t)offsetof(TextField, _default), 0},
	{(uint16_t)offsetof(TextField, _autoSize), 0},
	{(uint16_t)offsetof(TextField, _lines), 0},
};
const As3Class TextField_class = {
	"TextField", &InteractiveObject_class, (void *(*)(void))TextField_new,
	.gvt = &TextField_gvt,
	.gcRefs = TextField_gcRefs,
	.gcRefCount = 27,
};

TextField *TextField_new(void)
{
	if (!TextField_inited)
		TextField_static_init();
	TextField *self = as3_alloc_class_obj(sizeof *self);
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
	AS3_STORE_FIELD(TextFormat *, self, self->_default, TextFormat_new("Times New Roman", any_num(12), any_num(0), any_bool(false), any_bool(false), any_bool(false), "", "", "left", any_num(0), any_num(0), any_num(0), any_num(0)));
	AS3_STORE_FIELD(TextFormat *, self, self->_format, TextFormat_copy((TextFormat *)self->_default));
	/* the platform sends a key event to stage.focus when it is set (platform/flash/flash_port.c): */
	/* an INPUT field that has it edits its text here */
	V_EventDispatcher_addEventListener(self, KeyboardEvent_KEY_DOWN, any_fn(self, (void *)TextField_keyDown), false, 0, false);
	V_EventDispatcher_addEventListener(self, MouseEvent_MOUSE_DOWN, any_fn(self, (void *)TextField_mouseDown), false, 0, false);
	V_EventDispatcher_addEventListener(self, MouseEvent_MOUSE_MOVE, any_fn(self, (void *)TextField_mouseMove), false, 0, false);
	V_EventDispatcher_addEventListener(self, MouseEvent_MOUSE_UP, any_fn(self, (void *)TextField_mouseUp), false, 0, false);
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
	AS3_STORE_FIELD(TextFormat *, self, self->_default, TextFormat_copy((TextFormat *)self->_default));
	TextFormat_mergeFrom((TextFormat *)self->_default, f);
	if (as3_strlen(AS3_NN(const char *, self->_text)) == 0) {
		AS3_STORE_FIELD(TextFormat *, self, self->_format, TextFormat_copy((TextFormat *)self->_default));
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
		AS3_STORE_FIELD(As3List *, self, self->_lines, NULL);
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
	cr = TextField_toCR(value);
	/* the same text in the default format: nothing changes, the lines stay laid out. Flixel's FlxText and */
	/* the games set their text every frame; each set laid it out again, character by character (Kingdom: */
	/* ~10% of the 3DS's time in TextField.widthOf / TextRender.advance, azahar_profile.py 2026-11-27) */
	if ((as3_streq(cr, self->_text) && self->_formatIsDefault) && (self->_lines != NULL)) {
		return;
	}
	AS3_STORE_FIELD(const char *, self, self->_text, cr);
	self->_scrollV = 1;
	/* a new text starts at its top (an old scroll position showed nothing) */
	self->scrollH = 0;
	self->_selBegin = (self->_selEnd = as3_strlen(AS3_NN(const char *, cr)));
	if (!self->_formatIsDefault) {
		AS3_STORE_FIELD(TextFormat *, self, self->_format, TextFormat_copy((TextFormat *)self->_default));
		self->_formatIsDefault = true;
	}
	AS3_STORE_FIELD(As3List *, self, self->_lines, NULL);
	TextField_autoSizeNow((TextField *)self);
}

void TextField_appendText(TextField *self, const char *newText)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(const char *, self, self->_text, AS3_CAT(self->_text, TextField_toCR(newText)));
	self->_selBegin = (self->_selEnd = as3_strlen(AS3_NN(const char *, self->_text)));
	AS3_STORE_FIELD(As3List *, self, self->_lines, NULL);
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
	_t1 = beginIndex, _t2 = endIndex, TextField_replaceText((TextField *)self, _t1, _t2, ((RegExp_inited ? (void)0 : RegExp_static_init()), RegExp_stringReplace(richText, RegExp_new(any_str("<[^>]*>"), "g"), any_str(""))));
}

void TextField_replaceText(TextField *self, int32_t beginIndex, int32_t endIndex, const char *newText)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(const char *, self, self->_text, AS3_CAT(as3_str_substring(AS3_NN(const char *, self->_text), 0, beginIndex), newText, as3_str_substring(AS3_NN(const char *, self->_text), endIndex, 0x7fffffff)));
	self->_scrollV = 1;
	self->scrollH = 0;
	self->_selBegin = (self->_selEnd = as3_strlen(AS3_NN(const char *, self->_text)));
	AS3_STORE_FIELD(As3List *, self, self->_lines, NULL);
	TextField_autoSizeNow((TextField *)self);
}

/* as Flash: each line a paragraph, so that what a game adds after it starts a new line (htmlText +=). */
/* ADAPTATION: no TEXTFORMAT and FONT markup around them (the setter reads no formats); a field with one */
/* line gives its text as it is. */
const char *TextField_get_htmlText(TextField *self)
{
	const char *align = NULL;
	As3List *lines = NULL;
	const char *out = NULL;
	int32_t i = 0;
	const char *line = NULL;
	As3StrOwn out_own = {0};
	AS3_SELF(self);
	if (!(TextField_get_multiline(self)) || (as3_strlen(AS3_NN(const char *, self->_text)) == 0)) {
		return self->_text;
	}
	align = ((AS3_NN(TextFormat *, self->_format)->align == NULL) ? "LEFT" : as3_str_toUpperCase(AS3_NN(const char *, as3_String(AS3_NN(TextFormat *, self->_format)->align))));
	lines = as3_str_split(AS3_NN(const char *, self->_text), "\r", 0x7fffffff);
	out = "";
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, lines)->length); i++) {
		line = List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, any_String(List_get(lines, i))), "&", 0x7fffffff)), "&amp;")), "<", 0x7fffffff)), "&lt;")), ">", 0x7fffffff)), "&gt;");
		out = AS3_CAT_OWN(&out_own, out, AS3_CAT("<P ALIGN=\"", align, "\">", line, "</P>"));
	}
	return out;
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
	AS3_STORE_FIELD(const char *, self, self->_autoSize, value);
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
	AS3_STORE_FIELD(As3List *, self, self->_lines, NULL);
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
	AS3_STORE_FIELD(As3List *, self, self->_lines, NULL);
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
	const char *f = NULL;
	int32_t size = 0;
	int32_t spacing = 0;
	AS3_SELF(self);
	f = TextField_fontName((TextField *)self);
	size = TextField_fontSize((TextField *)self);
	spacing = (any_is_null(AS3_NN(TextFormat *, self->_format)->letterSpacing) ? 0 : AS3_INT(any_to_num(AS3_NN(TextFormat *, self->_format)->letterSpacing)));
	/* the font's advances over the UTF-8 text (a code point may take more than one byte) */
	return AS3_INT((TextRender_advanceText(f, size, s) + ((Number)spacing * (as3_strlen(AS3_NN(const char *, s))))));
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
	AS3_STORE_FIELD(As3List *, self, self->_lines, List_new());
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
	int32_t n = 0;
	AS3_SELF(self);
	n = as3_strlen(AS3_NN(const char *, self->_text));
	self->_selBegin = ((beginIndex < 0) ? 0 : ((beginIndex > n) ? n : beginIndex));
	self->_selEnd = ((endIndex < 0) ? 0 : ((endIndex > n) ? n : endIndex));
	TextField_ensureCaretVisible((TextField *)self);
}

int32_t TextField_get_selectionBeginIndex(TextField *self)
{
	AS3_SELF(self);
	return ((self->_selBegin < self->_selEnd) ? self->_selBegin : self->_selEnd);
	return 0;
}

int32_t TextField_get_selectionEndIndex(TextField *self)
{
	AS3_SELF(self);
	return ((self->_selBegin < self->_selEnd) ? self->_selEnd : self->_selBegin);
	return 0;
}

int32_t TextField_get_caretIndex(TextField *self)
{
	AS3_SELF(self);
	return self->_selEnd;
	return 0;
}

/* ---- input (type INPUT, with the stage's focus) ------------------------------------------ */
/* the platform sends a key event to stage.focus (platform/flash/flash_port.c key_event) */
void TextField_keyDown(TextField *self, KeyboardEvent *e)
{
	int32_t code = 0;
	Point *pt = NULL;
	As3List *last = NULL;
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	if ((!as3_streq(self->type, TextFieldType_INPUT) || (DisplayObject_get_stage((DisplayObject *)self) == NULL)) || ((void *)AS3_NN(Stage *, DisplayObject_get_stage((DisplayObject *)self))->focus != (void *)self)) {
		return;
	}
	code = (int32_t)(AS3_NN(KeyboardEvent *, e)->keyCode);
	if (code == 8) {
		/* BACKSPACE */
		TextField_edited((TextField *)self, true);
		return;
	}
	if (code == 46) {
		/* DELETE */
		TextField_edited((TextField *)self, false);
		return;
	}
	if (code == 37) {
		/* LEFT */
		TextField_moveCaret((TextField *)self, (-1));
		return;
	}
	if (code == 39) {
		/* RIGHT */
		TextField_moveCaret((TextField *)self, 1);
		return;
	}
	if ((code == 38) || (code == 40)) {
		/* UP / DOWN: the same x on the line above/below */
		if (!self->_multiline) {
			return;
		}
		pt = TextField_caretPoint((TextField *)self);
		self->_selBegin = (self->_selEnd = (_t1 = pt->x, TextField_indexAt((TextField *)self, _t1, (_t2 = pt->y, (_t2 + (((code == 38) ? (-(Number)(TextField_lineHeight((TextField *)self))) : TextField_lineHeight((TextField *)self))))))));
		TextField_ensureCaretVisible((TextField *)self);
		return;
	}
	if (code == 36) {
		/* HOME: the line's start (the whole text when not multiline) */
		self->_selBegin = (self->_selEnd = AS3_INT(any_to_num((self->_multiline ? List_get(TextField_lineOf((TextField *)self, TextField_get_selectionEndIndex(self)), 0) : any_num(0)))));
		TextField_ensureCaretVisible((TextField *)self);
		return;
	}
	if (code == 35) {
		/* END: the line's end */
		if (self->_multiline) {
			last = TextField_lineOf((TextField *)self, TextField_get_selectionEndIndex(self));
			self->_selBegin = (self->_selEnd = AS3_INT(any_to_num(any_add(List_get(last, 0), List_get(last, 1)))));
		} else {
			self->_selBegin = (self->_selEnd = as3_strlen(AS3_NN(const char *, self->_text)));
		}
		TextField_ensureCaretVisible((TextField *)self);
		return;
	}
	if ((code == 13) && !self->_multiline) {
		return;
	}
	if ((int64_t)(AS3_NN(KeyboardEvent *, e)->charCode) == (int64_t)0) {
		return;
	}
	TextField_insert((TextField *)self, as3_fromCharCode((int32_t)(AS3_NN(KeyboardEvent *, e)->charCode)));
}

/* the layout line a character index is on (the \r at a line's end counts as that line) */
As3List *TextField_lineOf(TextField *self, int32_t index_)
{
	As3List *lines = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	lines = TextField_layout((TextField *)self);
	if ((int64_t)(AS3_NN(As3List *, lines)->length) == (int64_t)0) {
		return LIST(any_num(0), any_num(0), any_num(0));
	}
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, lines)->length); i++) {
		if (index_ < any_to_num(any_add(any_add(dyn_index_in(&TextField_class, List_get(lines, i), any_num(0)), dyn_index_in(&TextField_class, List_get(lines, i), any_num(1))), any_num(1)))) {
			return ((As3List *)List_getObj(lines, i));
		}
	}
	return ((As3List *)List_getObj(lines, (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, lines)->length) - 1))));
	return NULL;
}

/* the caret's line in view: scrollV follows it (as Flash does while typing or moving) */
void TextField_ensureCaretVisible(TextField *self)
{
	As3List *lines = NULL;
	As3List *line = NULL;
	int32_t row = 0;
	int32_t i = 0;
	int32_t visible = 0;
	Number caretX = NAN;
	int32_t w = 0;
	Number _t1;
	AS3_SELF(self);
	lines = TextField_layout((TextField *)self);
	line = TextField_lineOf((TextField *)self, TextField_get_selectionEndIndex(self));
	row = 0;
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, lines)->length); i++) {
		if (any_eq(List_get(lines, i), any_obj(line))) {
			row = i;
			break;
		}
	}
	visible = AS3_INT(Math_max(1, AS3_INT((_t1 = ((self->_height - 4)), ((Number)_t1 / (Math_max(1, TextField_lineHeight((TextField *)self))))))));
	if (row < ((int64_t)self->_scrollV - 1)) {
		TextField_set_scrollV((TextField *)self, (int32_t)(uint32_t)(((int64_t)row + 1)));
	} else if (row >= ((int64_t)((int64_t)self->_scrollV - 1) + visible)) {
		TextField_set_scrollV((TextField *)self, (int32_t)(uint32_t)(((int64_t)((int64_t)row - visible) + 2)));
	}
	/* the same sideways: the caret stays inside the field's width */
	caretX = TextField_widthOf((TextField *)self, as3_str_substr(AS3_NN(const char *, self->_text), any_to_num(List_get(line, 0)), (TextField_get_selectionEndIndex(self) - any_to_num(List_get(line, 0)))));
	w = (int32_t)(uint32_t)(((int64_t)(AS3_INT(self->_width)) - 4));
	if (caretX < self->scrollH) {
		self->scrollH = AS3_INT(caretX);
	} else if ((w > 0) && (caretX > ((int64_t)self->scrollH + w))) {
		self->scrollH = AS3_INT((caretX - w));
	}
}

/* the caret's place in the field (x: the line's left edge plus its text before the caret) */
Point *TextField_caretPoint(TextField *self)
{
	As3List *lines = NULL;
	As3List *line = NULL;
	int32_t row = 0;
	int32_t i = 0;
	const char *prefix = NULL;
	Number _t1;
	Number _t2;
	int32_t _t3;
	Number _t4;
	AS3_SELF(self);
	lines = TextField_layout((TextField *)self);
	line = TextField_lineOf((TextField *)self, TextField_get_selectionEndIndex(self));
	row = 0;
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, lines)->length); i++) {
		if (any_eq(List_get(lines, i), any_obj(line))) {
			row = i;
			break;
		}
	}
	prefix = as3_str_substr(AS3_NN(const char *, self->_text), any_to_num(List_get(line, 0)), (TextField_get_selectionEndIndex(self) - any_to_num(List_get(line, 0))));
	return (_t2 = (_t1 = TextField_lineX((TextField *)self, any_to_num(List_get(line, 2))), (_t1 + TextField_widthOf((TextField *)self, prefix))), Point_alloc(_t2, (_t4 = (2 + (_t3 = row, ((Number)_t3 * (TextField_lineHeight((TextField *)self))))), (_t4 + ((Number)(TextField_lineHeight((TextField *)self)) / 2)))));
	return NULL;
}

/* the character place nearest to a point of the field (the caret after a click) */
int32_t TextField_indexAt(TextField *self, Number x, Number y)
{
	As3List *lines = NULL;
	int32_t lh = 0;
	int32_t row = 0;
	int32_t start = 0;
	int32_t len = 0;
	Number w = NAN;
	const char *f = NULL;
	int32_t size = 0;
	int32_t spacing = 0;
	int32_t k = 0;
	int32_t a = 0;
	const char *_t1;
	int32_t _t2;
	AS3_SELF(self);
	lines = TextField_layout((TextField *)self);
	if ((int64_t)(AS3_NN(As3List *, lines)->length) == (int64_t)0) {
		return 0;
	}
	lh = TextField_lineHeight((TextField *)self);
	row = ((lh > 0) ? AS3_INT(((Number)((y - 2)) / lh)) : 0);
	row = AS3_INT(((row < 0) ? 0 : (((int64_t)row >= (int64_t)(AS3_NN(As3List *, lines)->length)) ? (Number)(((int64_t)(AS3_NN(As3List *, lines)->length) - 1)) : row)));
	start = AS3_INT(any_to_num(dyn_index_in(&TextField_class, List_get(lines, row), any_num(0))));
	len = AS3_INT(any_to_num(dyn_index_in(&TextField_class, List_get(lines, row), any_num(1))));
	w = TextField_lineX((TextField *)self, any_to_num(dyn_index_in(&TextField_class, List_get(lines, row), any_num(2))));
	f = TextField_fontName((TextField *)self);
	size = TextField_fontSize((TextField *)self);
	spacing = (any_is_null(AS3_NN(TextFormat *, self->_format)->letterSpacing) ? 0 : AS3_INT(any_to_num(AS3_NN(TextFormat *, self->_format)->letterSpacing)));
	for (k = 0; k < len; k++) {
		a = (int32_t)(uint32_t)(((int64_t)(_t1 = f, _t2 = size, TextRender_advance(_t1, _t2, AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, self->_text), (Number)(((int64_t)start + k)))))) + spacing));
		if (x < (w + ((Number)a / 2))) {
			break;
		}
		w += a;
	}
	return (int32_t)(uint32_t)(((int64_t)start + k));
	return 0;
}

void TextField_mouseDown(TextField *self, MouseEvent *e)
{
	AS3_SELF(self);
	if (DisplayObject_get_stage((DisplayObject *)self) == NULL) {
		return;
	}
	if (as3_streq(self->type, TextFieldType_INPUT)) {
		AS3_STORE_WB(InteractiveObject *, AS3_NN(Stage *, DisplayObject_get_stage((DisplayObject *)self))->focus, (InteractiveObject *)self);
	}
	/* as Flash: a click on an input field focuses it */
	if (self->selectable || as3_streq(self->type, TextFieldType_INPUT)) {
		self->_selBegin = (self->_selEnd = (self->_anchor = TextField_indexAt((TextField *)self, AS3_NN(MouseEvent *, e)->localX, AS3_NN(MouseEvent *, e)->localY)));
		self->_dragging = true;
		TextField_ensureCaretVisible((TextField *)self);
	} else {
		self->_dragging = false;
	}
	if (as3_streq(self->type, TextFieldType_INPUT)) {
		TextField_requestKeyboard((TextField *)self);
	}
	/* after the caret: the text goes in where it was clicked */
}

void TextField_mouseMove(TextField *self, MouseEvent *e)
{
	AS3_SELF(self);
	if (!self->_dragging || !(AS3_NN(MouseEvent *, e)->buttonDown)) {
		return;
	}
	self->_selBegin = self->_anchor;
	self->_selEnd = TextField_indexAt((TextField *)self, AS3_NN(MouseEvent *, e)->localX, AS3_NN(MouseEvent *, e)->localY);
	TextField_ensureCaretVisible((TextField *)self);
}

void TextField_mouseUp(TextField *self, MouseEvent *e)
{
	AS3_SELF(self);
	self->_dragging = false;
}

/* the console's on-screen keyboard (SoftKeyboard, the platform): what it gives is typed in, */
/* so maxChars and restrict are applied as for a key */
void TextField_requestKeyboard(TextField *self)
{
	const char *got = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	if (!as3_streq(self->type, TextFieldType_INPUT)) {
		return;
	}
	got = SoftKeyboard_ask(self->_text, self->maxChars, self->restrict_);
	if (got == NULL) {
		return;
	}
	for (i = 0; i < as3_strlen(AS3_NN(const char *, got)); i++) {
		TextField_insert((TextField *)self, as3_str_charAt(AS3_NN(const char *, got), i));
	}
}

/* removes the selection, or one character beside the caret (back: before it) */
void TextField_edited(TextField *self, bool back)
{
	int32_t b = 0;
	int32_t e = 0;
	AS3_SELF(self);
	b = TextField_get_selectionBeginIndex(self);
	e = TextField_get_selectionEndIndex(self);
	if (b == e) {
		if (back) {
			if (b == 0) {
				return;
			}
			b--;
		} else {
			if (e >= as3_strlen(AS3_NN(const char *, self->_text))) {
				return;
			}
			e++;
		}
	}
	AS3_STORE_FIELD(const char *, self, self->_text, AS3_CAT(as3_str_substring(AS3_NN(const char *, self->_text), 0, b), as3_str_substring(AS3_NN(const char *, self->_text), e, 0x7fffffff)));
	self->_selBegin = (self->_selEnd = b);
	AS3_STORE_FIELD(As3List *, self, self->_lines, NULL);
	TextField_autoSizeNow((TextField *)self);
	TextField_ensureCaretVisible((TextField *)self);
	EventDispatcher_dispatchEvent((EventDispatcher *)self, Event_new(Event_CHANGE, false, false));
}

void TextField_moveCaret(TextField *self, int32_t by)
{
	int32_t c = 0;
	AS3_SELF(self);
	c = ((by < 0) ? TextField_get_selectionBeginIndex(self) : TextField_get_selectionEndIndex(self));
	c += by;
	c = ((c < 0) ? 0 : ((c > as3_strlen(AS3_NN(const char *, self->_text))) ? as3_strlen(AS3_NN(const char *, self->_text)) : c));
	self->_selBegin = (self->_selEnd = c);
	TextField_ensureCaretVisible((TextField *)self);
}

void TextField_insert(TextField *self, const char *ch)
{
	int32_t b = 0;
	int32_t e = 0;
	int32_t room = 0;
	Number _t1;
	AS3_SELF(self);
	b = TextField_get_selectionBeginIndex(self);
	e = TextField_get_selectionEndIndex(self);
	if (self->maxChars > 0) {
		room = (int32_t)(uint32_t)(((int64_t)self->maxChars - (((int64_t)(as3_strlen(AS3_NN(const char *, self->_text))) - (((int64_t)e - b))))));
		if (room <= 0) {
			return;
		}
		if (as3_strlen(AS3_NN(const char *, ch)) > room) {
			ch = as3_str_substring(AS3_NN(const char *, ch), 0, room);
		}
	}
	if (!(TextField_allowed((TextField *)self, ch))) {
		return;
	}
	/* TEXT_INPUT first: a listener may prevent it (preventDefault) */
	if (!(EventDispatcher_dispatchEvent((EventDispatcher *)self, (Event *)TextEvent_new(TextEvent_TEXT_INPUT, false, true, ch)))) {
		return;
	}
	AS3_STORE_FIELD(const char *, self, self->_text, AS3_CAT(as3_str_substring(AS3_NN(const char *, self->_text), 0, b), ch, as3_str_substring(AS3_NN(const char *, self->_text), e, 0x7fffffff)));
	self->_selBegin = AS3_INT((_t1 = ((int64_t)b + (as3_strlen(AS3_NN(const char *, ch)))), self->_selEnd = AS3_INT(_t1), _t1));
	AS3_STORE_FIELD(As3List *, self, self->_lines, NULL);
	TextField_autoSizeNow((TextField *)self);
	TextField_ensureCaretVisible((TextField *)self);
	EventDispatcher_dispatchEvent((EventDispatcher *)self, Event_new(Event_CHANGE, false, false));
}

/* restrict: the characters allowed, ranges "a-z"; ^ first: all but them; \ escapes */
bool TextField_allowed(TextField *self, const char *s)
{
	const char *pat = NULL;
	bool negate = false;
	int32_t i = 0;
	const char *_t1;
	AS3_SELF(self);
	if ((self->restrict_ == NULL) || (as3_strlen(AS3_NN(const char *, self->restrict_)) == 0)) {
		return true;
	}
	pat = self->restrict_;
	negate = as3_streq(as3_str_charAt(AS3_NN(const char *, pat), 0), "^");
	if (negate) {
		pat = as3_str_substring(AS3_NN(const char *, pat), 1, 0x7fffffff);
	}
	for (i = 0; i < as3_strlen(AS3_NN(const char *, s)); i++) {
		if ((_t1 = as3_str_charAt(AS3_NN(const char *, s), i), TextField_allowedOne(_t1, pat)) == negate) {
			return false;
		}
	}
	return true;
	return false;
}

bool TextField_allowedOne(const char *ch, const char *pat)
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

Number TextField_lineX(TextField *self, Number lineWidth)
{
	const char *align = NULL;
	AS3_SELF(self);
	align = AS3_NN(TextFormat *, self->_format)->align;
	if (as3_streq(align, "center")) {
		return (2 + as3_floor(((Number)(((self->_width - 4) - lineWidth)) / 2)));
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

void TextField_renderContent(TextField *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	Number rm = NAN;
	Number gm = NAN;
	Number bm = NAN;
	Number am = NAN;
	Number ro = NAN;
	Number go = NAN;
	Number bo = NAN;
	Number ao = NAN;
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
	rm = ((ct != NULL) ? ct->redMultiplier : 1);
	gm = ((ct != NULL) ? ct->greenMultiplier : 1);
	bm = ((ct != NULL) ? ct->blueMultiplier : 1);
	am = ((ct != NULL) ? ct->alphaMultiplier : 1);
	ro = ((ct != NULL) ? ct->redOffset : 0);
	go = ((ct != NULL) ? ct->greenOffset : 0);
	bo = ((ct != NULL) ? ct->blueOffset : 0);
	ao = ((ct != NULL) ? ct->alphaOffset : 0);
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
		_t1 = target, _t2 = TextField_fontName((TextField *)self), _t3 = TextField_fontSize((TextField *)self), _t4 = s, _t5 = (TextField_lineX((TextField *)self, any_to_num(dyn_index_in(&TextField_class, List_get(lines, i), any_num(2)))) - self->scrollH), TextRender_drawText(_t1, _t2, _t3, _t4, _t5, y, color, m->a, m->b, m->c, m->d, m->tx, m->ty, rm, gm, bm, am, ro, go, bo, ao);
	}
}

/* an axis-aligned box of the field (background, border) into the target */
void TextField_fillBox(BitmapData *target, Matrix *m, ColorTransform *ct, Number x, Number y, Number w, Number h, uint32_t color)
{
	Number x0 = NAN;
	Number y0_ = NAN;
	Number x1 = NAN;
	Number y1_ = NAN;
	Number rm = NAN;
	Number gm = NAN;
	Number bm = NAN;
	Number am = NAN;
	Number ro = NAN;
	Number go = NAN;
	Number bo = NAN;
	Number ao = NAN;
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
	x0 = (((m->a * x) + (m->c * y)) + m->tx);
	y0_ = (((m->b * x) + (m->d * y)) + m->ty);
	x1 = (((m->a * ((x + w))) + (m->c * ((y + h)))) + m->tx);
	y1_ = (((m->b * ((x + w))) + (m->d * ((y + h)))) + m->ty);
	rm = ((ct != NULL) ? ct->redMultiplier : 1);
	gm = ((ct != NULL) ? ct->greenMultiplier : 1);
	bm = ((ct != NULL) ? ct->blueMultiplier : 1);
	am = ((ct != NULL) ? ct->alphaMultiplier : 1);
	ro = ((ct != NULL) ? ct->redOffset : 0);
	go = ((ct != NULL) ? ct->greenOffset : 0);
	bo = ((ct != NULL) ? ct->blueOffset : 0);
	ao = ((ct != NULL) ? ct->alphaOffset : 0);
	r = AS3_INT(Math_max(0, Math_min(255, (((((AS3_SAR((int32_t)(color), 16)) & 255)) * rm) + ro))));
	g = AS3_INT(Math_max(0, Math_min(255, (((((AS3_SAR((int32_t)(color), 8)) & 255)) * gm) + go))));
	b = AS3_INT(Math_max(0, Math_min(255, (((((int32_t)(color) & 255)) * bm) + bo))));
	a = AS3_INT(Math_max(0, Math_min(255, ((255 * am) + ao))));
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
	AS3_STORE_FIELD(const char *, self, self->antiAliasType, "normal");
	AS3_STORE_FIELD(const char *, self, self->gridFitType, "pixel");
	self->sharpness = 0;
	self->thickness = 0;
	self->embedFonts = false;
	self->selectable = true;
	AS3_STORE_FIELD(const char *, self, self->type, "dynamic");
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
	AS3_STORE_FIELD(const char *, self, self->_text, "");
	self->_formatIsDefault = true;
	AS3_STORE_FIELD(const char *, self, self->_autoSize, "none");
	self->_wordWrap = false;
	self->_multiline = false;
	self->_width = 100;
	self->_height = 100;
	self->_scrollV = 1;
	self->_selBegin = 0;
	self->_selEnd = 0;
	self->_anchor = 0;
	self->_dragging = false;
}

bool TextField_inited;
void TextField_static_init(void)
{
	if (TextField_inited)
		return;
	TextField_inited = true;
	InteractiveObject_static_init();
}
