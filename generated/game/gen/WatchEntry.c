/* org/flixel/system/debug/WatchEntry.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef WatchEntry_gcRefs[] = {
	{(uint16_t)offsetof(WatchEntry, object), 1},
	{(uint16_t)offsetof(WatchEntry, field), 0},
	{(uint16_t)offsetof(WatchEntry, custom), 0},
	{(uint16_t)offsetof(WatchEntry, nameDisplay), 0},
	{(uint16_t)offsetof(WatchEntry, valueDisplay), 0},
	{(uint16_t)offsetof(WatchEntry, oldValue), 1},
	{(uint16_t)offsetof(WatchEntry, _whiteText), 0},
	{(uint16_t)offsetof(WatchEntry, _blackText), 0},
};
const As3Class WatchEntry_class = {
	"WatchEntry", NULL, NULL,
	.gcRefs = WatchEntry_gcRefs,
	.gcRefCount = 8,
};

WatchEntry *WatchEntry_new(Number Y, Number NameWidth, Number ValueWidth, Any Obj, const char *Field, const char *Custom)
{
	WatchEntry *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &WatchEntry_class;
	AS3_STORE_WB_ANY(self->object, ANY_NULL);
	AS3_STORE_WB_ANY(self->oldValue, ANY_NULL);
	WatchEntry_ctor(self, Y, NameWidth, ValueWidth, Obj, Field, Custom);
	return self;
}

/**
 * Creates a new watch entry in the watch window.
 *
 * @param Y				The initial height in the Watch window.
 * @param NameWidth		The initial width of the name field.
 * @param ValueWidth	The initial width of the value field.
 * @param Obj			The <code>Object</code> containing the variable we want to watch.
 * @param Field			The variable name we want to watch.
 * @param Custom		A custom display name (optional).
 */
void WatchEntry_ctor(WatchEntry *self, Number Y, Number NameWidth, Number ValueWidth, Any Obj, const char *Field, const char *Custom)
{
	self->editing = false;
	AS3_STORE_WB_ANY(self->object, Obj);
	AS3_STORE_FIELD(const char *, self, self->field, Field);
	AS3_STORE_FIELD(const char *, self, self->custom, Custom);
	AS3_STORE_FIELD(TextFormat *, self, self->_whiteText, TextFormat_new("Courier", any_num(12), any_num(0xffffff), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL)));
	AS3_STORE_FIELD(TextFormat *, self, self->_blackText, TextFormat_new("Courier", any_num(12), any_num(0), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL)));
	AS3_STORE_FIELD(TextField *, self, self->nameDisplay, TextField_new());
	AS3_NN(TextField *, self->nameDisplay)->y = Y;
	TextField_set_multiline(self->nameDisplay, false);
	AS3_NN(TextField *, self->nameDisplay)->selectable = true;
	TextField_set_defaultTextFormat(self->nameDisplay, self->_whiteText);
	AS3_STORE_FIELD(TextField *, self, self->valueDisplay, TextField_new());
	AS3_NN(TextField *, self->valueDisplay)->y = Y;
	V_DisplayObject_set_height(self->valueDisplay, 15);
	TextField_set_multiline(self->valueDisplay, false);
	AS3_NN(TextField *, self->valueDisplay)->selectable = true;
	AS3_NN(TextField *, self->valueDisplay)->doubleClickEnabled = true;
	V_EventDispatcher_addEventListener(self->valueDisplay, KeyboardEvent_KEY_UP, any_fn(self, (void *)WatchEntry_onKeyUp), false, 0, false);
	V_EventDispatcher_addEventListener(self->valueDisplay, MouseEvent_MOUSE_UP, any_fn(self, (void *)WatchEntry_onMouseUp), false, 0, false);
	AS3_NN(TextField *, self->valueDisplay)->background = false;
	AS3_NN(TextField *, self->valueDisplay)->backgroundColor = AS3_UINT(0xffffff);
	TextField_set_defaultTextFormat(self->valueDisplay, self->_whiteText);
	WatchEntry_updateWidth((WatchEntry *)self, NameWidth, ValueWidth);
}

/**
 * Clean up memory.
 */
void WatchEntry_destroy(WatchEntry *self)
{
	AS3_SELF(self);
	AS3_STORE_WB_ANY(self->object, any_obj(NULL));
	AS3_STORE_WB_ANY(self->oldValue, any_obj(NULL));
	AS3_STORE_FIELD(TextField *, self, self->nameDisplay, NULL);
	AS3_STORE_FIELD(const char *, self, self->field, NULL);
	AS3_STORE_FIELD(const char *, self, self->custom, NULL);
	V_EventDispatcher_removeEventListener(self->valueDisplay, MouseEvent_MOUSE_UP, any_fn(self, (void *)WatchEntry_onMouseUp), false);
	V_EventDispatcher_removeEventListener(self->valueDisplay, KeyboardEvent_KEY_UP, any_fn(self, (void *)WatchEntry_onKeyUp), false);
	AS3_STORE_FIELD(TextField *, self, self->valueDisplay, NULL);
}

