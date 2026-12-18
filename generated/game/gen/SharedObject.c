/* flash/net/SharedObject.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

Any SharedObject_aliases = {.tag = ANY_T_NULL};
uint32_t SharedObject_defaultObjectEncoding = 3;
Any SharedObject__open = {.tag = ANY_T_NULL};
const char *SharedObject_HEX = "0123456789abcdef";

static const GameVT SharedObject_gvt = {
	.EventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.EventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.EventDispatcher_eventParent = (void *)EventDispatcher_eventParent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef SharedObject_gcRefs[] = {
	{(uint16_t)offsetof(SharedObject, _listeners), 1},
	{(uint16_t)offsetof(SharedObject, _dispatchTarget), 1},
	{(uint16_t)offsetof(SharedObject, data), 1},
	{(uint16_t)offsetof(SharedObject, client), 1},
	{(uint16_t)offsetof(SharedObject, _name), 0},
};
const As3Class SharedObject_class = {
	"SharedObject", &EventDispatcher_class, (void *(*)(void))SharedObject_new,
	.gvt = &SharedObject_gvt,
	.gcRefs = SharedObject_gcRefs,
	.gcRefCount = 5,
};

SharedObject *SharedObject_new(void)
{
	if (!SharedObject_inited)
		SharedObject_static_init();
	SharedObject *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SharedObject_class;
	EventDispatcher_fields((EventDispatcher *)self);
	SharedObject_fields((SharedObject *)self);
	SharedObject_ctor(self);
	return self;
}

void SharedObject_ctor(SharedObject *self)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
}

/* the file of a (name, localPath) pair, different for every pair (audit F3DS-01, 2026-11-25): the */
/* old `localPath + "_" + name` gave ("c", "/a_b") and ("b_c", "/a") one save, and the data folder's */
/* file names (letters, digits - _ . only) joined more. Here every other character, "_" too, is */
/* "_" and four hex digits, and "__" (which no escape makes) parts the path from the name. A plain */
/* name without a path keeps its old file name. Very long names end in a hash (file name length). */
/* Capital letters are escaped too: the SD card (FAT) and Windows see "Slot" and "slot" as one */
/* file, so two saves told apart only by case were one (audit DS-02, 2026-11-26). The names of */
/* the naming before (capitals kept) are still read: fileNameCased. */
const char *SharedObject_fileName(const char *name, const char *localPath)
{
	return SharedObject_named(name, localPath, true);
	return NULL;
}

const char *SharedObject_fileNameCased(const char *name, const char *localPath)
{
	return SharedObject_named(name, localPath, false);
	return NULL;
}

const char *SharedObject_named(const char *name, const char *localPath, bool capitals)
{
	const char *file = NULL;
	file = AS3_CAT((((localPath == NULL) ? "" : AS3_CAT(SharedObject_escape(localPath, capitals), "__"))), SharedObject_escape(((name == NULL) ? "null" : name), capitals));
	if (as3_strlen(AS3_NN(const char *, file)) > 150) {
		file = AS3_CAT(as3_str_substr(AS3_NN(const char *, file), 0, 120), "_h", SharedObject_hash(file, 5381), SharedObject_hash(file, 2166136261u));
	}
	return file;
	return NULL;
}

const char *SharedObject_escape(const char *s, bool capitals)
{
	const char *out = NULL;
	int32_t i = 0;
	int32_t c = 0;
	As3StrOwn out_own = {0};
	out = "";
	for (i = 0; i < as3_strlen(AS3_NN(const char *, s)); i++) {
		c = AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, s), i));
		if (((((((c >= 48) && (c <= 57))) || (((!capitals && (c >= 65)) && (c <= 90)))) || (((c >= 97) && (c <= 122)))) || (c == 45)) || (c == 46)) {
			out = AS3_CAT_OWN(&out_own, out, as3_str_charAt(AS3_NN(const char *, s), i));
		} else {
			out = AS3_CAT_OWN(&out_own, out, AS3_CAT("_", as3_str_charAt(AS3_NN(const char *, SharedObject_HEX), ((AS3_SAR(c, 12)) & 15)), as3_str_charAt(AS3_NN(const char *, SharedObject_HEX), ((AS3_SAR(c, 8)) & 15)), as3_str_charAt(AS3_NN(const char *, SharedObject_HEX), ((AS3_SAR(c, 4)) & 15)), as3_str_charAt(AS3_NN(const char *, SharedObject_HEX), (c & 15))));
		}
	}
	return out;
	return NULL;
}

