/* flash/net/FileReference.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

typedef struct FileReference_cancelSoon_env FileReference_cancelSoon_env;
struct FileReference_cancelSoon_env {
	void *up;
	FileReference *self;
	FileReference *self_;
};
static void FileReference_fn1(FileReference_cancelSoon_env *_penv);
static Any FileReference_fn1_thunk(void *_penv, int argc, const Any *argv);

static const GameVT FileReference_gvt = {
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
static const As3GcRef FileReference_gcRefs[] = {
	{(uint16_t)offsetof(FileReference, _listeners), 1},
	{(uint16_t)offsetof(FileReference, _dispatchTarget), 1},
	{(uint16_t)offsetof(FileReference, name), 0},
	{(uint16_t)offsetof(FileReference, type), 0},
	{(uint16_t)offsetof(FileReference, creationDate), 0},
	{(uint16_t)offsetof(FileReference, modificationDate), 0},
	{(uint16_t)offsetof(FileReference, creator), 0},
	{(uint16_t)offsetof(FileReference, data), 1},
	{(uint16_t)offsetof(FileReference, extension), 0},
};
const As3Class FileReference_class = {
	"FileReference", &EventDispatcher_class, (void *(*)(void))FileReference_new,
	.gvt = &FileReference_gvt,
	.gcRefs = FileReference_gcRefs,
	.gcRefCount = 9,
};

FileReference *FileReference_new(void)
{
	if (!FileReference_inited)
		FileReference_static_init();
	FileReference *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FileReference_class;
	EventDispatcher_fields((EventDispatcher *)self);
	FileReference_fields((FileReference *)self);
	FileReference_ctor(self);
	return self;
}

void FileReference_ctor(FileReference *self)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
}

void FileReference_cancelSoon(FileReference *self)
{
	AS3_SELF(self);
	FileReference_cancelSoon_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->self_ = NULL;
	AS3_STORE_WB(FileReference *, _env->self_, self);
	(TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(any_fn4(_env, (void *)FileReference_fn1, FileReference_fn1_thunk, 0), 0, List_new(), false);
}

bool FileReference_browse(FileReference *self, As3List *typeFilter)
{
	AS3_SELF(self);
	FileReference_cancelSoon((FileReference *)self);
	return true;
	return false;
}

void FileReference_save(FileReference *self, Any data, const char *defaultFileName)
{
	AS3_SELF(self);
	FileReference_cancelSoon((FileReference *)self);
}

void FileReference_download(FileReference *self, URLRequest *request, const char *defaultFileName)
{
	AS3_SELF(self);
	FileReference_cancelSoon((FileReference *)self);
}

void FileReference_upload(FileReference *self, URLRequest *request, const char *uploadDataFieldName, bool testUpload)
{
	AS3_SELF(self);
	FileReference_cancelSoon((FileReference *)self);
}

void FileReference_load(FileReference *self)
{
	AS3_SELF(self);
	FileReference_cancelSoon((FileReference *)self);
}

void FileReference_cancel(FileReference *self)
{
	AS3_SELF(self);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void FileReference_fields(FileReference *self)
{
	self->size = 0;
	self->data = ANY_NULL;
}

bool FileReference_inited;
void FileReference_static_init(void)
{
	if (FileReference_inited)
		return;
	FileReference_inited = true;
	EventDispatcher_static_init();
}

static void FileReference_fn1(FileReference_cancelSoon_env *_penv)
{
	(void)_penv;
	FileReference *self = _penv->self;
	(void)self;
	EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, Event_new(Event_CANCEL, false, false));
}

static Any FileReference_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	FileReference_fn1(_penv);
	return ANY_UNDEF;
}

