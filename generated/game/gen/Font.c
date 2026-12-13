/* flash/text/Font.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

As3List *Font_registered;

static const As3GcRef Font_gcRefs[] = {
	{(uint16_t)offsetof(Font, fontName), 0},
	{(uint16_t)offsetof(Font, fontStyle), 0},
	{(uint16_t)offsetof(Font, fontType), 0},
};
const As3Class Font_class = {
	"Font", NULL, (void *(*)(void))Font_new,
	.gcRefs = Font_gcRefs,
	.gcRefCount = 3,
};

Font *Font_new(void)
{
	if (!Font_inited)
		Font_static_init();
	Font *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Font_class;
	Font_fields((Font *)self);
	Font_ctor(self);
	return self;
}

void Font_ctor(Font *self)
{
}

As3List *Font_enumerateFonts(bool enumerateDeviceFonts)
{
	return List_slice(AS3_NN(As3List *, Font_registered), 0, 16777215);
	return NULL;
}

void Font_registerFont(const void *font)
{
	Font *f = NULL;
	f = AS3_AS(any_to_inst(as3_newv(font, 0, NULL)), Font);
	if (f != NULL) {
		List_push(AS3_NN(As3List *, Font_registered), any_obj(f));
	}
}

bool Font_hasGlyphs(Font *self, const char *str)
{
	AS3_SELF(self);
	return true;
	return false;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Font_fields(Font *self)
{
	AS3_STORE_FIELD(const char *, self, self->fontStyle, "regular");
	AS3_STORE_FIELD(const char *, self, self->fontType, "embedded");
}

bool Font_inited;
void Font_static_init(void)
{
	if (Font_inited)
		return;
	Font_inited = true;
	Font_registered = List_new();
}
