/* org/flixel/system/input/Keyboard.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */
static As3DynSite _dx6; /* a dynamic access's site */
static As3DynSite _dx7; /* a dynamic access's site */
static As3DynSite _dx8; /* a dynamic access's site */

static const As3GcRef Keyboard_gcRefs[] = {
	{(uint16_t)offsetof(Keyboard, _lookup), 1},
	{(uint16_t)offsetof(Keyboard, _map), 0},
};
const As3Class Keyboard_class = {
	"Keyboard", &Input_class, (void *(*)(void))Keyboard_new,
	.gcRefs = Keyboard_gcRefs,
	.gcRefCount = 2,
};

Keyboard *Keyboard_new(void)
{
	Keyboard *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Keyboard_class;
	AS3_STORE_WB_ANY(self->_lookup, ANY_NULL);
	self->_total = 256;
	Keyboard_ctor(self);
	return self;
}

void Keyboard_ctor(Keyboard *self)
{
	uint32_t i = 0;
	const char *_t1;
	const char *_t2;
	SUPER(Input_ctor((Input *)self));
	/* LETTERS */
	i = 65;
	while ((int64_t)i <= (int64_t)90) {
		_t1 = as3_fromCharCode((int32_t)(i)), Input_addKey((Input *)self, _t1, i++);
	}
	/* NUMBERS */
	i = 48;
	Input_addKey((Input *)self, "ZERO", i++);
	Input_addKey((Input *)self, "ONE", i++);
	Input_addKey((Input *)self, "TWO", i++);
	Input_addKey((Input *)self, "THREE", i++);
	Input_addKey((Input *)self, "FOUR", i++);
	Input_addKey((Input *)self, "FIVE", i++);
	Input_addKey((Input *)self, "SIX", i++);
	Input_addKey((Input *)self, "SEVEN", i++);
	Input_addKey((Input *)self, "EIGHT", i++);
	Input_addKey((Input *)self, "NINE", i++);
	i = 96;
	Input_addKey((Input *)self, "NUMPADZERO", i++);
	Input_addKey((Input *)self, "NUMPADONE", i++);
	Input_addKey((Input *)self, "NUMPADTWO", i++);
	Input_addKey((Input *)self, "NUMPADTHREE", i++);
	Input_addKey((Input *)self, "NUMPADFOUR", i++);
	Input_addKey((Input *)self, "NUMPADFIVE", i++);
	Input_addKey((Input *)self, "NUMPADSIX", i++);
	Input_addKey((Input *)self, "NUMPADSEVEN", i++);
	Input_addKey((Input *)self, "NUMPADEIGHT", i++);
	Input_addKey((Input *)self, "NUMPADNINE", i++);
	Input_addKey((Input *)self, "PAGEUP", 33);
	Input_addKey((Input *)self, "PAGEDOWN", 34);
	Input_addKey((Input *)self, "HOME", 36);
	Input_addKey((Input *)self, "END", 35);
	Input_addKey((Input *)self, "INSERT", 45);
	/* FUNCTION KEYS */
	i = 1;
	while ((int64_t)i <= (int64_t)12) {
		_t2 = AS3_CAT("F", as3_num_str(i)), Input_addKey((Input *)self, _t2, (uint32_t)(((int64_t)111 + (i++))));
	}
	/* SPECIAL KEYS + PUNCTUATION */
	Input_addKey((Input *)self, "ESCAPE", 27);
	Input_addKey((Input *)self, "MINUS", 189);
	Input_addKey((Input *)self, "NUMPADMINUS", 109);
	Input_addKey((Input *)self, "PLUS", 187);
	Input_addKey((Input *)self, "NUMPADPLUS", 107);
	Input_addKey((Input *)self, "DELETE", 46);
	Input_addKey((Input *)self, "BACKSPACE", 8);
	Input_addKey((Input *)self, "LBRACKET", 219);
	Input_addKey((Input *)self, "RBRACKET", 221);
	Input_addKey((Input *)self, "BACKSLASH", 220);
	Input_addKey((Input *)self, "CAPSLOCK", 20);
	Input_addKey((Input *)self, "SEMICOLON", 186);
	Input_addKey((Input *)self, "QUOTE", 222);
	Input_addKey((Input *)self, "ENTER", 13);
	Input_addKey((Input *)self, "SHIFT", 16);
	Input_addKey((Input *)self, "COMMA", 188);
	Input_addKey((Input *)self, "PERIOD", 190);
	Input_addKey((Input *)self, "NUMPADPERIOD", 110);
	Input_addKey((Input *)self, "SLASH", 191);
	Input_addKey((Input *)self, "NUMPADSLASH", 191);
	Input_addKey((Input *)self, "CONTROL", 17);
	Input_addKey((Input *)self, "ALT", 18);
	Input_addKey((Input *)self, "SPACE", 32);
	Input_addKey((Input *)self, "UP", 38);
	Input_addKey((Input *)self, "DOWN", 40);
	Input_addKey((Input *)self, "LEFT", 37);
	Input_addKey((Input *)self, "RIGHT", 39);
	Input_addKey((Input *)self, "TAB", 9);
}

/**
 * Event handler so FlxGame can toggle keys.
 *
 * @param	FlashEvent	A <code>KeyboardEvent</code> object.
 */
void Keyboard_handleKeyDown(Keyboard *self, KeyboardEvent *FlashEvent)
{
	Any object = ANY_NULL;
	AS3_SELF(self);
	object = List_get(self->_map, (int32_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode));
	if (any_is_null(object)) {
		return;
	}
	if (any_to_num(dyn_get_site(&_dx1, NULL, object, "current")) > 0) {
		dyn_set_site(&_dx2, NULL, object, "current", any_num(1));
	} else {
		dyn_set_site(&_dx3, NULL, object, "current", any_num(2));
	}
	dyn_index_set_in(NULL, any_obj(self), dyn_get_site(&_dx4, NULL, object, "name"), any_bool(true));
}

/**
 * Event handler so FlxGame can toggle keys.
 *
 * @param	FlashEvent	A <code>KeyboardEvent</code> object.
 */
void Keyboard_handleKeyUp(Keyboard *self, KeyboardEvent *FlashEvent)
{
	Any object = ANY_NULL;
	AS3_SELF(self);
	object = List_get(self->_map, (int32_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode));
	if (any_is_null(object)) {
		return;
	}
	if (any_to_num(dyn_get_site(&_dx5, NULL, object, "current")) > 0) {
		dyn_set_site(&_dx6, NULL, object, "current", any_num((-1)));
	} else {
		dyn_set_site(&_dx7, NULL, object, "current", any_num(0));
	}
	dyn_index_set_in(NULL, any_obj(self), dyn_get_site(&_dx8, NULL, object, "name"), any_bool(false));
}

void Keyboard_static_init(void)
{
}
