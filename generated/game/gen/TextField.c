/* flash/text/TextField.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */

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
	.DisplayObject_contentCacheKey = (void *)TextField_contentCacheKey,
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
	{(uint16_t)offsetof(TextField, _clipBd), 0},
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
	{(uint16_t)offsetof(TextField, _wasLines), 0},
	{(uint16_t)offsetof(TextField, _was), 0},
	{(uint16_t)offsetof(TextField, _wasBox), 0},
};
const As3Class TextField_class = {
	"TextField", &InteractiveObject_class, (void *(*)(void))TextField_new,
	.gvt = &TextField_gvt,
	.gcRefs = TextField_gcRefs,
	.gcRefCount = 31,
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
	if (f == NULL) {
		/* Flash's #2007, not a #1009 from mergeFrom (audit NK3) */
		as3_throw(any_obj(TypeError_new("Error #2007: Parameter format must be non-null.", 2007)));
	}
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
	if (format == NULL) {
		as3_throw(any_obj(TypeError_new("Error #2007: Parameter format must be non-null.", 2007)));
	}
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
	_t1 = beginIndex, _t2 = endIndex, TextField_replaceText((TextField *)self, _t1, _t2, RegExp_stringReplace(richText, RegExp_new(any_str("<[^>]*>"), any_str("g")), any_str("")));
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
	AS3_SELF(self);
	if (!(TextField_get_multiline(self)) || (as3_strlen(AS3_NN(const char *, self->_text)) == 0)) {
		return self->_text;
	}
	return TextHtml_toHtml(self->_text, any_str(AS3_NN(TextFormat *, self->_format)->align));
	return NULL;
}