/**
 * Set the watch window Y height of the Flash <code>TextField</code> objects.
 */
void WatchEntry_setY(WatchEntry *self, Number Y)
{
	AS3_SELF(self);
	AS3_NN(TextField *, self->nameDisplay)->y = Y;
	AS3_NN(TextField *, self->valueDisplay)->y = Y;
}

/**
 * Adjust the width of the Flash <code>TextField</code> objects.
 */
void WatchEntry_updateWidth(WatchEntry *self, Number NameWidth, Number ValueWidth)
{
	AS3_SELF(self);
	V_DisplayObject_set_width(self->nameDisplay, NameWidth);
	V_DisplayObject_set_width(self->valueDisplay, ValueWidth);
	if (self->custom != NULL) {
		TextField_set_text(self->nameDisplay, self->custom);
	} else {
		TextField_set_text(self->nameDisplay, "");
		if (NameWidth > 120) {
			TextField_appendText((TextField *)self->nameDisplay, AS3_CAT(FlxU_getClassName(self->object, ((NameWidth < 240))), "."));
		}
		TextField_appendText((TextField *)self->nameDisplay, self->field);
	}
}

/**
 * Update the variable value on display with the current in-game value.
 */
bool WatchEntry_updateValue(WatchEntry *self)
{
	TextField *_t1;
	const char *_t2;
	AS3_SELF(self);
	if (self->editing) {
		return false;
	}
	_t1 = self->valueDisplay, TextField_set_text(_t1, (_t2 = any_to_str(dyn_index_in(NULL, self->object, any_str(self->field)))));
	return true;
	return false;
}

/**
 * A watch entry was clicked, so flip into edit mode for that entry.
 *
 * @param	FlashEvent	Flash mouse event.
 */
void WatchEntry_onMouseUp(WatchEntry *self, MouseEvent *FlashEvent)
{
	AS3_SELF(self);
	self->editing = true;
	AS3_STORE_WB_ANY(self->oldValue, dyn_index_in(NULL, self->object, any_str(self->field)));
	AS3_STORE_WB(const char *, AS3_NN(TextField *, self->valueDisplay)->type, TextFieldType_INPUT);
	TextField_setTextFormat((TextField *)self->valueDisplay, self->_blackText, (-1), (-1));
	AS3_NN(TextField *, self->valueDisplay)->background = true;
}

/**
 * Check to see if Enter, Tab or Escape were just released.
 * Enter or Tab submit the change, and Escape cancels it.
 *
 * @param	FlashEvent	Flash keyboard event.
 */
void WatchEntry_onKeyUp(WatchEntry *self, KeyboardEvent *FlashEvent)
{
	AS3_SELF(self);
	if (((((int64_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode) == (int64_t)13)) || (((int64_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode) == (int64_t)9))) || (((int64_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode) == (int64_t)27))) {
		/* enter or tab or escape */
		if ((int64_t)(AS3_NN(KeyboardEvent *, FlashEvent)->keyCode) == (int64_t)27) {
			WatchEntry_cancel((WatchEntry *)self);
		} else {
			WatchEntry_submit((WatchEntry *)self);
		}
	}
}

/**
 * Cancel the current edits and stop editing.
 */
void WatchEntry_cancel(WatchEntry *self)
{
	TextField *_t1;
	const char *_t2;
	AS3_SELF(self);
	_t1 = self->valueDisplay, TextField_set_text(_t1, (_t2 = any_to_str(self->oldValue)));
	WatchEntry_doneEditing((WatchEntry *)self);
}

/**
 * Submit the current edits and stop editing.
 */
void WatchEntry_submit(WatchEntry *self)
{
	AS3_SELF(self);
	dyn_index_set_in(NULL, self->object, any_str(self->field), any_str(TextField_get_text(self->valueDisplay)));
	WatchEntry_doneEditing((WatchEntry *)self);
}

/**
 * Helper function, switches the text field back to display mode.
 */
void WatchEntry_doneEditing(WatchEntry *self)
{
	AS3_SELF(self);
	AS3_STORE_WB(const char *, AS3_NN(TextField *, self->valueDisplay)->type, TextFieldType_DYNAMIC);
	TextField_setTextFormat((TextField *)self->valueDisplay, self->_whiteText, (-1), (-1));
	TextField_set_defaultTextFormat(self->valueDisplay, self->_whiteText);
	AS3_NN(TextField *, self->valueDisplay)->background = false;
	self->editing = false;
}

void WatchEntry_static_init(void)
{
}
