/* org/flixel/system/input/Input.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class Input_class = {
	"Input", NULL, (void *(*)(void))Input_new,
};

Input *Input_new(void)
{
	Input *self = as3_alloc_obj(sizeof *self);
	self->klass = &Input_class;
	AS3_STORE_WB_ANY(self->_lookup, ANY_NULL);
	self->_total = 256;
	Input_ctor(self);
	return self;
}

/**
 * Constructor
 */
void Input_ctor(Input *self)
{
	AS3_STORE_WB_ANY(self->_lookup, any_obj(Dict_new()));
	AS3_STORE_WB(As3List *, self->_map, List_newLength((Number)(self->_total)));
}

/**
 * Updates the key states (for tracking just pressed, just released, etc).
 */
void Input_update(Input *self)
{
	static As3DynSite _ds1;
	static As3DynSite _ds2;
	static As3DynSite _ds3;
	static As3DynSite _ds4;
	static As3DynSite _ds5;
	static As3DynSite _ds6;
	static As3DynSite _ds7;
	static As3DynSite _ds8;
	uint32_t i = 0;
	Any o = ANY_NULL;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->_total) {
		o = (_t1 = self->_map, _t2 = i++, List_get(_t1, (int32_t)(_t2)));
		if (any_is_null(o)) {
			continue;
		}
		if ((any_eq(dyn_get_site(&_ds1, NULL, o, "last"), any_num((-1)))) && (any_eq(dyn_get_site(&_ds2, NULL, o, "current"), any_num((-1))))) {
			dyn_set_site(&_ds3, NULL, o, "current", any_num(0));
		} else if ((any_eq(dyn_get_site(&_ds4, NULL, o, "last"), any_num(2))) && (any_eq(dyn_get_site(&_ds5, NULL, o, "current"), any_num(2)))) {
			dyn_set_site(&_ds6, NULL, o, "current", any_num(1));
		}
		dyn_set_site(&_ds7, NULL, o, "last", dyn_get_site(&_ds8, NULL, o, "current"));
	}
}

/**
 * Resets all the keys.
 */
void Input_reset(Input *self)
{
	static As3DynSite _ds1;
	static As3DynSite _ds2;
	static As3DynSite _ds3;
	uint32_t i = 0;
	Any o = ANY_NULL;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->_total) {
		o = (_t1 = self->_map, _t2 = i++, List_get(_t1, (int32_t)(_t2)));
		if (any_is_null(o)) {
			continue;
		}
		dyn_index_set_in(NULL, any_obj(self), dyn_get_site(&_ds1, NULL, o, "name"), any_bool(false));
		dyn_set_site(&_ds2, NULL, o, "current", any_num(0));
		dyn_set_site(&_ds3, NULL, o, "last", any_num(0));
	}
}

/**
 * Check to see if this key is pressed.
 *
 * @param	Key		One of the key constants listed above (e.g. "LEFT" or "A").
 *
 * @return	Whether the key is pressed
 */
bool Input_pressed(Input *self, const char *Key)
{
	AS3_SELF(self);
	return any_to_bool(dyn_index_in(NULL, any_obj(self), any_str(Key)));
	return false;
}

/**
 * Check to see if this key was just pressed.
 *
 * @param	Key		One of the key constants listed above (e.g. "LEFT" or "A").
 *
 * @return	Whether the key was just pressed
 */
bool Input_justPressed(Input *self, const char *Key)
{
	static As3DynSite _ds1;
	AS3_SELF(self);
	return any_eq(dyn_get_site(&_ds1, NULL, dyn_index_in(NULL, any_obj(self->_map), dyn_index_in(NULL, self->_lookup, any_str(Key))), "current"), any_num(2));
	return false;
}

/**
 * Check to see if this key is just released.
 *
 * @param	Key		One of the key constants listed above (e.g. "LEFT" or "A").
 *
 * @return	Whether the key is just released.
 */
bool Input_justReleased(Input *self, const char *Key)
{
	static As3DynSite _ds1;
	AS3_SELF(self);
	return any_eq(dyn_get_site(&_ds1, NULL, dyn_index_in(NULL, any_obj(self->_map), dyn_index_in(NULL, self->_lookup, any_str(Key))), "current"), any_num((-1)));
	return false;
}