/* the text of the HTML without its tags; <br> and </p> end a line; the usual entities. The tags open at the */
/* first character (<font color size face letterspacing>, <b>, <i>, <u>, <p align>, <a href target>, */
/* <textformat leading leftmargin rightmargin indent blockindent>) set the field's format over the default */
/* (TEXTFIELD_AUDIT Y3). ADAPTATION: one format for the whole text, so it is the first character's, as */
/* getTextFormat(0, 1) gives in Flash; a later tag changes nothing. */
void TextField_set_htmlText(TextField *self, const char *value)
{
	const char *out = NULL;
	int32_t i = 0;
	TextFormat *cur = NULL;
	As3List *open = NULL;
	TextFormat *first = NULL;
	const char *ch = NULL;
	int32_t end = 0;
	const char *raw = NULL;
	const char *tag = NULL;
	int32_t semi = 0;
	const char *ent = NULL;
	const char *rep = NULL;
	TextFormat *tags = NULL;
	TextFormat *target = NULL;
	TextFormat *merged = NULL;
	AS3_SELF(self);
	out = "";
	i = 0;
	cur = TextFormat_new(NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL));
	open = List_new();
	first = NULL;
	while (i < as3_strlen(AS3_NN(const char *, value))) {
		ch = as3_str_charAt(AS3_NN(const char *, value), i);
		if ((first == NULL) && !as3_streq(ch, "<")) {
			first = TextFormat_copy((TextFormat *)cur);
		}
		/* the first character (an entity too) */
		if (as3_streq(ch, "<")) {
			end = as3_str_indexOf(AS3_NN(const char *, value), ">", i);
			if (end < 0) {
				break;
			}
			raw = as3_str_substring(AS3_NN(const char *, value), (Number)(((int64_t)i + 1)), end);
			tag = as3_str_toLowerCase(AS3_NN(const char *, raw));
			if ((((((as3_streq(tag, "br") || as3_streq(tag, "br/")) || as3_streq(tag, "br /")) || as3_streq(tag, "/p")) || as3_streq(tag, "sbr")) || as3_streq(tag, "sbr/")) || as3_streq(tag, "sbr /")) {
				if (first == NULL) {
					first = TextFormat_copy((TextFormat *)cur);
				}
				out = AS3_CAT(out, "\r");
			} else if (first == NULL) {
				cur = TextField_htmlTag((TextField *)self, raw, tag, cur, open);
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
	tags = ((first != NULL) ? first : cur);
	/* the same text in the same format: nothing changes (a game sets htmlText every frame, as text) */
	target = TextFormat_copy((TextFormat *)self->_default);
	TextFormat_mergeFrom((TextFormat *)target, tags);
	if ((as3_streq(TextField_toCR(out), self->_text) && (self->_lines != NULL)) && TextField_sameFormat(target, self->_format)) {
		return;
	}
	TextField_set_text((TextField *)self, out);
	/* only when it changes the format: a field that keeps its default format keeps text's shortcut for a */
	/* text set again (the getter's <P ALIGN="LEFT"> comes back) */
	merged = TextFormat_copy((TextFormat *)self->_format);
	TextFormat_mergeFrom((TextFormat *)merged, tags);
	if (!(TextField_sameFormat(merged, self->_format))) {
		TextField_setTextFormat((TextField *)self, tags, (-1), (-1));
	}
}

bool TextField_sameFormat(TextFormat *a, TextFormat *b)
{
	return ((((((((((((((as3_streq(AS3_NN(TextFormat *, a)->font, AS3_NN(TextFormat *, b)->font) && any_eq(AS3_NN(TextFormat *, a)->size, AS3_NN(TextFormat *, b)->size)) && any_eq(AS3_NN(TextFormat *, a)->color, AS3_NN(TextFormat *, b)->color)) && any_eq(AS3_NN(TextFormat *, a)->bold, AS3_NN(TextFormat *, b)->bold)) && any_eq(AS3_NN(TextFormat *, a)->italic, AS3_NN(TextFormat *, b)->italic)) && any_eq(AS3_NN(TextFormat *, a)->underline, AS3_NN(TextFormat *, b)->underline)) && as3_streq(AS3_NN(TextFormat *, a)->url, AS3_NN(TextFormat *, b)->url)) && as3_streq(AS3_NN(TextFormat *, a)->target, AS3_NN(TextFormat *, b)->target)) && as3_streq(AS3_NN(TextFormat *, a)->align, AS3_NN(TextFormat *, b)->align)) && any_eq(AS3_NN(TextFormat *, a)->leftMargin, AS3_NN(TextFormat *, b)->leftMargin)) && any_eq(AS3_NN(TextFormat *, a)->rightMargin, AS3_NN(TextFormat *, b)->rightMargin)) && any_eq(AS3_NN(TextFormat *, a)->indent, AS3_NN(TextFormat *, b)->indent)) && any_eq(AS3_NN(TextFormat *, a)->leading, AS3_NN(TextFormat *, b)->leading)) && any_eq(AS3_NN(TextFormat *, a)->letterSpacing, AS3_NN(TextFormat *, b)->letterSpacing)) && any_eq(AS3_NN(TextFormat *, a)->blockIndent, AS3_NN(TextFormat *, b)->blockIndent));
	return false;
}

/* one tag of htmlText before the first character: an opening tag sets its attributes on a copy of the */
/* format (the old one kept on open), its closing tag takes the old one back */
TextFormat *TextField_htmlTag(TextField *self, const char *raw, const char *tag, TextFormat *cur, As3List *open)
{
	bool closing = false;
	const char *name = NULL;
	bool known = false;
	TextFormat *f = NULL;
	const char *v = NULL;
	int32_t base = 0;
	int32_t n = 0;
	TextFormat *_t1;
	TextFormat *_t2;
	TextFormat *_t3;
	TextFormat *_t4;
	TextFormat *_t5;
	TextFormat *_t6;
	TextFormat *_t7;
	TextFormat *_t8;
	TextFormat *_t9;
	AS3_SELF(self);
	closing = as3_streq(as3_str_charAt(AS3_NN(const char *, tag), 0), "/");
	name = any_coerce_str(dyn_index_in(&TextField_class, dyn_callv_site(&_dx1, &TextField_class, List_get(as3_str_split(AS3_NN(const char *, ((closing ? as3_str_substring(AS3_NN(const char *, tag), 1, 0x7fffffff) : tag))), " ", 0x7fffffff), 0), "split", 1, (Any[]){any_str("/")}), any_num(0)));
	known = ((((((as3_streq(name, "font") || as3_streq(name, "b")) || as3_streq(name, "i")) || as3_streq(name, "u")) || as3_streq(name, "p")) || as3_streq(name, "a")) || as3_streq(name, "textformat"));
	if (!known) {
		return cur;
	}
	if (closing) {
		return (((int64_t)(AS3_NN(As3List *, open)->length) > (int64_t)0) ? ((TextFormat *)any_cast(List_pop(AS3_NN(As3List *, open)), &TextFormat_class)) : cur);
	}
	if (as3_streq(as3_str_charAt(AS3_NN(const char *, tag), (Number)(((int64_t)(as3_strlen(AS3_NN(const char *, tag))) - 1))), "/")) {
		return cur;
	}
	/* <b/>: opens and closes at once */
	List_push(AS3_NN(As3List *, open), any_obj(cur));
	f = TextFormat_copy((TextFormat *)cur);
	if (as3_streq(name, "b")) {
		AS3_STORE_WB_ANY(AS3_NN(TextFormat *, f)->bold, any_bool(true));
	} else if (as3_streq(name, "i")) {
		AS3_STORE_WB_ANY(AS3_NN(TextFormat *, f)->italic, any_bool(true));
	} else if (as3_streq(name, "u")) {
		AS3_STORE_WB_ANY(AS3_NN(TextFormat *, f)->underline, any_bool(true));
	}
	if (as3_streq(name, "font")) {
		v = TextField_htmlAttr(raw, tag, "color");
		if ((v != NULL) && as3_streq(as3_str_charAt(AS3_NN(const char *, v), 0), "#")) {
			_t1 = f, AS3_STORE_WB_ANY(AS3_NN(TextFormat *, _t1)->color, any_num(AS3_UINT(parseIntRadix(as3_str_substring(AS3_NN(const char *, v), 1, 0x7fffffff), 16))));
		}
		v = TextField_htmlAttr(raw, tag, "size");
		if (v != NULL) {
			base = (!any_is_null(AS3_NN(TextFormat *, f)->size) ? AS3_INT(any_to_num(AS3_NN(TextFormat *, f)->size)) : (!any_is_null(AS3_NN(TextFormat *, self->_default)->size) ? AS3_INT(any_to_num(AS3_NN(TextFormat *, self->_default)->size)) : 12));
			n = AS3_INT(parseInt((as3_streq(as3_str_charAt(AS3_NN(const char *, v), 0), "+") ? as3_str_substring(AS3_NN(const char *, v), 1, 0x7fffffff) : v)));
			_t2 = f, AS3_STORE_WB_ANY(AS3_NN(TextFormat *, _t2)->size, any_num(((as3_streq(as3_str_charAt(AS3_NN(const char *, v), 0), "+") || as3_streq(as3_str_charAt(AS3_NN(const char *, v), 0), "-")) ? (Number)(((int64_t)base + n)) : n)));
		}
		v = TextField_htmlAttr(raw, tag, "face");
		if (v != NULL) {
			AS3_STORE_FIELD(const char *, AS3_NN(TextFormat *, f), AS3_NN(TextFormat *, f)->font, v);
		}
		v = TextField_htmlAttr(raw, tag, "letterspacing");
		if (v != NULL) {
			_t3 = f, AS3_STORE_WB_ANY(AS3_NN(TextFormat *, _t3)->letterSpacing, any_num(as3_str_num(v)));
		}
	} else if (as3_streq(name, "p")) {
		v = TextField_htmlAttr(raw, tag, "align");
		if (v != NULL) {
			_t4 = f, AS3_STORE_FIELD(const char *, AS3_NN(TextFormat *, _t4), AS3_NN(TextFormat *, _t4)->align, as3_str_toLowerCase(AS3_NN(const char *, v)));
		}
	} else if (as3_streq(name, "a")) {
		v = TextField_htmlAttr(raw, tag, "href");
		if (v != NULL) {
			AS3_STORE_FIELD(const char *, AS3_NN(TextFormat *, f), AS3_NN(TextFormat *, f)->url, v);
		}
		v = TextField_htmlAttr(raw, tag, "target");
		if (v != NULL) {
			AS3_STORE_FIELD(const char *, AS3_NN(TextFormat *, f), AS3_NN(TextFormat *, f)->target, v);
		}
	} else if (as3_streq(name, "textformat")) {
		v = TextField_htmlAttr(raw, tag, "leading");
		if ((v != NULL) && !as3_streq(v, "")) {
			_t5 = f, AS3_STORE_WB_ANY(AS3_NN(TextFormat *, _t5)->leading, any_num(AS3_INT(as3_str_num(v))));
		}
		v = TextField_htmlAttr(raw, tag, "leftmargin");
		if ((v != NULL) && !as3_streq(v, "")) {
			_t6 = f, AS3_STORE_WB_ANY(AS3_NN(TextFormat *, _t6)->leftMargin, any_num(AS3_INT(as3_str_num(v))));
		}
		v = TextField_htmlAttr(raw, tag, "rightmargin");
		if ((v != NULL) && !as3_streq(v, "")) {
			_t7 = f, AS3_STORE_WB_ANY(AS3_NN(TextFormat *, _t7)->rightMargin, any_num(AS3_INT(as3_str_num(v))));
		}
		v = TextField_htmlAttr(raw, tag, "indent");
		if ((v != NULL) && !as3_streq(v, "")) {
			_t8 = f, AS3_STORE_WB_ANY(AS3_NN(TextFormat *, _t8)->indent, any_num(AS3_INT(as3_str_num(v))));
		}
		v = TextField_htmlAttr(raw, tag, "blockindent");
		if ((v != NULL) && !as3_streq(v, "")) {
			_t9 = f, AS3_STORE_WB_ANY(AS3_NN(TextFormat *, _t9)->blockIndent, any_num(AS3_INT(as3_str_num(v))));
		}
	}
	return f;
	return NULL;
}

/* the value of an attribute of a tag (name="v", name='v' or name=v), its case kept; null when there is none */
const char *TextField_htmlAttr(const char *raw, const char *tag, const char *name)
{
	int32_t at = 0;
	int32_t p = 0;
	const char *q = NULL;
	int32_t close = 0;
	int32_t stop = 0;
	at = as3_str_indexOf(AS3_NN(const char *, tag), AS3_CAT(" ", name, "="), 0);
	if (at < 0) {
		return NULL;
	}
	p = (int32_t)(uint32_t)(((int64_t)((int64_t)at + (as3_strlen(AS3_NN(const char *, name)))) + 2));
	q = as3_str_charAt(AS3_NN(const char *, raw), p);
	if (as3_streq(q, "\"") || as3_streq(q, "'")) {
		close = as3_str_indexOf(AS3_NN(const char *, raw), q, (Number)(((int64_t)p + 1)));
		return ((close < 0) ? as3_str_substring(AS3_NN(const char *, raw), (Number)(((int64_t)p + 1)), 0x7fffffff) : as3_str_substring(AS3_NN(const char *, raw), (Number)(((int64_t)p + 1)), close));
	}
	stop = as3_str_indexOf(AS3_NN(const char *, raw), " ", p);
	return ((stop < 0) ? as3_str_substring(AS3_NN(const char *, raw), p, 0x7fffffff) : as3_str_substring(AS3_NN(const char *, raw), p, stop));
	return NULL;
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
		start = (int32_t)(uint32_t)(((int64_t)start + ((int64_t)(as3_strlen(AS3_NN(const char *, para))) + 1)));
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

/* the console's on-screen keyboard (SoftKeyboard, the platform). It starts with the field's text */
/* and gives the whole text back, edited (the 3DS swkbd): the part it changed replaces that part */
/* of the field, and what is new is typed in, so maxChars and restrict apply as for a key. */
/* (Each of its characters was typed in after the caret before: "abc" edited to "abcd" was */
/* "abcabcd", audit Y4.) */
void TextField_requestKeyboard(TextField *self)
{
	const char *got = NULL;
	int32_t same = 0;
	int32_t end = 0;
	int32_t i = 0;
	AS3_SELF(self);
	if (!as3_streq(self->type, TextFieldType_INPUT)) {
		return;
	}
	got = SoftKeyboard_ask(self->_text, self->maxChars, self->restrict_);
	if ((got == NULL) || as3_streq(got, self->_text)) {
		return;
	}
	same = 0;
	/* the start both have */
	while (((same < as3_strlen(AS3_NN(const char *, got))) && (same < as3_strlen(AS3_NN(const char *, self->_text)))) && as3_streq(as3_str_charAt(AS3_NN(const char *, got), same), as3_str_charAt(AS3_NN(const char *, self->_text), same))) {
		same++;
	}
	end = 0;
	/* the end both have, after that start */
	while (((end < ((int64_t)(as3_strlen(AS3_NN(const char *, got))) - same)) && (end < ((int64_t)(as3_strlen(AS3_NN(const char *, self->_text))) - same))) && as3_streq(as3_str_charAt(AS3_NN(const char *, got), (Number)(((int64_t)((int64_t)(as3_strlen(AS3_NN(const char *, got))) - 1) - end))), as3_str_charAt(AS3_NN(const char *, self->_text), (Number)(((int64_t)((int64_t)(as3_strlen(AS3_NN(const char *, self->_text))) - 1) - end))))) {
		end++;
	}
	self->_selBegin = same;
	self->_selEnd = (int32_t)(uint32_t)(((int64_t)(as3_strlen(AS3_NN(const char *, self->_text))) - end));
	if (self->_selEnd > self->_selBegin) {
		TextField_edited((TextField *)self, false);
	}
	/* the part it took away */
	self->_selEnd = self->_selBegin;
	for (i = same; i < ((int64_t)(as3_strlen(AS3_NN(const char *, got))) - end); i++) {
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

/* restrict: the characters allowed (TextRestrict.as) */
bool TextField_allowed(TextField *self, const char *s)
{
	AS3_SELF(self);
	return TextRestrict_allows(self->restrict_, s);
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

int32_t TextField_contentCacheKey(TextField *self)
{
	TextFormat *f = NULL;
	TextFormat *w = NULL;
	As3List *b = NULL;
	As3List *lines = NULL;
	int32_t flags = 0;
	AS3_SELF(self);
	f = self->_format;
	w = self->_was;
	b = self->_wasBox;
	lines = TextField_layout((TextField *)self);
	flags = (int32_t)(uint32_t)(((int64_t)((int64_t)((self->background ? 1 : 0)) + ((self->border ? 2 : 0))) + ((self->displayAsPassword ? 4 : 0))));
	if ((((((((((((((w != NULL) && (lines == self->_wasLines)) && as3_streq(AS3_NN(TextFormat *, f)->font, AS3_NN(TextFormat *, w)->font)) && any_eq(AS3_NN(TextFormat *, f)->size, AS3_NN(TextFormat *, w)->size)) && any_eq(AS3_NN(TextFormat *, f)->color, AS3_NN(TextFormat *, w)->color)) && as3_streq(AS3_NN(TextFormat *, f)->align, AS3_NN(TextFormat *, w)->align)) && any_eq(AS3_NN(TextFormat *, f)->leading, AS3_NN(TextFormat *, w)->leading)) && any_eq(List_get(b, 0), any_num(self->_width))) && any_eq(List_get(b, 1), any_num(self->_height))) && any_eq(List_get(b, 2), any_num(self->_scrollV))) && any_eq(List_get(b, 3), any_num(self->scrollH))) && any_eq(List_get(b, 4), any_num(flags))) && any_eq(List_get(b, 5), any_num(self->backgroundColor))) && any_eq(List_get(b, 6), any_num(self->borderColor))) {
		return self->_look;
	}
	AS3_STORE_FIELD(As3List *, self, self->_wasLines, lines);
	AS3_STORE_FIELD(TextFormat *, self, self->_was, TextFormat_copy((TextFormat *)f));
	AS3_STORE_FIELD(As3List *, self, self->_wasBox, LIST(any_num(self->_width), any_num(self->_height), any_num(self->_scrollV), any_num(self->scrollH), any_num(flags), any_num(self->backgroundColor), any_num(self->borderColor)));
	self->_look = ((int32_t)(uint32_t)((((int64_t)self->_look + 1))) & 0x3FFFFFFF);
	/* (-1 means: no cache) */
	return self->_look;
	return 0;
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
		TextFieldBox_fill(target, m, ct, 0, 0, self->_width, self->_height, self->backgroundColor);
	}
	if (self->border) {
		TextFieldBox_fill(target, m, ct, 0, 0, self->_width, 1, self->borderColor);
		TextFieldBox_fill(target, m, ct, 0, (self->_height - 1), self->_width, 1, self->borderColor);
		TextFieldBox_fill(target, m, ct, 0, 0, 1, self->_height, self->borderColor);
		TextFieldBox_fill(target, m, ct, (self->_width - 1), 0, 1, self->_height, self->borderColor);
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
	self->_look = 0;
}

bool TextField_inited;
void TextField_static_init(void)
{
	if (TextField_inited)
		return;
	TextField_inited = true;
	InteractiveObject_static_init();
}
