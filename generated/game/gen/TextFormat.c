/* flash/text/TextFormat.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef TextFormat_gcRefs[] = {
	{(uint16_t)offsetof(TextFormat, font), 0},
	{(uint16_t)offsetof(TextFormat, size), 1},
	{(uint16_t)offsetof(TextFormat, color), 1},
	{(uint16_t)offsetof(TextFormat, bold), 1},
	{(uint16_t)offsetof(TextFormat, italic), 1},
	{(uint16_t)offsetof(TextFormat, underline), 1},
	{(uint16_t)offsetof(TextFormat, url), 0},
	{(uint16_t)offsetof(TextFormat, target), 0},
	{(uint16_t)offsetof(TextFormat, align), 0},
	{(uint16_t)offsetof(TextFormat, leftMargin), 1},
	{(uint16_t)offsetof(TextFormat, rightMargin), 1},
	{(uint16_t)offsetof(TextFormat, indent), 1},
	{(uint16_t)offsetof(TextFormat, leading), 1},
	{(uint16_t)offsetof(TextFormat, letterSpacing), 1},
	{(uint16_t)offsetof(TextFormat, kerning), 1},
	{(uint16_t)offsetof(TextFormat, blockIndent), 1},
	{(uint16_t)offsetof(TextFormat, bullet), 1},
	{(uint16_t)offsetof(TextFormat, tabStops), 0},
	{(uint16_t)offsetof(TextFormat, display), 0},
};
const As3Class TextFormat_class = {
	"TextFormat", NULL, NULL,
	.gcRefs = TextFormat_gcRefs,
	.gcRefCount = 19,
};

TextFormat *TextFormat_new(const char *font, Any size, Any color, Any bold, Any italic, Any underline, const char *url, const char *target, const char *align, Any leftMargin, Any rightMargin, Any indent, Any leading)
{
	TextFormat *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TextFormat_class;
	TextFormat_fields((TextFormat *)self);
	TextFormat_ctor(self, font, size, color, bold, italic, underline, url, target, align, leftMargin, rightMargin, indent, leading);
	return self;
}

void TextFormat_ctor(TextFormat *self, const char *font, Any size, Any color, Any bold, Any italic, Any underline, const char *url, const char *target, const char *align, Any leftMargin, Any rightMargin, Any indent, Any leading)
{
	AS3_STORE_FIELD(const char *, self, self->font, font);
	AS3_STORE_WB_ANY(self->size, size);
	AS3_STORE_WB_ANY(self->color, color);
	AS3_STORE_WB_ANY(self->bold, bold);
	AS3_STORE_WB_ANY(self->italic, italic);
	AS3_STORE_WB_ANY(self->underline, underline);
	AS3_STORE_FIELD(const char *, self, self->url, url);
	AS3_STORE_FIELD(const char *, self, self->target, target);
	AS3_STORE_FIELD(const char *, self, self->align, align);
	AS3_STORE_WB_ANY(self->leftMargin, leftMargin);
	AS3_STORE_WB_ANY(self->rightMargin, rightMargin);
	AS3_STORE_WB_ANY(self->indent, indent);
	AS3_STORE_WB_ANY(self->leading, leading);
}

/* the set properties of f over this one (TextField.setTextFormat / defaultTextFormat) */
void TextFormat_mergeFrom(TextFormat *self, TextFormat *f)
{
	AS3_SELF(self);
	if (AS3_NN(TextFormat *, f)->font != NULL) {
		AS3_STORE_FIELD(const char *, self, self->font, AS3_NN(TextFormat *, f)->font);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->size)) {
		AS3_STORE_WB_ANY(self->size, AS3_NN(TextFormat *, f)->size);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->color)) {
		AS3_STORE_WB_ANY(self->color, AS3_NN(TextFormat *, f)->color);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->bold)) {
		AS3_STORE_WB_ANY(self->bold, AS3_NN(TextFormat *, f)->bold);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->italic)) {
		AS3_STORE_WB_ANY(self->italic, AS3_NN(TextFormat *, f)->italic);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->underline)) {
		AS3_STORE_WB_ANY(self->underline, AS3_NN(TextFormat *, f)->underline);
	}
	if (AS3_NN(TextFormat *, f)->url != NULL) {
		AS3_STORE_FIELD(const char *, self, self->url, AS3_NN(TextFormat *, f)->url);
	}
	if (AS3_NN(TextFormat *, f)->target != NULL) {
		AS3_STORE_FIELD(const char *, self, self->target, AS3_NN(TextFormat *, f)->target);
	}
	if (AS3_NN(TextFormat *, f)->align != NULL) {
		AS3_STORE_FIELD(const char *, self, self->align, AS3_NN(TextFormat *, f)->align);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->leftMargin)) {
		AS3_STORE_WB_ANY(self->leftMargin, AS3_NN(TextFormat *, f)->leftMargin);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->rightMargin)) {
		AS3_STORE_WB_ANY(self->rightMargin, AS3_NN(TextFormat *, f)->rightMargin);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->indent)) {
		AS3_STORE_WB_ANY(self->indent, AS3_NN(TextFormat *, f)->indent);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->leading)) {
		AS3_STORE_WB_ANY(self->leading, AS3_NN(TextFormat *, f)->leading);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->letterSpacing)) {
		AS3_STORE_WB_ANY(self->letterSpacing, AS3_NN(TextFormat *, f)->letterSpacing);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->kerning)) {
		AS3_STORE_WB_ANY(self->kerning, AS3_NN(TextFormat *, f)->kerning);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->blockIndent)) {
		AS3_STORE_WB_ANY(self->blockIndent, AS3_NN(TextFormat *, f)->blockIndent);
	}
	if (!any_is_null(AS3_NN(TextFormat *, f)->bullet)) {
		AS3_STORE_WB_ANY(self->bullet, AS3_NN(TextFormat *, f)->bullet);
	}
	if (AS3_NN(TextFormat *, f)->tabStops != NULL) {
		AS3_STORE_FIELD(As3List *, self, self->tabStops, AS3_NN(TextFormat *, f)->tabStops);
	}
}

TextFormat *TextFormat_copy(TextFormat *self)
{
	TextFormat *t = NULL;
	AS3_SELF(self);
	t = TextFormat_new(NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL));
	TextFormat_mergeFrom((TextFormat *)t, self);
	AS3_STORE_FIELD(const char *, AS3_NN(TextFormat *, t), AS3_NN(TextFormat *, t)->display, self->display);
	return t;
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TextFormat_fields(TextFormat *self)
{
	self->size = ANY_NULL;
	self->color = ANY_NULL;
	self->bold = ANY_NULL;
	self->italic = ANY_NULL;
	self->underline = ANY_NULL;
	self->leftMargin = ANY_NULL;
	self->rightMargin = ANY_NULL;
	self->indent = ANY_NULL;
	self->leading = ANY_NULL;
	self->letterSpacing = ANY_NULL;
	self->kerning = ANY_NULL;
	self->blockIndent = ANY_NULL;
	self->bullet = ANY_NULL;
	AS3_STORE_FIELD(const char *, self, self->display, "block");
}

void TextFormat_static_init(void)
{
}
