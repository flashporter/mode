/* org/flixel/system/replay/FrameRecord.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */

static const As3GcRef FrameRecord_gcRefs[] = {
	{(uint16_t)offsetof(FrameRecord, keys), 0},
	{(uint16_t)offsetof(FrameRecord, mouse), 0},
};
const As3Class FrameRecord_class = {
	"FrameRecord", NULL, (void *(*)(void))FrameRecord_new,
	.gcRefs = FrameRecord_gcRefs,
	.gcRefCount = 2,
};

FrameRecord *FrameRecord_new(void)
{
	FrameRecord *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FrameRecord_class;
	FrameRecord_ctor(self);
	return self;
}

/**
 * Instantiate array new frame record.
 */
void FrameRecord_ctor(FrameRecord *self)
{
	self->frame = 0;
	AS3_STORE_FIELD(As3List *, self, self->keys, NULL);
	AS3_STORE_FIELD(MouseRecord *, self, self->mouse, NULL);
}

/**
 * Load this frame record with input data from the input managers.
 *
 * @param Frame		What frame it is.
 * @param Keys		Keyboard data from the keyboard manager.
 * @param Mouse		Mouse data from the mouse manager.
 *
 * @return A reference to this <code>FrameRecord</code> object.
 *
 */
FrameRecord *FrameRecord_create(FrameRecord *self, Number Frame, As3List *Keys, MouseRecord *Mouse)
{
	AS3_SELF(self);
	self->frame = AS3_INT(Frame);
	AS3_STORE_FIELD(As3List *, self, self->keys, Keys);
	AS3_STORE_FIELD(MouseRecord *, self, self->mouse, Mouse);
	return self;
	return NULL;
}

/**
 * Clean up memory.
 */
void FrameRecord_destroy(FrameRecord *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3List *, self, self->keys, NULL);
	AS3_STORE_FIELD(MouseRecord *, self, self->mouse, NULL);
}

/**
 * Save the frame record data to array simple ASCII string.
 *
 * @return	A <code>String</code> object containing the relevant frame record data.
 */
const char *FrameRecord_save(FrameRecord *self)
{
	const char *output = NULL;
	Any object = ANY_NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3StrOwn output_own = {0};
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	output = AS3_CAT(as3_num_str(self->frame), "k");
	if (self->keys != NULL) {
		i = 0;
		l = AS3_NN(As3List *, self->keys)->length;
		while (i < l) {
			if ((int64_t)i > (int64_t)0) {
				output = AS3_CAT_OWN(&output_own, output, ",");
			}
			object = (_t1 = self->keys, _t2 = i++, List_get(_t1, (int32_t)(_t2)));
			output = AS3_CAT_OWN(&output_own, output, AS3_CAT(any_to_str(dyn_get_site(&_dx1, NULL, object, "code")), ":", any_to_str(dyn_get_site(&_dx2, NULL, object, "value"))));
		}
	}
	output = AS3_CAT_OWN(&output_own, output, "m");
	if (self->mouse != NULL) {
		output = AS3_CAT_OWN(&output_own, output, AS3_CAT(as3_num_str(AS3_NN(MouseRecord *, self->mouse)->x), ",", as3_num_str(AS3_NN(MouseRecord *, self->mouse)->y), ",", as3_num_str(AS3_NN(MouseRecord *, self->mouse)->button), ",", as3_num_str(AS3_NN(MouseRecord *, self->mouse)->wheel)));
	}
	return output;
	return NULL;
}

/**
 * Load the frame record data from array simple ASCII string.
 *
 * @param	Data	A <code>String</code> object containing the relevant frame record data.
 */
FrameRecord *FrameRecord_load(FrameRecord *self, const char *Data)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *array = NULL;
	const char *keyData = NULL;
	const char *mouseData = NULL;
	As3List *keyPair = NULL;
	As3List *_t1;
	uint32_t _t2;
	Any _t3;
	int32_t _t4;
	int32_t _t5;
	int32_t _t6;
	AS3_SELF(self);
	/* get frame number */
	array = as3_str_split(AS3_NN(const char *, Data), "k", 0x7fffffff);
	self->frame = AS3_INT(any_to_num(any_as_prim(List_get(array, 0), 's')));
	/* split up keyboard and mouse data */
	array = ((As3List *)any_to_obj(dyn_callv_site(&_dx3, NULL, (any_as_prim(List_get(array, 1), 's')), "split", 1, (Any[]){any_str("m")})));
	keyData = any_coerce_str(List_get(array, 0));
	mouseData = any_coerce_str(List_get(array, 1));
	/* parse keyboard data */
	if (as3_strlen(AS3_NN(const char *, keyData)) > 0) {
		/* get keystroke data pairs */
		array = as3_str_split(AS3_NN(const char *, keyData), ",", 0x7fffffff);
		/* go through each data pair and enter it into this frame's key state */
		i = 0;
		l = AS3_NN(As3List *, array)->length;
		while (i < l) {
			keyPair = ((As3List *)any_to_obj(dyn_callv_site(&_dx4, NULL, (any_as_prim((_t1 = array, _t2 = i++, List_get(_t1, (int32_t)(_t2))), 's')), "split", 1, (Any[]){any_str(":")})));
			if ((int64_t)(AS3_NN(As3List *, keyPair)->length) == (int64_t)2) {
				if (self->keys == NULL) {
					AS3_STORE_FIELD(As3List *, self, self->keys, List_new());
				}
				List_push(AS3_NN(As3List *, self->keys), (_t3 = any_num(AS3_INT(any_to_num(any_as_prim(List_get(keyPair, 0), 's')))), any_obj(Dict_of(2, "code", _t3, "value", any_num(AS3_INT(any_to_num(any_as_prim(List_get(keyPair, 1), 's'))))))));
			}
		}
	}
	/* mouse data is just 4 integers, easy peezy */
	if (as3_strlen(AS3_NN(const char *, mouseData)) > 0) {
		array = as3_str_split(AS3_NN(const char *, mouseData), ",", 0x7fffffff);
		if ((int64_t)(AS3_NN(As3List *, array)->length) >= (int64_t)4) {
			AS3_STORE_FIELD(MouseRecord *, self, self->mouse, (_t4 = AS3_INT(any_to_num(any_as_prim(List_get(array, 0), 's'))), _t5 = AS3_INT(any_to_num(any_as_prim(List_get(array, 1), 's'))), _t6 = AS3_INT(any_to_num(any_as_prim(List_get(array, 2), 's'))), MouseRecord_new(_t4, _t5, _t6, AS3_INT(any_to_num(any_as_prim(List_get(array, 3), 's'))))));
		}
	}
	return self;
	return NULL;
}

void FrameRecord_static_init(void)
{
}
