/* org/flixel/FlxSave.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */

uint32_t FlxSave_SUCCESS = 0;
uint32_t FlxSave_PENDING = 1;
uint32_t FlxSave_ERROR = 2;

static const As3GcRef FlxSave_gcRefs[] = {
	{(uint16_t)offsetof(FlxSave, data), 1},
	{(uint16_t)offsetof(FlxSave, name), 0},
	{(uint16_t)offsetof(FlxSave, _sharedObject), 0},
	{(uint16_t)offsetof(FlxSave, _onComplete), 1},
};
const As3Class FlxSave_class = {
	"FlxSave", NULL, (void *(*)(void))FlxSave_new,
	.gcRefs = FlxSave_gcRefs,
	.gcRefCount = 4,
};

FlxSave *FlxSave_new(void)
{
	FlxSave *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxSave_class;
	AS3_STORE_WB_ANY(self->data, ANY_NULL);
	AS3_STORE_WB_ANY(self->_onComplete, ANY_NULL);
	FlxSave_ctor(self);
	return self;
}

/**
 * Blanks out the containers.
 */
void FlxSave_ctor(FlxSave *self)
{
	FlxSave_destroy((FlxSave *)self);
}

/**
 * Clean up memory.
 */
void FlxSave_destroy(FlxSave *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(SharedObject *, self, self->_sharedObject, NULL);
	AS3_STORE_FIELD(const char *, self, self->name, NULL);
	AS3_STORE_WB_ANY(self->data, any_obj(NULL));
	AS3_STORE_WB_ANY(self->_onComplete, any_obj(NULL));
	self->_closeRequested = false;
}

/**
 * Automatically creates or reconnects to locally saved data.
 *
 * @param	Name	The name of the object (should be the same each time to access old data).
 *
 * @return	Whether or not you successfully connected to the save data.
 */
bool FlxSave_bind(FlxSave *self, const char *volatile Name)
{
	AS3_SELF(self);
	FlxSave_destroy((FlxSave *)self);
	AS3_STORE_FIELD(const char *, self, self->name, Name);
	{
		As3Try _try1;
		bool _try1_pass = false;
		as3_try_enter(&_try1);
		if (setjmp(_try1.jb) == 0) {
			AS3_STORE_FIELD(SharedObject *, self, self->_sharedObject, ((SharedObject_inited ? (void)0 : SharedObject_static_init()), SharedObject_getLocal(self->name, NULL, false)));
			as3_try_leave();
		}
		else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
			Error *e = AS3_ANY_TO(Error *, _try1.error, &Error_class);
			(void)e;
			FlxG_log(any_str("ERROR: There was a problem binding to\nthe shared object data from FlxSave."));
			FlxSave_destroy((FlxSave *)self);
			return false;
		}
		else
			_try1_pass = true; /* no catch for this error: on to the next try, after finally */
		if (_try1_pass)
			as3_throw(_try1.error);
	}
	AS3_STORE_WB_ANY(self->data, AS3_NN(SharedObject *, self->_sharedObject)->data);
	return true;
	return false;
}

/**
 * A way to safely call <code>flush()</code> and <code>destroy()</code> on your save file.
 * Will correctly handle storage size popups and all that good stuff.
 * If you don't want to save your changes first, just call <code>destroy()</code> instead.
 *
 * @param	MinFileSize		If you need X amount of space for your save, specify it here.
 * @param	OnComplete		This callback will be triggered when the data is written successfully.
 *
 * @return	The result of result of the <code>flush()</code> call (see below for more details).
 */
bool FlxSave_close(FlxSave *self, uint32_t MinFileSize, Any OnComplete)
{
	AS3_SELF(self);
	self->_closeRequested = true;
	return FlxSave_flush((FlxSave *)self, MinFileSize, OnComplete);
	return false;
}

/**
 * Writes the local shared object to disk immediately.  Leaves the object open in memory.
 *
 * @param	MinFileSize		If you need X amount of space for your save, specify it here.
 * @param	OnComplete		This callback will be triggered when the data is written successfully.
 *
 * @return	Whether or not the data was written immediately.  False could be an error OR a storage request popup.
 */