const char *SharedObject_hash(const char *s, uint32_t h)
{
	int32_t i = 0;
	const char *out = NULL;
	int32_t k = 0;
	uint32_t _t1;
	As3StrOwn out_own = {0};
	for (i = 0; i < as3_strlen(AS3_NN(const char *, s)); i++) {
		h = AS3_UINT(((Number)((_t1 = h, ((int32_t)(_t1) ^ AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, s), i))))) * 16777619));
	}
	out = "";
	for (k = 28; k >= 0; k -= 4) {
		out = AS3_CAT_OWN(&out_own, out, as3_str_charAt(AS3_NN(const char *, SharedObject_HEX), ((AS3_SAR((int32_t)(h), k)) & 15)));
	}
	return out;
	return NULL;
}

SharedObject *SharedObject_getLocal(const char *name, const char *localPath, bool secure)
{
	const char *key = NULL;
	SharedObject *so = NULL;
	const char *text = NULL;
	const char *cased = NULL;
	const char *old = NULL;
	Any parsed = ANY_UNDEF;
	key = SharedObject_fileName(name, localPath);
	if (!any_is_null(dyn_index_in(&SharedObject_class, SharedObject__open, any_str(key)))) {
		return AS3_ANY_TO(SharedObject *, dyn_index_in(&SharedObject_class, SharedObject__open, any_str(key)), &SharedObject_class);
	}
	so = SharedObject_new();
	AS3_STORE_FIELD(const char *, AS3_NN(SharedObject *, so), AS3_NN(SharedObject *, so)->_name, key);
	text = NativeFile_readData(key);
	if (text == NULL) {
		/* a save written under an older file name is read once; the next flush writes the new one: */
		/* capitals kept (before DS-02), then `localPath + "_" + name` (before F3DS-01) */
		cased = SharedObject_fileNameCased(name, localPath);
		if (!as3_streq(cased, key)) {
			text = NativeFile_readData(cased);
		}
	}
	if (text == NULL) {
		old = AS3_CAT((((localPath == NULL) ? "" : AS3_CAT(localPath, "_"))), name);
		if (!as3_streq(old, key)) {
			text = NativeFile_readDataLegacy(old);
		}
		/* ("/" in it: the old file name had '_') */
	}
	if (text != NULL) {
		parsed = SharedObject_decode(text, LIST(any_num(0)));
		if (!any_is_null(parsed) && as3_streq(any_typeof(parsed), "object")) {
			AS3_STORE_WB_ANY(AS3_NN(SharedObject *, so)->data, parsed);
		}
	}
	dyn_index_set_in(&SharedObject_class, SharedObject__open, any_str(key), any_obj(so));
	return so;
	return NULL;
}

SharedObject *SharedObject_getRemote(const char *name, const char *remotePath, Any persistence, bool secure)
{
	return SharedObject_getLocal(name, NULL, false);
	return NULL;
}

const char *SharedObject_flush(SharedObject *self, int32_t minDiskSpace)
{
	const char *_t1;
	AS3_SELF(self);
	/* a write that failed (SD card full or read-only, no data folder) is Flash's Error #2130, */
	/* not "flushed" (2026-11-22: the result of the write was not looked at) */
	if (self->_name == NULL) {
		/* `new SharedObject()`, not getLocal: it has no file (audit NK8) */
		return SharedObjectFlushStatus_FLUSHED;
	}
	if (!(_t1 = self->_name, NativeFile_writeData(_t1, SharedObject_encode(self->data)))) {
		as3_throw(any_obj(Error_new("Error #2130: Unable to flush SharedObject.", 2130)));
	}
	return SharedObjectFlushStatus_FLUSHED;
	return NULL;
}

void SharedObject_clear(SharedObject *self)
{
	const char *_t1;
	AS3_SELF(self);
	AS3_STORE_WB_ANY(self->data, any_obj(Dict_new()));
	if (self->_name != NULL) {
		_t1 = self->_name, NativeFile_writeData(_t1, SharedObject_encode(self->data));
	}
}

/* a local save is written when it is closed, as in Flash (flush's documentation: "when you call */
/* SharedObject.clear() or SharedObject.close()"); Level Up! saves its progress with close() alone */
/* (T_SaveClose, 2026-12-11). A failed write throws nothing here: Flash's close() reports nothing. */
void SharedObject_close(SharedObject *self)
{
	const char *_t1;
	AS3_SELF(self);
	if (self->_name != NULL) {
		_t1 = self->_name, NativeFile_writeData(_t1, SharedObject_encode(self->data));
	}
}

void SharedObject_connect(SharedObject *self, Any myConnection, const char *params)
{
	AS3_SELF(self);
}