/**
 * If any keys are not "released" (0),
 * this function will return an array indicating
 * which keys are pressed and what state they are in.
 *
 * @return	An array of key state data.  Null if there is no data.
 */
As3List *Input_record(Input *self)
{
	static As3DynSite _ds1;
	static As3DynSite _ds2;
	As3List *data = NULL;
	uint32_t i = 0;
	Any o = ANY_NULL;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	data = NULL;
	i = 0;
	while (i < self->_total) {
		o = (_t1 = self->_map, _t2 = i++, List_get(_t1, (int32_t)(_t2)));
		if ((any_is_null(o)) || (any_eq(dyn_get_site(&_ds1, NULL, o, "current"), any_num(0)))) {
			continue;
		}
		if (data == NULL) {
			data = List_new();
		}
		List_push(AS3_NN(As3List *, data), any_obj(Dict_of(2, "code", any_num(((int64_t)i - 1)), "value", dyn_get_site(&_ds2, NULL, o, "current"))));
	}
	return data;
	return NULL;
}

/**
 * Part of the keystroke recording system.
 * Takes data about key presses and sets it into array.
 *
 * @param	Record	Array of data about key states.
 */
void Input_playback(Input *self, As3List *Record)
{
	static As3DynSite _ds1;
	static As3DynSite _ds2;
	static As3DynSite _ds3;
	static As3DynSite _ds4;
	static As3DynSite _ds5;
	uint32_t i = 0;
	uint32_t l = 0;
	Any o = ANY_NULL;
	Any o2 = ANY_NULL;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	l = AS3_NN(As3List *, Record)->length;
	while (i < l) {
		o = (_t1 = Record, _t2 = i++, List_get(_t1, (int32_t)(_t2)));
		o2 = dyn_index_in(NULL, any_obj(self->_map), dyn_get_site(&_ds1, NULL, o, "code"));
		dyn_set_site(&_ds2, NULL, o2, "current", dyn_get_site(&_ds3, NULL, o, "value"));
		if (any_to_num(dyn_get_site(&_ds4, NULL, o, "value")) > 0) {
			dyn_index_set_in(NULL, any_obj(self), dyn_get_site(&_ds5, NULL, o2, "name"), any_bool(true));
		}
	}
}

/**
 * Look up the key code for any given string name of the key or button.
 *
 * @param	KeyName		The <code>String</code> name of the key.
 *
 * @return	The key code for that key.
 */
int32_t Input_getKeyCode(Input *self, const char *KeyName)
{
	AS3_SELF(self);
	return AS3_INT(any_to_num(dyn_index_in(NULL, self->_lookup, any_str(KeyName))));
	return 0;
}

/**
 * Check to see if any keys are pressed right now.
 *
 * @return	Whether any keys are currently pressed.
 */
bool Input_any(Input *self)
{
	static As3DynSite _ds1;
	uint32_t i = 0;
	Any o = ANY_NULL;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->_total) {
		o = (_t1 = self->_map, _t2 = i++, List_get(_t1, (int32_t)(_t2)));
		if ((!any_is_null(o)) && ((any_to_num(dyn_get_site(&_ds1, NULL, o, "current")) > 0))) {
			return true;
		}
	}
	return false;
	return false;
}

/**
 * An internal helper function used to build the key array.
 *
 * @param	KeyName		String name of the key (e.g. "LEFT" or "A")
 * @param	KeyCode		The numeric Flash code for this key.
 */
void Input_addKey(Input *self, const char *KeyName, uint32_t KeyCode)
{
	AS3_SELF(self);
	dyn_index_set_in(NULL, self->_lookup, any_str(KeyName), any_num(KeyCode));
	List_set(self->_map, (int32_t)(KeyCode), any_obj(Dict_of(3, "name", any_str(KeyName), "current", any_num(0), "last", any_num(0))));
}

/**
 * Clean up memory.
 */
void Input_destroy(Input *self)
{
	AS3_SELF(self);
	AS3_STORE_WB_ANY(self->_lookup, any_obj(NULL));
	AS3_STORE_WB(As3List *, self->_map, NULL);
}

void Input_static_init(void)
{
}