bool FlxSave_flush(FlxSave *self, uint32_t volatile MinFileSize, Any volatile OnComplete)
{
	const char *volatile result = NULL;
	AS3_SELF(self);
	if (!(FlxSave_checkBinding((FlxSave *)self))) {
		return false;
	}
	AS3_STORE_WB_ANY(self->_onComplete, OnComplete);
	result = NULL;
	{
		As3Try _try1;
		bool _try1_pass = false;
		as3_try_enter(&_try1);
		if (setjmp(_try1.jb) == 0) {
			result = SharedObject_flush((SharedObject *)self->_sharedObject, (int32_t)(MinFileSize));
			as3_try_leave();
		}
		else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
			Error *e = AS3_ANY_TO(Error *, _try1.error, &Error_class);
			(void)e;
			return FlxSave_onDone((FlxSave *)self, FlxSave_ERROR);
		}
		else
			_try1_pass = true; /* no catch for this error: on to the next try, after finally */
		if (_try1_pass)
			as3_throw(_try1.error);
	}
	if (as3_streq(result, SharedObjectFlushStatus_PENDING)) {
		V_EventDispatcher_addEventListener(self->_sharedObject, NetStatusEvent_NET_STATUS, any_fn(self, (void *)FlxSave_onFlushStatus), false, 0, false);
	}
	return FlxSave_onDone((FlxSave *)self, ((as3_streq(result, SharedObjectFlushStatus_FLUSHED)) ? FlxSave_SUCCESS : FlxSave_PENDING));
	return false;
}

/**
 * Erases everything stored in the local shared object.
 * Data is immediately erased and the object is saved that way,
 * so use with caution!
 *
 * @return	Returns false if the save object is not bound yet.
 */
bool FlxSave_erase(FlxSave *self)
{
	AS3_SELF(self);
	if (!(FlxSave_checkBinding((FlxSave *)self))) {
		return false;
	}
	SharedObject_clear((SharedObject *)self->_sharedObject);
	return true;
	return false;
}

/**
 * Event handler for special case storage requests.
 *
 * @param	E	Flash net status event.
 */
void FlxSave_onFlushStatus(FlxSave *self, NetStatusEvent *E)
{
	AS3_SELF(self);
	V_EventDispatcher_removeEventListener(self->_sharedObject, NetStatusEvent_NET_STATUS, any_fn(self, (void *)FlxSave_onFlushStatus), false);
	FlxSave_onDone((FlxSave *)self, ((as3_streq(any_to_str(dyn_get_site(&_dx1, NULL, AS3_NN(NetStatusEvent *, E)->info, "code")), "SharedObject.Flush.Success")) ? FlxSave_SUCCESS : FlxSave_ERROR));
}

/**
 * Event handler for special case storage requests.
 * Handles logging of errors and calling of callback.
 *
 * @param	Result		One of the result codes (PENDING, ERROR, or SUCCESS).
 *
 * @return	Whether the operation was a success or not.
 */
bool FlxSave_onDone(FlxSave *self, uint32_t Result)
{
	int _s1;
	uint32_t _t2;
	AS3_SELF(self);
	_t2 = Result;
	_s1 = (_t2 == FlxSave_PENDING) ? 0 : (_t2 == FlxSave_ERROR) ? 1 : 2;
	switch (_s1) {
	case 0:
		FlxG_log(any_str("FLIXEL: FlxSave is requesting extra storage space."));
		break;
	case 1:
		FlxG_log(any_str("ERROR: There was a problem flushing\nthe shared object data from FlxSave."));
		break;
	case 2:
		break;
		;
	}
	if (!any_is_null(self->_onComplete)) {
		any_callv(self->_onComplete, 1, (Any[]){any_bool((Result == FlxSave_SUCCESS))});
	}
	if (self->_closeRequested) {
		FlxSave_destroy((FlxSave *)self);
	}
	return (Result == FlxSave_SUCCESS);
	return false;
}

/**
 * Handy utility function for checking and warning if the shared object is bound yet or not.
 *
 * @return	Whether the shared object was bound yet.
 */
bool FlxSave_checkBinding(FlxSave *self)
{
	AS3_SELF(self);
	if (self->_sharedObject == NULL) {
		FlxG_log(any_str("FLIXEL: You must call FlxSave.bind()\nbefore you can read or write data."));
		return false;
	}
	return true;
	return false;
}

void FlxSave_static_init(void)
{
}