void SharedObject_send(SharedObject *self, As3List *args)
{
	AS3_SELF(self);
}

void SharedObject_setProperty(SharedObject *self, const char *propertyName, Any value)
{
	AS3_SELF(self);
	dyn_index_set_in(&SharedObject_class, self->data, any_str(propertyName), value);
}

void SharedObject_setDirty(SharedObject *self, const char *propertyName)
{
	AS3_SELF(self);
}

uint32_t SharedObject_get_size(SharedObject *self)
{
	AS3_SELF(self);
	return AS3_UINT(as3_strlen(AS3_NN(const char *, SharedObject_encode(self->data))));
	return 0;
}

/* ---- a text form of the values ----------------------------------------------------------- */
const char *SharedObject_encode(Any v)
{
	return SharedObject_encodeValue(v, List_new());
	return NULL;
}

const char *SharedObject_encodeValue(Any volatile v, As3List *volatile stack)
{
	const char *volatile x = NULL;
	const char *volatile out = NULL;
	As3Bytes *volatile ba = NULL;
	As3List *volatile a = NULL;
	int32_t volatile i = 0;
	As3List *volatile keys = NULL;
	const char *volatile k = NULL;
	const char *volatile own = NULL;
	const char *volatile alias = NULL;
	uint32_t _i2;
	As3List *_l2;
	uint32_t _i3;
	As3List *_l3;
	if (any_strict_eq(v, ANY_UNDEF)) {
		return "u";
	}
	if (any_strict_eq(v, any_obj(NULL))) {
		return "n";
	}
	if (any_is_bool(v)) {
		return (any_to_bool(v) ? "t" : "f");
	}
	if (any_is_num(v)) {
		return AS3_CAT("d", any_String(v), ";");
	}
	if (any_is_str(v)) {
		return AS3_CAT("s", as3_num_str(as3_strlen(AS3_NN(const char *, any_String(v)))), ":", any_to_str(v));
	}
	if (as3_is(any_to_inst(v), &Date_class)) {
		return AS3_CAT("D", as3_num_str(Date_getTime((Date *)(AS3_AS(any_to_inst(v), Date)))), ";");
	}
	if (as3_is(any_to_inst(v), &As3Xml_class)) {
		x = Xml_toXMLString(((As3Xml *)as3_as(any_to_inst(v), &As3Xml_class)));
		return AS3_CAT("x", as3_num_str(as3_strlen(AS3_NN(const char *, x))), ":", x);
	}
	if (as3_is(any_to_inst(v), &ByteArray_class)) {
		/* its bytes as hex digits (any byte value; the file stays text) */
		/* (at once in C: a string per byte and an Array of them were 40 % of Snailiad's save frame's */
		/* allocations; audit, 2026-11-26) */
		ba = (As3Bytes *)as3_as(any_to_inst(v), &As3Bytes_class);
		return AS3_CAT("b", as3_num_str(AS3_NN(As3Bytes *, ba)->length), ":", NativeFile_hexOf(any_obj(ba)));
	}
	if (((as3_is(any_to_inst(v), &As3List_class) || as3_streq(any_typeof(v), "object"))) && (List_indexOf(AS3_NN(As3List *, stack), v) >= 0)) {
		as3_throw(any_obj(Error_new("Error #2130: SharedObject cannot encode a cyclic structure.", 2130)));
	}
	List_push(AS3_NN(As3List *, stack), v);
	{
		As3Try _try1;
		bool _try1_pass = false;
		as3_try_enter(&_try1);
		if (setjmp(_try1.jb) == 0) {
			if (as3_is(any_to_inst(v), &As3List_class)) {
				a = (As3List *)as3_as(any_to_inst(v), &As3List_class);
				out = AS3_CAT("a", as3_num_str(List_length(AS3_NN(As3List *, a))), ":");
				for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, a))); i++) {
					/* a hole stays one (AMF writes only the indices that exist): "h"; written as undefined it came back */
					/* as an item that `for each` visits */
					out = AS3_CAT(out, (dyn_has_in(AS3_SCOPE_PUBLIC, any_obj(a), any_num(i)) ? SharedObject_encodeValue(List_get(a, i), stack) : "h"));
				}
				{ const char *_ret = out;
				as3_try_leave();
				/* finally (on the way out of the try) */ {
					/* the public variables of the object's class first (AMF writes them; for...in does not list */
					/* them: audit AUD-041), then its dynamic properties. They come back as an Object's properties. */
					/* an object of a class with an alias (registerClassAlias): "c", the alias, then the object, so it */
					/* comes back as that class (AMF writes the alias too; T_SaveAlias) */
					List_pop(AS3_NN(As3List *, stack));
				}
				return _ret; }
			}
			keys = (As3List *)as3_as(any_to_inst(NativeReflect_publicVars(v)), &As3List_class);
			for (_l2 = any_keys(v), _i2 = 0; _l2 != NULL && _i2 < _l2->length; _i2++) {
				k = any_coerce_str(List_get(_l2, _i2));
				if (List_indexOf(AS3_NN(As3List *, keys), any_str(k)) < 0) {
					List_push(AS3_NN(As3List *, keys), any_str(k));
				}
			}
			out = "";
			own = NULL;
			for (_l3 = any_keys(SharedObject_aliases), _i3 = 0; _l3 != NULL && _i3 < _l3->length; _i3++) {
				alias = any_coerce_str(List_get(_l3, _i3));
				if (own == NULL) {
					own = any_className(v);
				}
				if (as3_streq(any_className(dyn_index_in(&SharedObject_class, SharedObject_aliases, any_str(alias))), own)) {
					out = AS3_CAT("c", SharedObject_encodeValue(any_str(alias), stack));
					break;
				}
			}
			out = AS3_CAT(out, AS3_CAT("o", as3_num_str(List_length(AS3_NN(As3List *, keys))), ":"));
			for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, keys))); i++) {
				out = AS3_CAT(out, AS3_CAT(SharedObject_encodeValue(List_get(keys, i), stack), SharedObject_encodeValue(dyn_index_in(&SharedObject_class, v, List_get(keys, i)), stack)));
			}
			{ const char *_ret = out;
			as3_try_leave();
			/* finally (on the way out of the try) */ {
				List_pop(AS3_NN(As3List *, stack));
			}
			return _ret; }
			as3_try_leave();
		}
		else
			_try1_pass = true; /* no catch for this error: on to the next try, after finally */
		/* finally */ {
			List_pop(AS3_NN(As3List *, stack));
		}
		if (_try1_pass)
			as3_throw(_try1.error);
	}
	return NULL;
}

/* at[0]: the read position */
Any SharedObject_decode(const char *s, As3List *at)
{
	const char *c = NULL;
	const char *aliasName = NULL;
	Any values = ANY_UNDEF;
	const void *cls = NULL;
	Any made = ANY_UNDEF;
	const char *field = NULL;
	int32_t end = 0;
	Number num = NAN;
	int32_t n = 0;
	Any whole = ANY_UNDEF;
	As3Bytes *bytes = NULL;
	int32_t k2 = 0;
	const char *str = NULL;
	As3List *a = NULL;
	int32_t i = 0;
	Any o = ANY_NULL;
	const char *key = NULL;
	Number _t1;
	Any _t2;
	uint32_t _i3;
	As3List *_l3;
	Number _t4;
	As3List *_t5;
	int32_t _t6;
	Any _t7;
	Any _t8;
	const char *_t9;
	Any _t10;
	if (((s == NULL) || (any_to_num(List_get(at, 0)) < 0)) || (any_to_num(List_get(at, 0)) >= as3_strlen(AS3_NN(const char *, s)))) {
		return ANY_UNDEF;
	}
	c = as3_str_charAt(AS3_NN(const char *, s), (_t1 = any_to_num(List_get(at, 0)), List_set(at, 0, any_num(((+(any_to_num(List_get(at, 0)))) + 1))), _t1));
	if (as3_streq(c, "c")) {
		/* an object of a class with an alias: a new object of the class the program gave that alias, */
		/* its values set by name (as Flash: the constructor without arguments, then the fields). An */
		/* alias the program did not register gives the plain Object. */
		aliasName = any_coerce_str(SharedObject_decode(s, at));
		values = SharedObject_decode(s, at);
		cls = ((_t2 = dyn_index_in(&SharedObject_class, SharedObject_aliases, any_str(aliasName))), _t2.tag == ANY_T_CLASS ? any_to_classref(_t2) : NULL);
		if ((cls == NULL) || any_is_null(values)) {
			return values;
		}
		made = as3_newv(cls, 0, NULL);
		for (_l3 = any_keys(values), _i3 = 0; _l3 != NULL && _i3 < _l3->length; _i3++) {
			field = any_coerce_str(List_get(_l3, _i3));
			dyn_index_set_in(&SharedObject_class, made, any_str(field), dyn_index_in(&SharedObject_class, values, any_str(field)));
		}
		return made;
	}
	if (as3_streq(c, "u")) {
		return ANY_UNDEF;
	}
	if (as3_streq(c, "n")) {
		return any_obj(NULL);
	}
	if (as3_streq(c, "t")) {
		return any_bool(true);
	}
	if (as3_streq(c, "f")) {
		return any_bool(false);
	}
	if (as3_streq(c, "d") || as3_streq(c, "D")) {
		end = as3_str_indexOf(AS3_NN(const char *, s), ";", any_to_num(List_get(at, 0)));
		if (end < 0) {
			return ANY_UNDEF;
		}
		num = as3_str_num(as3_str_substring(AS3_NN(const char *, s), any_to_num(List_get(at, 0)), end));
		List_set(at, 0, any_num(((int64_t)end + 1)));
		return (as3_streq(c, "d") ? any_num(num) : any_obj(Date_new(any_num(num), NAN, 1, 0, 0, 0, 0)));
	}
	end = as3_str_indexOf(AS3_NN(const char *, s), ":", any_to_num(List_get(at, 0)));
	if (end < 0) {
		return ANY_UNDEF;
	}
	n = AS3_INT(as3_str_num(as3_str_substring(AS3_NN(const char *, s), any_to_num(List_get(at, 0)), end)));
	List_set(at, 0, any_num(((int64_t)end + 1)));
	if ((n < 0) || (n > (as3_strlen(AS3_NN(const char *, s)) - any_to_num(List_get(at, 0))))) {
		return ANY_UNDEF;
	}
	if (as3_streq(c, "b")) {
		if (((Number)n * 2) > (as3_strlen(AS3_NN(const char *, s)) - any_to_num(List_get(at, 0)))) {
			return ANY_UNDEF;
		}
		whole = NativeFile_bytesOfHex(s, AS3_INT(any_to_num(List_get(at, 0))), n);
		/* all hex digits: at once in C */
		if (!any_is_null(whole)) {
			List_set(at, 0, any_add(List_get(at, 0), any_num(((Number)n * 2))));
			return whole;
		}
		bytes = As3Bytes_new();
		for (k2 = 0; k2 < n; k2++) {
			As3Bytes_writeByte(bytes, AS3_INT(parseIntRadix(as3_str_substr(AS3_NN(const char *, s), any_to_num(any_add(List_get(at, 0), any_num(((Number)k2 * 2)))), 2), 16)));
		}
		List_set(at, 0, any_add(List_get(at, 0), any_num(((Number)n * 2))));
		AS3_NN(As3Bytes *, bytes)->position = 0;
		return any_obj(bytes);
	}
	if (as3_streq(c, "s") || as3_streq(c, "x")) {
		str = as3_str_substr(AS3_NN(const char *, s), any_to_num(List_get(at, 0)), n);
		List_set(at, 0, any_add(List_get(at, 0), any_num(n)));
		return (as3_streq(c, "s") ? any_str(str) : any_obj(Xml_parseStrict(str)));
	}
	if (as3_streq(c, "a")) {
		a = List_new();
		for (i = 0; i < n; i++) {
			if ((any_to_num(List_get(at, 0)) < as3_strlen(AS3_NN(const char *, s))) && as3_streq(as3_str_charAt(AS3_NN(const char *, s), any_to_num(List_get(at, 0))), "h")) {
				_t4 = any_to_num(List_get(at, 0)), List_set(at, 0, any_num(((+(any_to_num(List_get(at, 0)))) + 1))), _t4;
				/* a hole: no item */
				continue;
			}
			_t5 = a, _t6 = i, _t7 = SharedObject_decode(s, at), List_set(_t5, _t6, _t7);
		}
		List_setLength(a, AS3_UINT(n), ANY_UNDEF);
		return any_obj(a);
	}
	o = any_obj(Dict_new());
	for (i = 0; i < n; i++) {
		key = any_coerce_str(SharedObject_decode(s, at));
		_t8 = o, _t9 = key, _t10 = SharedObject_decode(s, at), dyn_index_set_in(&SharedObject_class, _t8, any_str(_t9), _t10);
	}
	return o;
	return ANY_UNDEF;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SharedObject_fields(SharedObject *self)
{
	AS3_STORE_WB_ANY(self->data, any_obj(Dict_new()));
	self->objectEncoding = 3;
	self->client = ANY_NULL;
	self->fps = 0;
}

bool SharedObject_inited;
void SharedObject_static_init(void)
{
	if (SharedObject_inited)
		return;
	SharedObject_inited = true;
	EventDispatcher_static_init();
	SharedObject_aliases = any_obj(Dict_new());
	SharedObject__open = any_obj(Dict_new());
}
