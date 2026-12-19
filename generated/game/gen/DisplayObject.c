/* flash/display/DisplayObject.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

int32_t DisplayObject__instances = 0;
bool DisplayObject_sigBad = false;
DisplayObjectContainer *DisplayObject_adoptingStage;
const void *DisplayObject_adoptingClass;
LoaderInfo *DisplayObject__swfInfo;
Any DisplayObject__broadcast = {.tag = ANY_T_NULL};
Any DisplayObject__broadcastWeak = {.tag = ANY_T_NULL};
Number DisplayObject_pointerX = (-10000);
Number DisplayObject_pointerY = (-10000);
const char *DisplayObject_blendFromAbove;
As3List *DisplayObject__rMPool;
As3List *DisplayObject__rCTPool;
int32_t DisplayObject__rDepth = 0;
Matrix *DisplayObject__scratchMx;
Matrix *DisplayObject__rootMx;
Matrix *DisplayObject__scratchLmMx;
Matrix *DisplayObject_IDENTITY_MX;
Rectangle *DisplayObject__scratchRect;
Point *DisplayObject__scratchPt;
As3List *DisplayObject__gM;
As3List *DisplayObject__gCT;
Number DisplayObject_iA = NAN;
Number DisplayObject_iB = NAN;
Number DisplayObject_iC = NAN;
Number DisplayObject_iD = NAN;
Number DisplayObject_iX = NAN;
Number DisplayObject_iY = NAN;
Number DisplayObject_cA = NAN;
Number DisplayObject_cB = NAN;
Number DisplayObject_cC = NAN;
Number DisplayObject_cD = NAN;
Number DisplayObject_cX = NAN;
Number DisplayObject_cY = NAN;
Number DisplayObject_lA = NAN;
Number DisplayObject_lB = NAN;
Number DisplayObject_lC = NAN;
Number DisplayObject_lD = NAN;
Number DisplayObject_accL = NAN;
Number DisplayObject_accT = NAN;
Number DisplayObject_accR = NAN;
Number DisplayObject_accB = NAN;
bool DisplayObject_accAny = false;
Number DisplayObject_boxL = NAN;
Number DisplayObject_boxT = NAN;
Number DisplayObject_boxR = NAN;
Number DisplayObject_boxB = NAN;
Number DisplayObject_measL = NAN;
Number DisplayObject_measT = NAN;
Number DisplayObject_measR = NAN;
Number DisplayObject_measB = NAN;
Number DisplayObject_hitLocalX = NAN;
Number DisplayObject_hitLocalY = NAN;
int32_t DisplayObject_clipsDrawn = 0;
int32_t DisplayObject_CLIP_STILL = 8;
int32_t DisplayObject_CLIP_GPU_MIN = 1024;
int32_t DisplayObject_FILTER_MAX_PIXELS = 163840;
DisplayObject *DisplayObject__ignoreSelfFilter = NULL;
BitmapData *DisplayObject_layerTarget = NULL;
As3List *DisplayObject_layerPool;
int32_t DisplayObject_layerUsed = 0;
int32_t DisplayObject_BAKES_PER_FRAME = 3;
bool DisplayObject_bakeOff = false;
int32_t DisplayObject_bakeBudget;
bool DisplayObject_layerSmooth = false;
int32_t DisplayObject_layerFrame = 0;
int32_t DisplayObject_CACHE_MAX_PIXELS = 65536;
As3List *DisplayObject__cutPool;
int32_t DisplayObject__cuts = 0;
As3List *DisplayObject_IDENTITY_CT;

static const GameVT DisplayObject_gvt = {
	.DisplayObject_contentRect = (void *)DisplayObject_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)DisplayObject_renderContent,
	.DisplayObject_sigOf = (void *)DisplayObject_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObject_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)DisplayObject_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObject_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObject_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObject_renderTree,
	.DisplayObject_contentCacheKey = (void *)DisplayObject_contentCacheKey,
	.DisplayObject_pixelContent = (void *)DisplayObject_pixelContent,
	.DisplayObject_contentRecordable = (void *)DisplayObject_contentRecordable,
	.DisplayObject_drawContent = (void *)DisplayObject_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef DisplayObject_gcRefs[] = {
	{(uint16_t)offsetof(DisplayObject, _listeners), 1},
	{(uint16_t)offsetof(DisplayObject, _dispatchTarget), 1},
	{(uint16_t)offsetof(DisplayObject, name), 0},
	{(uint16_t)offsetof(DisplayObject, _mask), 0},
	{(uint16_t)offsetof(DisplayObject, _maskOwner), 0},
	{(uint16_t)offsetof(DisplayObject, _parent), 0},
	{(uint16_t)offsetof(DisplayObject, loadedBy), 0},
	{(uint16_t)offsetof(DisplayObject, blendMode), 0},
	{(uint16_t)offsetof(DisplayObject, filters), 0},
	{(uint16_t)offsetof(DisplayObject, scrollRect), 0},
	{(uint16_t)offsetof(DisplayObject, opaqueBackground), 1},
	{(uint16_t)offsetof(DisplayObject, accessibilityProperties), 1},
	{(uint16_t)offsetof(DisplayObject, scale9Grid), 0},
	{(uint16_t)offsetof(DisplayObject, _clipBd), 0},
	{(uint16_t)offsetof(DisplayObject, _filterBd), 0},
	{(uint16_t)offsetof(DisplayObject, _cacheBd), 0},
	{(uint16_t)offsetof(DisplayObject, _ct), 0},
};
const As3Class DisplayObject_class = {
	"DisplayObject", &EventDispatcher_class, (void *(*)(void))DisplayObject_new,
	.gvt = &DisplayObject_gvt,
	.gcRefs = DisplayObject_gcRefs,
	.gcRefCount = 17,
};

DisplayObject *DisplayObject_new(void)
{
	if (!DisplayObject_inited)
		DisplayObject_static_init();
	DisplayObject *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &DisplayObject_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	DisplayObject_ctor(self);
	return self;
}

DisplayObject *DisplayObject_get_mask(DisplayObject *self)
{
	AS3_SELF(self);
	return self->_mask;
	return NULL;
}

void DisplayObject_set_mask(DisplayObject *self, DisplayObject *value)
{
	AS3_SELF(self);
	if ((self->_mask != NULL) && (AS3_NN(DisplayObject *, self->_mask)->_maskOwner == self)) {
		AS3_STORE_WB(DisplayObject *, AS3_NN(DisplayObject *, self->_mask)->_maskOwner, NULL);
	}
	AS3_STORE_FIELD(DisplayObject *, self, self->_mask, value);
	if (value != NULL) {
		AS3_STORE_FIELD(DisplayObject *, AS3_NN(DisplayObject *, value), AS3_NN(DisplayObject *, value)->_maskOwner, self);
	}
}

/* a mask layer of a SWF's timeline (SwfClip, clipDepth): Flash never draws it, also in a frame where nothing */
/* lies in its range (it masks nothing then, and was drawn like any shape: GROW CUBE's black slab) */
void DisplayObject_setMaskLayer(DisplayObject *self)
{
	AS3_SELF(self);
	self->_maskLayer = true;
}

/* a mask layer of a SWF's timeline (SwfClip, clipDepth): Flash never draws it, also in a frame where nothing */
/* lies in its range (it masks nothing then, and was drawn like any shape: GROW CUBE's black slab) */
bool DisplayObject_isMaskObject(DisplayObject *self)
{
	AS3_SELF(self);
	return (self->_maskLayer || (((self->_maskOwner != NULL) && (AS3_NN(DisplayObject *, self->_maskOwner)->_mask == self))));
	return false;
}

Number DisplayObject_sigOf(DisplayObject *self, Number h)
{
	AS3_SELF(self);
	DisplayObject_sigBad = true;
	return h;
	return NAN;
}

/* (Numbers, not ints: int(x * 32) is a modulo of a double on the console, a fifth of a frame for 800 clips) */
Number DisplayObject_sigBase(DisplayObject *self, Number h)
{
	bool selfFilter = false;
	int32_t i = 0;
	AS3_SELF(self);
	selfFilter = (DisplayObject__ignoreSelfFilter == self);
	if ((((self->scrollRect != NULL) || ((((int64_t)(List_length(AS3_NN(As3List *, self->filters))) > (int64_t)0) && !selfFilter))) || ((!as3_streq(self->blendMode, "normal") && !as3_streq(self->blendMode, "layer")))) || (((self->_mask != NULL) && (AS3_NN(DisplayObject *, self->_mask)->_parent != self->_parent)))) {
		DisplayObject_sigBad = true;
		return h;
	}
	if (self->_mask != NULL) {
		/* a mask layer of the same parent (a timeline's clipDepth): what the mask looks like decides what shows */
		h = V_DisplayObject_sigOf(self->_mask, h);
		if (DisplayObject_sigBad) {
			return h;
		}
	}
	if (selfFilter) {
		h = ((((h * 0.97) + (self->scaleX * 37.1)) + (self->scaleY * 41.3)) + (self->_rotation * 0.57));
	} else {
		h = (((((((h * 0.97) + (self->x * 1.31)) + (self->y * 1.73)) + (self->scaleX * 37.1)) + (self->scaleY * 41.3)) + (self->_rotation * 0.57)) + (self->alpha * 53.9));
	}
	if (self->_skew) {
		h = (((((h * 0.97) + (self->_ma * 7.1)) + (self->_mb * 11.3)) + (self->_mc * 13.7)) + (self->_md * 17.9));
	}
	if (!selfFilter && (self->_ct != NULL)) {
		for (i = 0; i < 8; i++) {
			h = ((h * 0.97) + (any_to_num(List_get(self->_ct, i)) * ((3.1 + i))));
		}
	}
	return h;
	return NAN;
}

/* SwfClip: an object of the timeline that comes back; its placement sets its place, scale and rotation */
void DisplayObject_asNew(DisplayObject *self)
{
	AS3_SELF(self);
	self->alpha = 1;
	AS3_STORE_FIELD(As3List *, self, self->_ct, NULL);
	self->visible = true;
	AS3_STORE_FIELD(const char *, self, self->blendMode, "normal");
	AS3_STORE_FIELD(Rectangle *, self, self->scrollRect, NULL);
	self->cacheAsBitmap = false;
	DisplayObject_set_mask((DisplayObject *)self, NULL);
	if ((int64_t)(List_length(AS3_NN(As3List *, self->filters))) > (int64_t)0) {
		AS3_STORE_FIELD(As3List *, self, self->filters, List_new());
	}
	AS3_STORE_FIELD(BitmapData *, self, self->_clipBd, NULL);
	self->_clipMade = NAN;
	AS3_STORE_FIELD(BitmapData *, self, self->_filterBd, NULL);
	self->_filterKey = NAN;
}

void DisplayObject_ctor(DisplayObject *self)
{
	DisplayObjectContainer *s = NULL;
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
	DisplayObject__instances++;
	AS3_STORE_FIELD(const char *, self, self->name, AS3_CAT("instance", as3_num_str(DisplayObject__instances)));
	if (((DisplayObject_adoptingStage != NULL) && !(as3_is((void *)self, &Stage_class))) && (((DisplayObject_adoptingClass == NULL) || as3_is_value(any_obj(self), any_classref(DisplayObject_adoptingClass))))) {
		s = DisplayObject_adoptingStage;
		DisplayObject_adoptingStage = NULL;
		AS3_STORE_FIELD(const char *, self, self->name, "root1");
		DisplayObjectContainer_adoptDocument((DisplayObjectContainer *)s, self);
	}
}

LoaderInfo *DisplayObject_get_loaderInfo(DisplayObject *self)
{
	AS3_SELF(self);
	if (self->loadedBy != NULL) {
		return self->loadedBy;
	}
	if (DisplayObject__swfInfo == NULL) {
		DisplayObject__swfInfo = LoaderInfo_new();
	}
	return DisplayObject__swfInfo;
	return NULL;
}

bool DisplayObject_isBroadcast(const char *type)
{
	return (((((as3_streq(type, "enterFrame") || as3_streq(type, "exitFrame")) || as3_streq(type, "frameConstructed")) || as3_streq(type, "render")) || as3_streq(type, "activate")) || as3_streq(type, "deactivate"));
	return false;
}

void DisplayObject_addEventListener(DisplayObject *self, const char *type, Any listener, bool useCapture, int32_t priority, bool useWeakReference)
{
	AS3_SELF(self);
	SUPER(EventDispatcher_addEventListener((EventDispatcher *)self, type, listener, useCapture, priority, useWeakReference));
	if (!(DisplayObject_isBroadcast(type))) {
		return;
	}
	DisplayObject_updateBroadcast((DisplayObject *)self, type);
}

void DisplayObject_removeEventListener(DisplayObject *self, const char *type, Any listener, bool useCapture)
{
	AS3_SELF(self);
	SUPER(EventDispatcher_removeEventListener((EventDispatcher *)self, type, listener, useCapture));
	if (!(DisplayObject_isBroadcast(type))) {
		return;
	}
	DisplayObject_updateBroadcast((DisplayObject *)self, type);
}

/* the strong list holds objects with at least one strong listener; the weak Dictionary those with only weak ones */
void DisplayObject_updateBroadcast(DisplayObject *self, const char *type)
{
	As3List *list = NULL;
	As3Dict *weak = NULL;
	int32_t at = 0;
	AS3_SELF(self);
	list = ((As3List *)any_to_obj(dyn_index_in(&DisplayObject_class, DisplayObject__broadcast, any_str(type))));
	if (list == NULL) {
		list = List_new();
		dyn_index_set_in(&DisplayObject_class, DisplayObject__broadcast, any_str(type), any_obj(list));
	}
	weak = ((As3Dict *)any_to_obj(dyn_index_in(&DisplayObject_class, DisplayObject__broadcastWeak, any_str(type))));
	at = List_indexOf(AS3_NN(As3List *, list), any_obj(self));
	if (EventDispatcher_hasStrongListener((EventDispatcher *)self, type)) {
		if (at < 0) {
			List_push(AS3_NN(As3List *, list), any_obj(self));
		}
		if (weak != NULL) {
			dyn_delete(any_obj(weak), any_obj(self));
		}
	} else if (EventDispatcher_hasEventListener((EventDispatcher *)self, type)) {
		if (at >= 0) {
			List_spliceDrop(AS3_NN(As3List *, list), at, 1, NULL);
		}
		if (weak == NULL) {
			weak = Dict_newWeak(true);
			dyn_index_set_in(&DisplayObject_class, DisplayObject__broadcastWeak, any_str(type), any_obj(weak));
		}
		Dict_set(weak, any_obj(self), any_bool(true));
	} else {
		if (at >= 0) {
			List_spliceDrop(AS3_NN(As3List *, list), at, 1, NULL);
		}
		if (weak != NULL) {
			dyn_delete(any_obj(weak), any_obj(self));
		}
	}
}

/* a new event of this type to every object that listens for it (a snapshot of the list) */
void DisplayObject_broadcast(const char *type)
{
	As3List *list = NULL;
	As3List *now = NULL;
	As3Dict *weak = NULL;
	Any o = ANY_UNDEF;
	int32_t i = 0;
	uint32_t _i1;
	As3List *_l1;
	list = ((As3List *)any_to_obj(dyn_index_in(&DisplayObject_class, DisplayObject__broadcast, any_str(type))));
	if (list == NULL) {
		return;
	}
	now = List_slice(AS3_NN(As3List *, list), 0, 16777215);
	weak = ((As3Dict *)any_to_obj(dyn_index_in(&DisplayObject_class, DisplayObject__broadcastWeak, any_str(type))));
	if (weak != NULL) {
		for (_l1 = any_keys(any_obj(weak)), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
			o = List_get(_l1, _i1);
			List_push(AS3_NN(As3List *, now), o);
		}
	}
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, now))); i++) {
		if (EventDispatcher_hasEventListener((EventDispatcher *)(AS3_AS(any_to_inst(List_get(now, i)), DisplayObject)), type)) {
			EventDispatcher_dispatchEvent((EventDispatcher *)(AS3_AS(any_to_inst(List_get(now, i)), DisplayObject)), Event_new(type, false, false));
		}
	}
}

Number DisplayObject_get_mouseX(DisplayObject *self)
{
	AS3_SELF(self);
	return (DisplayObject_globalToLocal((DisplayObject *)self, Point_alloc(DisplayObject_pointerX, DisplayObject_pointerY)))->x;
	return NAN;
}

Number DisplayObject_get_mouseY(DisplayObject *self)
{
	AS3_SELF(self);
	return (DisplayObject_globalToLocal((DisplayObject *)self, Point_alloc(DisplayObject_pointerX, DisplayObject_pointerY)))->y;
	return NAN;
}

const char *DisplayObject_drawBlend(DisplayObject *self)
{
	AS3_SELF(self);
	return ((!as3_streq(self->blendMode, "normal") || (DisplayObject_blendFromAbove == NULL)) ? self->blendMode : DisplayObject_blendFromAbove);
	return NULL;
}

/* ADAPTATION: a Shader as the blend mode (Pixel Bender) is not run on the console and there is */
/* no blendShader getter: the value is dropped; it draws as BlendMode.NORMAL. */
void DisplayObject_set_blendShader(DisplayObject *self, Shader *value)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(const char *, self, self->blendMode, "shader");
}

DisplayObjectContainer *DisplayObject_get_parent(DisplayObject *self)
{
	AS3_SELF(self);
	return self->_parent;
	return NULL;
}

EventDispatcher *DisplayObject_eventParent(DisplayObject *self)
{
	AS3_SELF(self);
	return (EventDispatcher *)self->_parent;
	return NULL;
}

Stage *DisplayObject_get_stage(DisplayObject *self)
{
	DisplayObject *o = NULL;
	AS3_SELF(self);
	o = self;
	while (AS3_NN(DisplayObject *, o)->_parent != NULL) {
		o = (DisplayObject *)AS3_NN(DisplayObject *, o)->_parent;
	}
	return AS3_AS((void *)o, Stage);
	return NULL;
}

DisplayObject *DisplayObject_get_root(DisplayObject *self)
{
	DisplayObject *o = NULL;
	AS3_SELF(self);
	if (as3_is((void *)self, &Stage_class)) {
		return self;
	}
	o = self;
	while ((AS3_NN(DisplayObject *, o)->_parent != NULL) && !(as3_is((void *)AS3_NN(DisplayObject *, o)->_parent, &Stage_class))) {
		o = (DisplayObject *)AS3_NN(DisplayObject *, o)->_parent;
	}
	return ((AS3_NN(DisplayObject *, o)->_parent != NULL) ? o : NULL);
	return NULL;
}

Number DisplayObject_get_rotation(DisplayObject *self)
{
	AS3_SELF(self);
	return self->_rotation;
	return NAN;
}

void DisplayObject_set_rotation(DisplayObject *self, Number value)
{
	Number r = NAN;
	AS3_SELF(self);
	self->_skew = false;
	value = as3_mod(value, 360);
	if (value > 180) {
		value -= 360;
	} else if (value < (-180)) {
		value += 360;
	}
	self->_rotation = value;
	if (value == 0) {
		self->_rotCos = 1;
		self->_rotSin = 0;
	} else {
		r = ((Number)(value * Math_PI) / 180);
		self->_rotCos = cos(r);
		self->_rotSin = sin(r);
	}
}

void DisplayObject_clearSkew(DisplayObject *self)
{
	AS3_SELF(self);
	self->_skew = false;
}

void DisplayObject_setMatrix2x2(DisplayObject *self, Number a, Number b, Number c, Number d)
{
	Number sy = NAN;
	AS3_SELF(self);
	sy = Math_sqrt(((c * c) + (d * d)));
	if (((a * d) - (b * c)) < 0) {
		sy = (-sy);
	}
	self->scaleX = Math_sqrt(((a * a) + (b * b)));
	self->scaleY = sy;
	DisplayObject_set_rotation((DisplayObject *)self, ((Number)(Math_atan2(b, a) * 180) / Math_PI));
	if (Math_abs(((a * c) + (b * d))) > 1e-4) {
		self->_skew = true;
		self->_ma = a;
		self->_mb = b;
		self->_mc = c;
		self->_md = d;
	}
}

/* the transform from this object's space to its parent's (its 2x2 part: localNow) */
As3List *DisplayObject_localMatrix(DisplayObject *self)
{
	AS3_SELF(self);
	DisplayObject_localNow((DisplayObject *)self);
	return LIST(any_num(DisplayObject_lA), any_num(DisplayObject_lB), any_num(DisplayObject_lC), any_num(DisplayObject_lD), any_num(self->x), any_num(self->y));
	return NULL;
}

/* concatMatrix(localMatrix(), m) in one Array, the same arithmetic; m itself when this object adds */
/* nothing (at 0, 0, unscaled, unrotated). Drawing made two Arrays a child a frame (Snailiad: 166 000, */
/* 100 000 of them the identity, audit 2026-11-26). The render matrices are never written to after */
/* they are made, so one may be shared. */
As3List *DisplayObject_matrixIn(DisplayObject *self, As3List *m)
{
	Number sx = NAN;
	Number sy = NAN;
	As3List *_t1;
	AS3_SELF(self);
	if (!self->_skew && (self->_rotation == 0)) {
		if ((((self->scaleX == 1) && (self->scaleY == 1)) && (self->x == 0)) && (self->y == 0)) {
			return m;
		}
		sx = self->scaleX;
		sy = self->scaleY;
		return LIST(any_num(((sx * any_to_num(List_get(m, 0))) + (0 * any_to_num(List_get(m, 2))))), any_num(((sx * any_to_num(List_get(m, 1))) + (0 * any_to_num(List_get(m, 3))))), any_num(((0 * any_to_num(List_get(m, 0))) + (sy * any_to_num(List_get(m, 2))))), any_num(((0 * any_to_num(List_get(m, 1))) + (sy * any_to_num(List_get(m, 3))))), any_add(any_num(((self->x * any_to_num(List_get(m, 0))) + (self->y * any_to_num(List_get(m, 2))))), List_get(m, 4)), any_add(any_num(((self->x * any_to_num(List_get(m, 1))) + (self->y * any_to_num(List_get(m, 3))))), List_get(m, 5)));
	}
	return (_t1 = DisplayObject_localMatrix((DisplayObject *)self), DisplayObject_concatMatrix(_t1, m));
	return NULL;
}

Matrix *DisplayObject_renderScratchM(int32_t d)
{
	Matrix *a = NULL;
	a = ((Matrix *)any_to_obj((((int64_t)d < (int64_t)(List_length(AS3_NN(As3List *, DisplayObject__rMPool)))) ? List_get(DisplayObject__rMPool, d) : any_obj(NULL))));
	if (a == NULL) {
		a = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix));
		List_set(DisplayObject__rMPool, d, any_raw(a));
	}
	return a;
	return NULL;
}

ColorTransform *DisplayObject_renderScratchCT(int32_t d)
{
	ColorTransform *a = NULL;
	a = ((ColorTransform *)any_to_obj((((int64_t)d < (int64_t)(List_length(AS3_NN(As3List *, DisplayObject__rCTPool)))) ? List_get(DisplayObject__rCTPool, d) : any_obj(NULL))));
	if (a == NULL) {
		a = as3_copy((ColorTransform[]){{1, 1, 1, 1, 0, 0, 0, 0}}, sizeof(ColorTransform));
		List_set(DisplayObject__rCTPool, d, any_raw(a));
	}
	return a;
	return NULL;
}

As3List *DisplayObject_matrixToArr(Matrix *m, As3List *dst)
{
	List_set(dst, 0, any_num(m->a));
	List_set(dst, 1, any_num(m->b));
	List_set(dst, 2, any_num(m->c));
	List_set(dst, 3, any_num(m->d));
	List_set(dst, 4, any_num(m->tx));
	List_set(dst, 5, any_num(m->ty));
	return dst;
	return NULL;
}

As3List *DisplayObject_ctToArr(ColorTransform *ct, As3List *dst)
{
	if (ct == NULL) {
		return DisplayObject_IDENTITY_CT;
	}
	List_set(dst, 0, any_num(ct->redMultiplier));
	List_set(dst, 1, any_num(ct->greenMultiplier));
	List_set(dst, 2, any_num(ct->blueMultiplier));
	List_set(dst, 3, any_num(ct->alphaMultiplier));
	List_set(dst, 4, any_num(ct->redOffset));
	List_set(dst, 5, any_num(ct->greenOffset));
	List_set(dst, 6, any_num(ct->blueOffset));
	List_set(dst, 7, any_num(ct->alphaOffset));
	return dst;
	return NULL;
}

void DisplayObject_renderRoot(DisplayObject *self, BitmapData *target, Number s, Number ox, Number oy)
{
	AS3_SELF(self);
	DisplayObject__rootMx->a = s;
	DisplayObject__rootMx->b = 0;
	DisplayObject__rootMx->c = 0;
	DisplayObject__rootMx->d = s;
	DisplayObject__rootMx->tx = ox;
	DisplayObject__rootMx->ty = oy;
	V_DisplayObject_renderTree(self, target, DisplayObject__rootMx, NULL);
}

Matrix *DisplayObject_matrixInTo(DisplayObject *self, Matrix *m, Matrix *dst)
{
	Number sx = NAN;
	Number sy = NAN;
	Number la = NAN;
	Number lb = NAN;
	Number lc = NAN;
	Number ld = NAN;
	AS3_SELF(self);
	if (!self->_skew && (self->_rotation == 0)) {
		if ((((self->scaleX == 1) && (self->scaleY == 1)) && (self->x == 0)) && (self->y == 0)) {
			return m;
		}
		sx = self->scaleX;
		sy = self->scaleY;
		dst->a = (sx * m->a);
		dst->b = (sx * m->b);
		dst->c = (sy * m->c);
		dst->d = (sy * m->d);
		dst->tx = (((self->x * m->a) + (self->y * m->c)) + m->tx);
		dst->ty = (((self->x * m->b) + (self->y * m->d)) + m->ty);
		return dst;
	}
	DisplayObject_localNow((DisplayObject *)self);
	la = DisplayObject_lA;
	lb = DisplayObject_lB;
	lc = DisplayObject_lC;
	ld = DisplayObject_lD;
	dst->a = ((la * m->a) + (lb * m->c));
	dst->b = ((la * m->b) + (lb * m->d));
	dst->c = ((lc * m->a) + (ld * m->c));
	dst->d = ((lc * m->b) + (ld * m->d));
	dst->tx = (((self->x * m->a) + (self->y * m->c)) + m->tx);
	dst->ty = (((self->x * m->b) + (self->y * m->d)) + m->ty);
	return dst;
	return NULL;
}

/* first m1, then m2 */
As3List *DisplayObject_concatMatrix(As3List *m1, As3List *m2)
{
	return LIST(any_num(((any_to_num(List_get(m1, 0)) * any_to_num(List_get(m2, 0))) + (any_to_num(List_get(m1, 1)) * any_to_num(List_get(m2, 2))))), any_num(((any_to_num(List_get(m1, 0)) * any_to_num(List_get(m2, 1))) + (any_to_num(List_get(m1, 1)) * any_to_num(List_get(m2, 3))))), any_num(((any_to_num(List_get(m1, 2)) * any_to_num(List_get(m2, 0))) + (any_to_num(List_get(m1, 3)) * any_to_num(List_get(m2, 2))))), any_num(((any_to_num(List_get(m1, 2)) * any_to_num(List_get(m2, 1))) + (any_to_num(List_get(m1, 3)) * any_to_num(List_get(m2, 3))))), any_add(any_num(((any_to_num(List_get(m1, 4)) * any_to_num(List_get(m2, 0))) + (any_to_num(List_get(m1, 5)) * any_to_num(List_get(m2, 2))))), List_get(m2, 4)), any_add(any_num(((any_to_num(List_get(m1, 4)) * any_to_num(List_get(m2, 1))) + (any_to_num(List_get(m1, 5)) * any_to_num(List_get(m2, 3))))), List_get(m2, 5)));
	return NULL;
}

As3List *DisplayObject_invertMatrix(As3List *m)
{
	DisplayObject_invertInto(any_to_num(List_get(m, 0)), any_to_num(List_get(m, 1)), any_to_num(List_get(m, 2)), any_to_num(List_get(m, 3)), any_to_num(List_get(m, 4)), any_to_num(List_get(m, 5)));
	return LIST(any_num(DisplayObject_iA), any_num(DisplayObject_iB), any_num(DisplayObject_iC), any_num(DisplayObject_iD), any_num(DisplayObject_iX), any_num(DisplayObject_iY));
	return NULL;
}

/* the inverse of (a, b, c, d, tx, ty) into iA..iY; a matrix with no inverse (det 0): 0, 0, 0, 0, -tx, -ty */
void DisplayObject_invertInto(Number a, Number b, Number c, Number d, Number tx, Number ty)
{
	Number det = NAN;
	Number na = NAN;
	Number nb = NAN;
	Number nc = NAN;
	Number nd = NAN;
	det = ((a * d) - (b * c));
	if (det == 0) {
		DisplayObject_iA = 0, DisplayObject_iB = 0, DisplayObject_iC = 0, DisplayObject_iD = 0, DisplayObject_iX = (-tx), DisplayObject_iY = (-ty);
		return;
	}
	na = ((Number)d / det);
	nb = ((Number)(-b) / det);
	nc = ((Number)(-c) / det);
	nd = ((Number)a / det);
	DisplayObject_iA = na, DisplayObject_iB = nb, DisplayObject_iC = nc, DisplayObject_iD = nd;
	DisplayObject_iX = (-(((na * tx) + (nc * ty))));
	DisplayObject_iY = (-(((nb * tx) + (nd * ty))));
}

/* this object's space to the space of the top of its tree (the stage when on it) */
As3List *DisplayObject_concatenatedMatrix(DisplayObject *self)
{
	AS3_SELF(self);
	DisplayObject_concatenatedNow((DisplayObject *)self);
	return LIST(any_num(DisplayObject_cA), any_num(DisplayObject_cB), any_num(DisplayObject_cC), any_num(DisplayObject_cD), any_num(DisplayObject_cX), any_num(DisplayObject_cY));
	return NULL;
}

/* concatenatedMatrix() as six numbers in cA..cY, without Arrays (Flixel reads mouseX / mouseY every */
/* frame: globalToLocal); the arithmetic of localMatrix and concatMatrix, in the same order */
/* the 2x2 part of this object's own matrix (scale, rotation or a skew matrix), the one place it is */
/* worked out: localMatrix, matrixInTo, the bounds and concatenatedNow read it (audit DR1). Read lA..lD */
/* before the next call that may run localNow again. */
void DisplayObject_localNow(DisplayObject *self)
{
	AS3_SELF(self);
	if (self->_skew) {
		DisplayObject_lA = self->_ma, DisplayObject_lB = self->_mb, DisplayObject_lC = self->_mc, DisplayObject_lD = self->_md;
		return;
	}
	if (self->_rotation == 0) {
		DisplayObject_lA = self->scaleX, DisplayObject_lB = 0, DisplayObject_lC = 0, DisplayObject_lD = self->scaleY;
		return;
	}
	DisplayObject_lA = (self->_rotCos * self->scaleX), DisplayObject_lB = (self->_rotSin * self->scaleX), DisplayObject_lC = ((-self->_rotSin) * self->scaleY), DisplayObject_lD = (self->_rotCos * self->scaleY);
}

void DisplayObject_concatenatedNow(DisplayObject *self)
{
	Number a = NAN;
	Number b = NAN;
	Number c = NAN;
	Number d = NAN;
	Number tx = NAN;
	Number ty = NAN;
	DisplayObject *p = NULL;
	Number na = NAN;
	Number nb = NAN;
	Number nc = NAN;
	Number nd = NAN;
	Number nx = NAN;
	Number ny = NAN;
	AS3_SELF(self);
	DisplayObject_localNow((DisplayObject *)self);
	a = DisplayObject_lA;
	b = DisplayObject_lB;
	c = DisplayObject_lC;
	d = DisplayObject_lD;
	tx = self->x;
	ty = self->y;
	for (p = (DisplayObject *)self->_parent; p != NULL; p = (DisplayObject *)AS3_NN(DisplayObject *, p)->_parent) {
		DisplayObject_localNow((DisplayObject *)p);
		na = ((a * DisplayObject_lA) + (b * DisplayObject_lC));
		nb = ((a * DisplayObject_lB) + (b * DisplayObject_lD));
		nc = ((c * DisplayObject_lA) + (d * DisplayObject_lC));
		nd = ((c * DisplayObject_lB) + (d * DisplayObject_lD));
		nx = (((tx * DisplayObject_lA) + (ty * DisplayObject_lC)) + AS3_NN(DisplayObject *, p)->x);
		ny = (((tx * DisplayObject_lB) + (ty * DisplayObject_lD)) + AS3_NN(DisplayObject *, p)->y);
		a = na, b = nb, c = nc, d = nd, tx = nx, ty = ny;
	}
	DisplayObject_cA = a, DisplayObject_cB = b, DisplayObject_cC = c, DisplayObject_cD = d, DisplayObject_cX = tx, DisplayObject_cY = ty;
}

Point *DisplayObject_localToGlobal(DisplayObject *self, Point *point)
{
	AS3_SELF(self);
	DisplayObject_concatenatedNow((DisplayObject *)self);
	return Point_alloc((((DisplayObject_cA * point->x) + (DisplayObject_cC * point->y)) + DisplayObject_cX), (((DisplayObject_cB * point->x) + (DisplayObject_cD * point->y)) + DisplayObject_cY));
	return NULL;
}

Point *DisplayObject_globalToLocal(DisplayObject *self, Point *point)
{
	AS3_SELF(self);
	DisplayObject_concatenatedNow((DisplayObject *)self);
	DisplayObject_invertInto(DisplayObject_cA, DisplayObject_cB, DisplayObject_cC, DisplayObject_cD, DisplayObject_cX, DisplayObject_cY);
	return Point_alloc((((DisplayObject_iA * point->x) + (DisplayObject_iC * point->y)) + DisplayObject_iX), (((DisplayObject_iB * point->x) + (DisplayObject_iD * point->y)) + DisplayObject_iY));
	return NULL;
}

/* the object's own content in its own space: [left, top, right, bottom], or null when it has */
/* none (Bitmap: its picture; a container: nothing of its own) */
As3List *DisplayObject_contentRect(DisplayObject *self)
{
	AS3_SELF(self);
	return NULL;
	return NULL;
}

/* the content's own rectangle in its own space into boxL..boxB; false: it has none */
bool DisplayObject_contentBox(DisplayObject *self)
{
	As3List *r = NULL;
	AS3_SELF(self);
	r = V_DisplayObject_contentRect(self);
	if (r == NULL) {
		return false;
	}
	DisplayObject_boxL = any_to_num(List_get(r, 0));
	DisplayObject_boxT = any_to_num(List_get(r, 1));
	DisplayObject_boxR = any_to_num(List_get(r, 2));
	DisplayObject_boxB = any_to_num(List_get(r, 3));
	return true;
	return false;
}

void DisplayObject_accPoint(Number px, Number py)
{
	if (!DisplayObject_accAny) {
		DisplayObject_accL = px;
		DisplayObject_accT = py;
		DisplayObject_accR = px;
		DisplayObject_accB = py;
		DisplayObject_accAny = true;
	} else {
		DisplayObject_accL = Math_min(DisplayObject_accL, px);
		DisplayObject_accT = Math_min(DisplayObject_accT, py);
		DisplayObject_accR = Math_max(DisplayObject_accR, px);
		DisplayObject_accB = Math_max(DisplayObject_accB, py);
	}
}

/* the object's own content (no children) through (a, b, c, d, tx, ty), added to the bounds */
void DisplayObject_addContentBounds(DisplayObject *self, Number a, Number b, Number c, Number d, Number tx, Number ty)
{
	Number l = NAN;
	Number t = NAN;
	Number r = NAN;
	Number bo = NAN;
	AS3_SELF(self);
	if (!(V_DisplayObject_contentBox(self))) {
		return;
	}
	l = DisplayObject_boxL;
	t = DisplayObject_boxT;
	r = DisplayObject_boxR;
	bo = DisplayObject_boxB;
	DisplayObject_accPoint((((a * l) + (c * t)) + tx), (((b * l) + (d * t)) + ty));
	DisplayObject_accPoint((((a * r) + (c * t)) + tx), (((b * r) + (d * t)) + ty));
	DisplayObject_accPoint((((a * l) + (c * bo)) + tx), (((b * l) + (d * bo)) + ty));
	DisplayObject_accPoint((((a * r) + (c * bo)) + tx), (((b * r) + (d * bo)) + ty));
}

/* the content and every child through (a, b, c, d, tx, ty) (DisplayObjectContainer adds the children) */
void DisplayObject_addBounds(DisplayObject *self, Number a, Number b, Number c, Number d, Number tx, Number ty)
{
	AS3_SELF(self);
	DisplayObject_addContentBounds((DisplayObject *)self, a, b, c, d, tx, ty);
}

/* through this object's own matrix (localMatrix), then (a, b, c, d, tx, ty): concatMatrix(localMatrix(), m) */
void DisplayObject_addBoundsAsChild(DisplayObject *self, Number a, Number b, Number c, Number d, Number tx, Number ty)
{
	Number la = NAN;
	Number lb = NAN;
	Number lc = NAN;
	Number ld = NAN;
	AS3_SELF(self);
	DisplayObject_localNow((DisplayObject *)self);
	la = DisplayObject_lA;
	lb = DisplayObject_lB;
	lc = DisplayObject_lC;
	ld = DisplayObject_lD;
	V_DisplayObject_addBounds(self, ((la * a) + (lb * c)), ((la * b) + (lb * d)), ((lc * a) + (ld * c)), ((lc * b) + (ld * d)), (((self->x * a) + (self->y * c)) + tx), (((self->x * b) + (self->y * d)) + ty));
}

/* the bounds through this object's own matrix only (width, height) */
void DisplayObject_addBoundsLocal(DisplayObject *self)
{
	Number la = NAN;
	Number lb = NAN;
	Number lc = NAN;
	Number ld = NAN;
	AS3_SELF(self);
	DisplayObject_localNow((DisplayObject *)self);
	la = DisplayObject_lA;
	lb = DisplayObject_lB;
	lc = DisplayObject_lC;
	ld = DisplayObject_lD;
	V_DisplayObject_addBounds(self, la, lb, lc, ld, self->x, self->y);
}

/* one measure: what was being added up around it is kept (a contentRect may measure another object) */
bool DisplayObject_boundsMeasure(DisplayObject *self, int32_t how, Number a, Number b, Number c, Number d, Number tx, Number ty)
{
	Number sL = NAN;
	Number sT = NAN;
	Number sR = NAN;
	Number sB = NAN;
	bool sAny = false;
	bool any = false;
	AS3_SELF(self);
	sL = DisplayObject_accL;
	sT = DisplayObject_accT;
	sR = DisplayObject_accR;
	sB = DisplayObject_accB;
	sAny = DisplayObject_accAny;
	DisplayObject_accAny = false;
	if (how == 0) {
		V_DisplayObject_addBounds(self, a, b, c, d, tx, ty);
	} else if (how == 1) {
		DisplayObject_addContentBounds((DisplayObject *)self, a, b, c, d, tx, ty);
	} else {
		DisplayObject_addBoundsLocal((DisplayObject *)self);
	}
	any = DisplayObject_accAny;
	DisplayObject_measL = DisplayObject_accL, DisplayObject_measT = DisplayObject_accT, DisplayObject_measR = DisplayObject_accR, DisplayObject_measB = DisplayObject_accB;
	DisplayObject_accL = sL, DisplayObject_accT = sT, DisplayObject_accR = sR, DisplayObject_accB = sB, DisplayObject_accAny = sAny;
	return any;
	return false;
}

/* the bounds of the content and of every child, through m: [left, top, right, bottom] or null */
As3List *DisplayObject_boundsThrough(DisplayObject *self, As3List *m)
{
	AS3_SELF(self);
	if (!(DisplayObject_boundsMeasure((DisplayObject *)self, 0, any_to_num(List_get(m, 0)), any_to_num(List_get(m, 1)), any_to_num(List_get(m, 2)), any_to_num(List_get(m, 3)), any_to_num(List_get(m, 4)), any_to_num(List_get(m, 5))))) {
		return NULL;
	}
	return LIST(any_num(DisplayObject_measL), any_num(DisplayObject_measT), any_num(DisplayObject_measR), any_num(DisplayObject_measB));
	return NULL;
}

/* the bounds of the object's own content only (no children), through m */
As3List *DisplayObject_contentBoundsThrough(DisplayObject *self, As3List *m)
{
	AS3_SELF(self);
	if (!(DisplayObject_boundsMeasure((DisplayObject *)self, 1, any_to_num(List_get(m, 0)), any_to_num(List_get(m, 1)), any_to_num(List_get(m, 2)), any_to_num(List_get(m, 3)), any_to_num(List_get(m, 4)), any_to_num(List_get(m, 5))))) {
		return NULL;
	}
	return LIST(any_num(DisplayObject_measL), any_num(DisplayObject_measT), any_num(DisplayObject_measR), any_num(DisplayObject_measB));
	return NULL;
}

As3List *DisplayObject_unionBounds(As3List *a, As3List *b)
{
	Any _t1;
	Any _t2;
	Any _t3;
	if (a == NULL) {
		return b;
	}
	if (b == NULL) {
		return a;
	}
	return (_t1 = any_num(Math_min(any_to_num(List_get(a, 0)), any_to_num(List_get(b, 0)))), _t2 = any_num(Math_min(any_to_num(List_get(a, 1)), any_to_num(List_get(b, 1)))), _t3 = any_num(Math_max(any_to_num(List_get(a, 2)), any_to_num(List_get(b, 2)))), LIST(_t1, _t2, _t3, any_num(Math_max(any_to_num(List_get(a, 3)), any_to_num(List_get(b, 3))))));
	return NULL;
}

Rectangle *DisplayObject_getBounds(DisplayObject *self, DisplayObject *targetCoordinateSpace)
{
	bool ok = false;
	Number a = NAN;
	Number b = NAN;
	Number c = NAN;
	Number d = NAN;
	Number tx = NAN;
	Number ty = NAN;
	Number ia = NAN;
	Number ib = NAN;
	Number ic = NAN;
	Number id = NAN;
	Number itx = NAN;
	Number ity = NAN;
	AS3_SELF(self);
	/* null is the object's own space, as itself (Ruffle: the object when the argument is not one). It was */
	/* the stage's space (code scan KS-66) */
	if ((targetCoordinateSpace == NULL) || (targetCoordinateSpace == self)) {
		ok = DisplayObject_boundsMeasure((DisplayObject *)self, 0, 1, 0, 0, 1, 0, 0);
	} else {
		DisplayObject_concatenatedNow((DisplayObject *)self);
		a = DisplayObject_cA;
		b = DisplayObject_cB;
		c = DisplayObject_cC;
		d = DisplayObject_cD;
		tx = DisplayObject_cX;
		ty = DisplayObject_cY;
		DisplayObject_concatenatedNow((DisplayObject *)targetCoordinateSpace);
		DisplayObject_invertInto(DisplayObject_cA, DisplayObject_cB, DisplayObject_cC, DisplayObject_cD, DisplayObject_cX, DisplayObject_cY);
		ia = DisplayObject_iA;
		ib = DisplayObject_iB;
		ic = DisplayObject_iC;
		id = DisplayObject_iD;
		itx = DisplayObject_iX;
		ity = DisplayObject_iY;
		ok = DisplayObject_boundsMeasure((DisplayObject *)self, 0, ((a * ia) + (b * ic)), ((a * ib) + (b * id)), ((c * ia) + (d * ic)), ((c * ib) + (d * id)), (((tx * ia) + (ty * ic)) + itx), (((tx * ib) + (ty * id)) + ity));
	}
	if (!ok) {
		return Rectangle_alloc(0, 0, 0, 0);
	}
	return Rectangle_alloc(DisplayObject_measL, DisplayObject_measT, (DisplayObject_measR - DisplayObject_measL), (DisplayObject_measB - DisplayObject_measT));
	return NULL;
}

Rectangle *DisplayObject_getRect(DisplayObject *self, DisplayObject *targetCoordinateSpace)
{
	AS3_SELF(self);
	return DisplayObject_getBounds((DisplayObject *)self, targetCoordinateSpace);
	return NULL;
}

Number DisplayObject_get_width(DisplayObject *self)
{
	AS3_SELF(self);
	return (DisplayObject_boundsMeasure((DisplayObject *)self, 2, 0, 0, 0, 0, 0, 0) ? (DisplayObject_measR - DisplayObject_measL) : 0);
	return NAN;
}

void DisplayObject_set_width(DisplayObject *self, Number value)
{
	Number w = NAN;
	AS3_SELF(self);
	w = V_DisplayObject_get_width(self);
	if ((w != 0) && (self->scaleX != 0)) {
		self->scaleX = ((Number)value / (((Number)w / self->scaleX)));
	} else if (((((self->scaleX == 0) && !self->_skew) && (self->_rotation == 0)) && DisplayObject_boundsMeasure((DisplayObject *)self, 0, 1, 0, 0, 1, 0, 0)) && (DisplayObject_measR != DisplayObject_measL)) {
		/* scaleX 0: the width comes from the unscaled bounds, as in Flash (Ruffle comparison RF-24); it did nothing */
		self->scaleX = ((Number)value / ((DisplayObject_measR - DisplayObject_measL)));
	}
}

Number DisplayObject_get_height(DisplayObject *self)
{
	AS3_SELF(self);
	return (DisplayObject_boundsMeasure((DisplayObject *)self, 2, 0, 0, 0, 0, 0, 0) ? (DisplayObject_measB - DisplayObject_measT) : 0);
	return NAN;
}

void DisplayObject_set_height(DisplayObject *self, Number value)
{
	Number h = NAN;
	AS3_SELF(self);
	h = V_DisplayObject_get_height(self);
	if ((h != 0) && (self->scaleY != 0)) {
		self->scaleY = ((Number)value / (((Number)h / self->scaleY)));
	} else if (((((self->scaleY == 0) && !self->_skew) && (self->_rotation == 0)) && DisplayObject_boundsMeasure((DisplayObject *)self, 0, 1, 0, 0, 1, 0, 0)) && (DisplayObject_measB != DisplayObject_measT)) {
		/* scaleY 0: the height comes from the unscaled bounds, as in Flash (Ruffle comparison RF-24); it did nothing */
		self->scaleY = ((Number)value / ((DisplayObject_measB - DisplayObject_measT)));
	}
}

/* Transform stage coordinates into this object's local space without heap allocation. */
/* Returns false when any ancestor is collapsed (zero scale or singular matrix). */
bool DisplayObject_stageToLocalXY(DisplayObject *self, Number sx, Number sy)
{
	Number ax = NAN;
	Number ay = NAN;
	Number tx = NAN;
	Number ty = NAN;
	Number ma = NAN;
	Number mb = NAN;
	Number mc = NAN;
	Number md = NAN;
	Number mtx = NAN;
	Number mty = NAN;
	bool rotated = false;
	DisplayObject *p = NULL;
	Number na = NAN;
	Number nb = NAN;
	Number nc = NAN;
	Number nd = NAN;
	Number nx = NAN;
	Number ny = NAN;
	Number rna = NAN;
	Number rnb = NAN;
	Number rnc = NAN;
	Number rnd = NAN;
	Number rnx = NAN;
	Number rny = NAN;
	Number det = NAN;
	Number dx = NAN;
	Number dy = NAN;
	AS3_SELF(self);
	ax = 1;
	ay = 1;
	tx = 0;
	ty = 0;
	ma = 1;
	mb = 0;
	mc = 0;
	md = 1;
	mtx = 0;
	mty = 0;
	rotated = false;
	for (p = self; p != NULL; p = (DisplayObject *)AS3_NN(DisplayObject *, p)->_parent) {
		if (AS3_NN(DisplayObject *, p)->_skew) {
			if (((AS3_NN(DisplayObject *, p)->_ma * AS3_NN(DisplayObject *, p)->_md) - (AS3_NN(DisplayObject *, p)->_mb * AS3_NN(DisplayObject *, p)->_mc)) == 0) {
				return false;
			}
			if (!rotated) {
				ma = ax;
				mb = 0;
				mc = 0;
				md = ay;
				mtx = tx;
				mty = ty;
				rotated = true;
			}
			na = ((ma * AS3_NN(DisplayObject *, p)->_ma) + (mb * AS3_NN(DisplayObject *, p)->_mc));
			nb = ((ma * AS3_NN(DisplayObject *, p)->_mb) + (mb * AS3_NN(DisplayObject *, p)->_md));
			nc = ((mc * AS3_NN(DisplayObject *, p)->_ma) + (md * AS3_NN(DisplayObject *, p)->_mc));
			nd = ((mc * AS3_NN(DisplayObject *, p)->_mb) + (md * AS3_NN(DisplayObject *, p)->_md));
			nx = (((mtx * AS3_NN(DisplayObject *, p)->_ma) + (mty * AS3_NN(DisplayObject *, p)->_mc)) + AS3_NN(DisplayObject *, p)->x);
			ny = (((mtx * AS3_NN(DisplayObject *, p)->_mb) + (mty * AS3_NN(DisplayObject *, p)->_md)) + AS3_NN(DisplayObject *, p)->y);
			ma = na;
			mb = nb;
			mc = nc;
			md = nd;
			mtx = nx;
			mty = ny;
		} else {
			if ((AS3_NN(DisplayObject *, p)->scaleX == 0) || (AS3_NN(DisplayObject *, p)->scaleY == 0)) {
				return false;
			}
			if (!rotated && (AS3_NN(DisplayObject *, p)->_rotation == 0)) {
				ax *= AS3_NN(DisplayObject *, p)->scaleX;
				ay *= AS3_NN(DisplayObject *, p)->scaleY;
				tx = ((tx * AS3_NN(DisplayObject *, p)->scaleX) + AS3_NN(DisplayObject *, p)->x);
				ty = ((ty * AS3_NN(DisplayObject *, p)->scaleY) + AS3_NN(DisplayObject *, p)->y);
			} else {
				if (!rotated) {
					ma = ax;
					mb = 0;
					mc = 0;
					md = ay;
					mtx = tx;
					mty = ty;
					rotated = true;
				}
				DisplayObject_localNow((DisplayObject *)p);
				rna = ((ma * DisplayObject_lA) + (mb * DisplayObject_lC));
				rnb = ((ma * DisplayObject_lB) + (mb * DisplayObject_lD));
				rnc = ((mc * DisplayObject_lA) + (md * DisplayObject_lC));
				rnd = ((mc * DisplayObject_lB) + (md * DisplayObject_lD));
				rnx = (((mtx * DisplayObject_lA) + (mty * DisplayObject_lC)) + AS3_NN(DisplayObject *, p)->x);
				rny = (((mtx * DisplayObject_lB) + (mty * DisplayObject_lD)) + AS3_NN(DisplayObject *, p)->y);
				ma = rna;
				mb = rnb;
				mc = rnc;
				md = rnd;
				mtx = rnx;
				mty = rny;
			}
		}
	}
	if (!rotated) {
		DisplayObject_hitLocalX = ((Number)((sx - tx)) / ax);
		DisplayObject_hitLocalY = ((Number)((sy - ty)) / ay);
		return true;
	}
	det = ((ma * md) - (mb * mc));
	if (det == 0) {
		return false;
	}
	dx = (sx - mtx);
	dy = (sy - mty);
	DisplayObject_hitLocalX = ((Number)(((md * dx) - (mc * dy))) / det);
	DisplayObject_hitLocalY = ((Number)((((-mb) * dx) + (ma * dy))) / det);
	return true;
	return false;
}

bool DisplayObject_contentHitTest(DisplayObject *self, Number lx, Number ly)
{
	AS3_SELF(self);
	if (!(V_DisplayObject_contentBox(self))) {
		return false;
	}
	return ((((lx >= DisplayObject_boxL) && (lx < DisplayObject_boxR)) && (ly >= DisplayObject_boxT)) && (ly < DisplayObject_boxB));
	return false;
}

bool DisplayObject_hitTestLocal(DisplayObject *self, Number lx, Number ly)
{
	AS3_SELF(self);
	return V_DisplayObject_contentHitTest(self, lx, ly);
	return false;
}

bool DisplayObject_hitTestFromParent(DisplayObject *self, Number px, Number py)
{
	Number lx = NAN;
	Number ly = NAN;
	Number det = NAN;
	Number sdx = NAN;
	Number sdy = NAN;
	Number dx = NAN;
	Number dy = NAN;
	AS3_SELF(self);
	if (self->_skew) {
		det = ((self->_ma * self->_md) - (self->_mb * self->_mc));
		if (det == 0) {
			return false;
		}
		sdx = (px - self->x);
		sdy = (py - self->y);
		lx = ((Number)(((self->_md * sdx) - (self->_mc * sdy))) / det);
		ly = ((Number)((((-self->_mb) * sdx) + (self->_ma * sdy))) / det);
	} else {
		if ((self->scaleX == 0) || (self->scaleY == 0)) {
			return false;
		}
		if (self->_rotation == 0) {
			lx = ((Number)((px - self->x)) / self->scaleX);
			ly = ((Number)((py - self->y)) / self->scaleY);
		} else {
			dx = (px - self->x);
			dy = (py - self->y);
			lx = ((Number)(((dx * self->_rotCos) + (dy * self->_rotSin))) / self->scaleX);
			ly = ((Number)((((-dx) * self->_rotSin) + (dy * self->_rotCos))) / self->scaleY);
		}
	}
	return V_DisplayObject_hitTestLocal(self, lx, ly);
	return false;
}

/* Does (px, py) in this object's parent space fall inside this object's bounds? */
/* Zero allocation; matches boundsThrough(localMatrix()). */
bool DisplayObject_hitTestBoundsFromParent(DisplayObject *self, Number px, Number py)
{
	AS3_SELF(self);
	return ((((DisplayObject_boundsMeasure((DisplayObject *)self, 2, 0, 0, 0, 0, 0, 0) && (px >= DisplayObject_measL)) && (px < DisplayObject_measR)) && (py >= DisplayObject_measT)) && (py < DisplayObject_measB));
	return false;
}

/* shapeFlag is taken as false: the bounding box decides */
bool DisplayObject_hitTestPoint(DisplayObject *self, Number x, Number y, bool shapeFlag)
{
	AS3_SELF(self);
	if (shapeFlag) {
		if (!(DisplayObject_stageToLocalXY((DisplayObject *)self, x, y))) {
			return false;
		}
		return V_DisplayObject_hitTestLocal(self, DisplayObject_hitLocalX, DisplayObject_hitLocalY);
	}
	DisplayObject_concatenatedNow((DisplayObject *)self);
	return ((((DisplayObject_boundsMeasure((DisplayObject *)self, 0, DisplayObject_cA, DisplayObject_cB, DisplayObject_cC, DisplayObject_cD, DisplayObject_cX, DisplayObject_cY) && (x >= DisplayObject_measL)) && (x < DisplayObject_measR)) && (y >= DisplayObject_measT)) && (y < DisplayObject_measB));
	return false;
}

/* What the mouse goes to (DisplayObjectContainer.mouseTargetAt): the same as */
/* hitTestPoint, except where the mouse's area is not what is drawn -- a SimpleButton's */
/* is its hitTestState (Flash: mouse picking and hitTestPoint differ there). */
bool DisplayObject_mouseHitTest(DisplayObject *self, Number x, Number y)
{
	AS3_SELF(self);
	return V_DisplayObject_hitTestPoint(self, x, y, false);
	return false;
}

/* ---- drawing (the Stage onto the screen, BitmapData.draw(displayObject)) -------------------- */
/* m: this object's space -> the target's pixels [a, b, c, d, tx, ty]; ct: the colour */
/* transform so far [redMul, greenMul, blueMul, alphaMul, redOff, greenOff, blueOff, alphaOff]. */
/* the object's own content (Bitmap: its picture, TextField: its text); children are drawn by */
/* DisplayObjectContainer.renderTree */
void DisplayObject_renderContent(DisplayObject *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	AS3_SELF(self);
}

void DisplayObject_renderTree(DisplayObject *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	AS3_SELF(self);
	V_DisplayObject_drawContent(self, target, m, ct);
}

/* renderTree clipped by scrollRect (the rectangle (0, 0, width, height) of the object's space shows */
/* its content from (x, y) on) and by mask (the mask object drawn where it is on the stage: the */
/* object shows where the mask has pixels). Drawn into layers, then copied onto the target as one */
/* picture. ADAPTATION: the clip of a rotated object is the bounding box of its rectangle; the mask's */
/* alpha is used as it is (Flash: a vector mask is all or nothing unless both are cacheAsBitmap). */
void DisplayObject_renderClipped(DisplayObject *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	As3List *ma = NULL;
	As3List *cm = NULL;
	As3List *b = NULL;
	As3List *maskM = NULL;
	As3List *stageToTarget = NULL;
	As3List *mb = NULL;
	int32_t x0 = 0;
	int32_t y0_ = 0;
	int32_t x1 = 0;
	int32_t y1_ = 0;
	int32_t w = 0;
	int32_t h = 0;
	Rectangle *area = NULL;
	Point *origin = NULL;
	Number key = NAN;
	BitmapData *below = NULL;
	BitmapData *above = NULL;
	BitmapData *content = NULL;
	BitmapData *shown = NULL;
	BitmapData *maskLayer = NULL;
	As3List *_t1;
	As3List *_t2;
	Any _t3;
	Any _t4;
	Any _t5;
	BitmapData *_t6;
	Matrix *_t7;
	BitmapData *_t8;
	Matrix *_t9;
	const BitmapData *_t10;
	BitmapData *_t11;
	Matrix *_t12;
	BitmapData *_t13;
	Matrix *_t14;
	Rectangle _t15;
	BitmapData *_t16;
	BitmapData *_t17;
	Rectangle *_t18;
	Point *_t19;
	AS3_SELF(self);
	ma = LIST(any_num(m->a), any_num(m->b), any_num(m->c), any_num(m->d), any_num(m->tx), any_num(m->ty));
	cm = ma;
	if (self->scrollRect != NULL) {
		cm = DisplayObject_concatMatrix(LIST(any_num(1), any_num(0), any_num(0), any_num(1), any_num((-self->scrollRect->x)), any_num((-self->scrollRect->y))), ma);
		b = DisplayObject_rectThrough(0, 0, self->scrollRect->width, self->scrollRect->height, ma);
	} else {
		b = DisplayObject_boundsThrough((DisplayObject *)self, ma);
	}
	maskM = NULL;
	if (self->_mask != NULL) {
		/* the stage -> target transform, then the mask where it is on the stage */
		stageToTarget = (_t1 = DisplayObject_invertMatrix(DisplayObject_concatenatedMatrix((DisplayObject *)self)), DisplayObject_concatMatrix(_t1, ma));
		maskM = (_t2 = DisplayObject_concatenatedMatrix((DisplayObject *)self->_mask), DisplayObject_concatMatrix(_t2, stageToTarget));
		mb = DisplayObject_boundsThrough((DisplayObject *)self->_mask, maskM);
		b = ((((b == NULL) || (mb == NULL))) ? NULL : (_t3 = any_num(Math_max(any_to_num(List_get(b, 0)), any_to_num(List_get(mb, 0)))), _t4 = any_num(Math_max(any_to_num(List_get(b, 1)), any_to_num(List_get(mb, 1)))), _t5 = any_num(Math_min(any_to_num(List_get(b, 2)), any_to_num(List_get(mb, 2)))), LIST(_t3, _t4, _t5, any_num(Math_min(any_to_num(List_get(b, 3)), any_to_num(List_get(mb, 3)))))));
	}
	if (b == NULL) {
		return;
	}
	x0 = AS3_INT(Math_max(0, as3_floor(any_to_num(List_get(b, 0)))));
	y0_ = AS3_INT(Math_max(0, as3_floor(any_to_num(List_get(b, 1)))));
	x1 = AS3_INT(Math_min(target->width, ceil(any_to_num(List_get(b, 2)))));
	y1_ = AS3_INT(Math_min(target->height, ceil(any_to_num(List_get(b, 3)))));
	if ((x1 <= x0) || (y1_ <= y0_)) {
		return;
	}
	w = (int32_t)(uint32_t)(((int64_t)x1 - x0));
	h = (int32_t)(uint32_t)(((int64_t)y1_ - y0_));
	area = Rectangle_alloc(0, 0, w, h);
	origin = Point_alloc(0, 0);
	/* the same as at the last draw: the picture made then, kept in a bitmap of its own. A mask is drawn in software */
	/* (two layers and their product, then an upload), also for things that stand still: 25 ms a frame in GROW CUBE's */
	/* late game in Azahar, 2026-12-17 */
	key = DisplayObject_clipKey((DisplayObject *)self, cm, maskM, ct, x0, y0_, w, h);
	if ((self->_clipBd != NULL) && (self->_clipMade == key)) {
		/* (NaN, not known: never the same) */
		DisplayObject_showClip(target, self->_clipBd, x0, y0_, w, h);
		return;
	}
	DisplayObject_clipsDrawn++;
	/* what changes is put together on the GPU; what has stood still for a while is made once more, on the CPU, and kept */
	/* as a picture like any other. (ADAPTATION: the GPU rounds in its own way, seen in single steps of 255, a few more at a moving edge) */
	self->_clipStill = AS3_INT(((key == self->_clipSeen) ? (Number)(((int64_t)self->_clipStill + 1)) : 0));
	self->_clipSeen = key;
	if (((self->_mask != NULL) && (((Number)w * h) >= DisplayObject_CLIP_GPU_MIN)) && (self->_clipStill < DisplayObject_CLIP_STILL)) {
		/* (one more pixel at the right and below, which nothing shows in: showClip reads half of it) */
		below = GraphicsRaster_maskLayer(target, (int32_t)(uint32_t)(((int64_t)w + 1)), (int32_t)(uint32_t)(((int64_t)h + 1)));
		above = ((below != NULL) ? GraphicsRaster_maskLayer(target, (int32_t)(uint32_t)(((int64_t)w + 1)), (int32_t)(uint32_t)(((int64_t)h + 1))) : NULL);
		if (above != NULL) {
			_t6 = below, _t7 = as3_copy((Matrix[]){{any_to_num(List_get(cm, 0)), any_to_num(List_get(cm, 1)), any_to_num(List_get(cm, 2)), any_to_num(List_get(cm, 3)), (any_to_num(List_get(cm, 4)) - x0), (any_to_num(List_get(cm, 5)) - y0_)}}, sizeof(Matrix)), V_DisplayObject_renderTree(self, _t6, _t7, ct);
			_t8 = above, _t9 = as3_copy((Matrix[]){{any_to_num(List_get(maskM, 0)), any_to_num(List_get(maskM, 1)), any_to_num(List_get(maskM, 2)), any_to_num(List_get(maskM, 3)), (any_to_num(List_get(maskM, 4)) - x0), (any_to_num(List_get(maskM, 5)) - y0_)}}, sizeof(Matrix)), V_DisplayObject_renderTree(self->_mask, _t8, _t9, NULL);
			_t10 = (const BitmapData *)above, BitmapData_draw((BitmapData *)below, _t10, NULL, NULL, "alpha", (const Rectangle *)Rectangle_alloc(0, 0, (Number)(((int64_t)w + 1)), (Number)(((int64_t)h + 1))), false);
			DisplayObject_showClip(target, below, x0, y0_, w, h);
			return;
		}
	}
	content = ((self->_mask != NULL) ? DisplayObject_cutLayer(w, h) : DisplayObject_layerOf(w, h));
	BitmapData_fillRect((BitmapData *)content, (*area), 0);
	_t11 = content, _t12 = as3_copy((Matrix[]){{any_to_num(List_get(cm, 0)), any_to_num(List_get(cm, 1)), any_to_num(List_get(cm, 2)), any_to_num(List_get(cm, 3)), (any_to_num(List_get(cm, 4)) - x0), (any_to_num(List_get(cm, 5)) - y0_)}}, sizeof(Matrix)), V_DisplayObject_renderTree(self, _t11, _t12, ct);
	shown = content;
	if (self->_mask != NULL) {
		maskLayer = DisplayObject_cutLayer(w, h);
		BitmapData_fillRect((BitmapData *)maskLayer, (*area), 0);
		_t13 = maskLayer, _t14 = as3_copy((Matrix[]){{any_to_num(List_get(maskM, 0)), any_to_num(List_get(maskM, 1)), any_to_num(List_get(maskM, 2)), any_to_num(List_get(maskM, 3)), (any_to_num(List_get(maskM, 4)) - x0), (any_to_num(List_get(maskM, 5)) - y0_)}}, sizeof(Matrix)), V_DisplayObject_renderTree(self->_mask, _t13, _t14, NULL);
		/* kept (not twice in a frame: a recorded command still reads the pixels). A bitmap a little larger does: what */
		/* moves under a mask changes its size by a few pixels from one picture to the next */
		if (((key == key) && (((Number)w * h) <= DisplayObject_CACHE_MAX_PIXELS)) && (self->_clipFrame != DisplayObject_layerFrame)) {
			if ((((self->_clipBd == NULL) || (self->_clipBd->width < w)) || (self->_clipBd->height < h)) || (((Number)self->_clipBd->width * self->_clipBd->height) > ((((Number)2 * w) * h) + 4096))) {
				AS3_STORE_FIELD(BitmapData *, self, self->_clipBd, BitmapData_new(w, h, true, 0));
			}
			shown = self->_clipBd;
			self->_clipMade = key;
			self->_clipFrame = DisplayObject_layerFrame;
		} else {
			shown = DisplayObject_layerOf(w, h);
		}
		_t15 = Rectangle_new(0, 0, (Number)(((int64_t)w + 1)), (Number)(((int64_t)h + 1))), BitmapData_fillRect((BitmapData *)shown, _t15, 0);
		BitmapData_copyPixelsMasked((BitmapData *)shown, (const BitmapData *)content, (*area), (*origin), (const BitmapData *)maskLayer, (*origin), false);
		DisplayObject__cuts -= 2;
		DisplayObject_showClip(target, shown, x0, y0_, w, h);
		return;
	}
	_t16 = target, _t17 = shown, _t18 = area, _t19 = Point_alloc(x0, y0_), BitmapData_copyPixels((BitmapData *)_t16, (const BitmapData *)_t17, (*_t18), (*_t19), true);
}

/* a masked picture onto the target: smoothed, which shows where the target is a stage smaller on the screen than in the */
/* file (a picture on the CPU was drawn with gaps there, one on the GPU was not) */
void DisplayObject_showClip(BitmapData *target, BitmapData *picture, int32_t x0, int32_t y0_, int32_t w, int32_t h)
{
	const BitmapData *_t1;
	const Matrix *_t2;
	const Rectangle *_t3;
	_t1 = (const BitmapData *)picture, _t2 = (const Matrix *)as3_copy((Matrix[]){{1, 0, 0, 1, x0, y0_}}, sizeof(Matrix)), _t3 = (const Rectangle *)Rectangle_alloc(x0, y0_, w, h), BitmapData_draw((BitmapData *)target, _t1, _t2, NULL, NULL, _t3, true);
}

void DisplayObject_renderFiltered(DisplayObject *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	As3List *fl = NULL;
	int32_t n = 0;
	int32_t px = 0;
	int32_t py = 0;
	Number fKey = NAN;
	int32_t i = 0;
	BitmapFilter *f = NULL;
	int32_t ux0 = 0;
	int32_t uy0 = 0;
	int32_t ux1 = 0;
	int32_t uy1 = 0;
	int32_t w = 0;
	int32_t h = 0;
	bool clipped = false;
	Number key = NAN;
	bool wasBad = false;
	DisplayObject *wasIgn = NULL;
	Number contentKey = NAN;
	bool bad = false;
	Number offX = NAN;
	Number offY = NAN;
	Rectangle *area = NULL;
	Point *origin = NULL;
	BitmapData *buf = NULL;
	bool keep = false;
	Number savedAlpha = NAN;
	As3List *savedCt = NULL;
	BitmapData *_t1;
	Matrix *_t2;
	AS3_SELF(self);
	fl = self->filters;
	n = AS3_INT(((fl != NULL) ? (Number)(List_length(AS3_NN(As3List *, fl))) : 0));
	if (n == 0) {
		V_DisplayObject_renderTree(self, target, m, ct);
		return;
	}
	px = 0;
	py = 0;
	fKey = (n * 13.7);
	for (i = 0; i < n; i++) {
		f = AS3_AS(any_to_inst(List_get(fl, i)), BitmapFilter);
		if (f != NULL) {
			px += BitmapFilter_padX((BitmapFilter *)f);
			py += BitmapFilter_padY((BitmapFilter *)f);
			fKey = BitmapFilter_filterKey((BitmapFilter *)f, fKey);
		}
	}
	if (px > 64) {
		px = 64;
	}
	if (py > 64) {
		py = 64;
	}
	if (!(DisplayObject_boundsMeasure((DisplayObject *)self, 0, m->a, m->b, m->c, m->d, m->tx, m->ty))) {
		return;
	}
	ux0 = AS3_INT((as3_floor(DisplayObject_measL) - px));
	uy0 = AS3_INT((as3_floor(DisplayObject_measT) - py));
	ux1 = AS3_INT((ceil(DisplayObject_measR) + px));
	uy1 = AS3_INT((ceil(DisplayObject_measB) + py));
	if ((((ux1 <= 0) || (uy1 <= 0)) || (ux0 >= target->width)) || (uy0 >= target->height)) {
		return;
	}
	w = (int32_t)(uint32_t)(((int64_t)ux1 - ux0));
	h = (int32_t)(uint32_t)(((int64_t)uy1 - uy0));
	clipped = false;
	if (((Number)w * h) > DisplayObject_FILTER_MAX_PIXELS) {
		if (ux0 < 0) {
			ux0 = 0;
		}
		if (uy0 < 0) {
			uy0 = 0;
		}
		if (ux1 > target->width) {
			ux1 = target->width;
		}
		if (uy1 > target->height) {
			uy1 = target->height;
		}
		w = (int32_t)(uint32_t)(((int64_t)ux1 - ux0));
		h = (int32_t)(uint32_t)(((int64_t)uy1 - uy0));
		clipped = true;
		if (((w <= 0) || (h <= 0)) || (((Number)w * h) > DisplayObject_FILTER_MAX_PIXELS)) {
			V_DisplayObject_renderTree(self, target, m, ct);
			return;
		}
	}
	/* Compute a translation-invariant key (content + 2x2 matrix + filters) so moving or fading */
	/* filtered objects reuse _filterBd without re-running the filters. */
	key = NAN;
	if (!clipped) {
		wasBad = DisplayObject_sigBad;
		wasIgn = DisplayObject__ignoreSelfFilter;
		DisplayObject_sigBad = false;
		DisplayObject__ignoreSelfFilter = self;
		contentKey = V_DisplayObject_sigOf(self, ((w * 3.7) + (h * 5.3)));
		bad = DisplayObject_sigBad;
		DisplayObject_sigBad = wasBad;
		DisplayObject__ignoreSelfFilter = wasIgn;
		if (!bad) {
			/* Subtract this object's own x/y/alpha from contentKey? sigBase already included x/y/alpha, */
			/* so use a translation-invariant key when x/y changed by checking only 2x2 + children + filters: */
			key = (((((((((((((fKey * 0.97) + (m->a * 7.1)) + (m->b * 11.3)) + (m->c * 13.7)) + (m->d * 17.9))) * 0.97) + contentKey)) * 0.97) + (px * 2.3)) + (py * 2.9)));
		}
	}
	if ((((self->_filterBd != NULL) && (self->_filterKey == key)) && (self->_filterW == w)) && (self->_filterH == h)) {
		DisplayObject_drawFilteredPic(target, self->_filterBd, (m->tx - self->_filterOffX), (m->ty - self->_filterOffY), w, h, ct);
		return;
	}
	offX = (m->tx - ux0);
	offY = (m->ty - uy0);
	area = Rectangle_alloc(0, 0, w, h);
	origin = Point_alloc(0, 0);
	keep = ((((key == key) && (((Number)w * h) <= DisplayObject_CACHE_MAX_PIXELS)) && (self->_filterFrame != DisplayObject_layerFrame)));
	if (keep) {
		if ((((self->_filterBd == NULL) || (self->_filterBd->width < w)) || (self->_filterBd->height < h)) || (((Number)self->_filterBd->width * self->_filterBd->height) > ((((Number)2 * w) * h) + 4096))) {
			AS3_STORE_FIELD(BitmapData *, self, self->_filterBd, BitmapData_new(w, h, true, 0));
		}
		buf = self->_filterBd;
	} else {
		buf = DisplayObject_layerOf(w, h);
	}
	BitmapData_fillRect((BitmapData *)buf, (*area), 0);
	/* Render the object's tree with its own transform (excluding outer ct, which is applied when */
	/* drawing the filtered bitmap onto target). Temporarily pass ct=null so alpha/tint don't bust cache. */
	savedAlpha = self->alpha;
	savedCt = self->_ct;
	self->alpha = 1;
	AS3_STORE_FIELD(As3List *, self, self->_ct, NULL);
	_t1 = buf, _t2 = as3_copy((Matrix[]){{m->a, m->b, m->c, m->d, offX, offY}}, sizeof(Matrix)), V_DisplayObject_renderTree(self, _t1, _t2, NULL);
	self->alpha = savedAlpha;
	AS3_STORE_FIELD(As3List *, self, self->_ct, savedCt);
	for (i = 0; i < n; i++) {
		f = AS3_AS(any_to_inst(List_get(fl, i)), BitmapFilter);
		if (f != NULL) {
			BitmapFilter_applyTo((BitmapFilter *)f, buf, buf, area, origin);
		}
	}
	if (keep) {
		self->_filterKey = key;
		self->_filterW = w;
		self->_filterH = h;
		self->_filterOffX = offX;
		self->_filterOffY = offY;
		self->_filterFrame = DisplayObject_layerFrame;
	}
	DisplayObject_drawFilteredPic(target, buf, ux0, uy0, w, h, ct);
}

void DisplayObject_drawFilteredPic(BitmapData *target, BitmapData *pic, Number x0, Number y0_, int32_t w, int32_t h, ColorTransform *ct)
{
	bool noCt = false;
	Number _t1;
	Number _t2;
	BitmapData *_t3;
	BitmapData *_t4;
	Rectangle *_t5;
	Point *_t6;
	const BitmapData *_t7;
	const Matrix *_t8;
	const ColorTransform *_t9;
	Number _t10;
	Number _t11;
	const Rectangle *_t12;
	noCt = ((ct == NULL) || (((((((((ct->redMultiplier == 1) && (ct->greenMultiplier == 1)) && (ct->blueMultiplier == 1)) && (ct->alphaMultiplier == 1)) && (ct->redOffset == 0)) && (ct->greenOffset == 0)) && (ct->blueOffset == 0)) && (ct->alphaOffset == 0))));
	if ((noCt && (_t1 = x0, (_t1 == as3_floor(x0)))) && (_t2 = y0_, (_t2 == as3_floor(y0_)))) {
		_t3 = target, _t4 = pic, _t5 = Rectangle_alloc(0, 0, w, h), _t6 = Point_alloc(x0, y0_), BitmapData_copyPixels((BitmapData *)_t3, (const BitmapData *)_t4, (*_t5), (*_t6), true);
	} else {
		_t7 = (const BitmapData *)pic, _t8 = (const Matrix *)as3_copy((Matrix[]){{1, 0, 0, 1, x0, y0_}}, sizeof(Matrix)), _t9 = (const ColorTransform *)ct, _t12 = (const Rectangle *)(_t10 = as3_floor(x0), _t11 = as3_floor(y0_), Rectangle_alloc(_t10, _t11, (Number)(((int64_t)w + 1)), (Number)(((int64_t)h + 1)))), BitmapData_draw((BitmapData *)target, _t7, _t8, _t9, NULL, _t12, false);
	}
}

/* a number made of all that renderClipped's picture depends on (sigOf); NaN: not known */
Number DisplayObject_clipKey(DisplayObject *self, As3List *cm, As3List *maskM, ColorTransform *ct, int32_t x0, int32_t y0_, int32_t w, int32_t h)
{
	bool was = false;
	Number key = NAN;
	bool bad = false;
	AS3_SELF(self);
	if ((self->scrollRect != NULL) || (DisplayObject_blendFromAbove != NULL)) {
		return NAN;
	}
	was = DisplayObject_sigBad;
	DisplayObject_sigBad = false;
	key = V_DisplayObject_sigOf(self, ((w * 3.7) + (h * 5.3)));
	bad = DisplayObject_sigBad;
	DisplayObject_sigBad = was;
	if (bad) {
		return NAN;
	}
	key = DisplayObject_mixMatrix(key, cm, x0, y0_);
	if (maskM != NULL) {
		key = DisplayObject_mixMatrix(key, maskM, x0, y0_);
	}
	if (ct != NULL) {
		key = ((((((((((((((((((((((((key * 0.97) + (ct->redMultiplier * 3.1))) * 0.97) + (ct->greenMultiplier * 4.1))) * 0.97) + (ct->blueMultiplier * 5.1))) * 0.97) + (ct->alphaMultiplier * 6.1))) * 0.97) + (ct->redOffset * 7.1))) * 0.97) + (ct->greenOffset * 8.1))) * 0.97) + (ct->blueOffset * 9.1))) * 0.97) + (ct->alphaOffset * 10.1)));
	}
	return key;
	return NAN;
}

Number DisplayObject_mixMatrix(Number h, As3List *m, int32_t x0, int32_t y0_)
{
	return (((((((((h * 0.97) + (any_to_num(List_get(m, 0)) * 7.1)) + (any_to_num(List_get(m, 1)) * 11.3)) + (any_to_num(List_get(m, 2)) * 13.7)) + (any_to_num(List_get(m, 3)) * 17.9))) * 0.97) + (((any_to_num(List_get(m, 4)) - x0)) * 1.31)) + (((any_to_num(List_get(m, 5)) - y0_)) * 1.73));
	return NAN;
}

/* the bounds [x0, y0, x1, y1] of the rectangle (x, y, w, h) through m */
As3List *DisplayObject_rectThrough(Number x, Number y, Number w, Number h, As3List *m)
{
	As3List *xs = NULL;
	As3List *ys = NULL;
	As3List *b = NULL;
	int32_t i = 0;
	Number px = NAN;
	Number py = NAN;
	Any _t1;
	Any _t2;
	Any _t3;
	xs = LIST(any_num(x), any_num((x + w)), any_num(x), any_num((x + w)));
	ys = LIST(any_num(y), any_num(y), any_num((y + h)), any_num((y + h)));
	b = NULL;
	for (i = 0; i < 4; i++) {
		px = any_to_num(any_add(any_num(((any_to_num(List_get(m, 0)) * any_to_num(List_get(xs, i))) + (any_to_num(List_get(m, 2)) * any_to_num(List_get(ys, i))))), List_get(m, 4)));
		py = any_to_num(any_add(any_num(((any_to_num(List_get(m, 1)) * any_to_num(List_get(xs, i))) + (any_to_num(List_get(m, 3)) * any_to_num(List_get(ys, i))))), List_get(m, 5)));
		b = ((b == NULL) ? LIST(any_num(px), any_num(py), any_num(px), any_num(py)) : (_t1 = any_num(Math_min(any_to_num(List_get(b, 0)), px)), _t2 = any_num(Math_min(any_to_num(List_get(b, 1)), py)), _t3 = any_num(Math_max(any_to_num(List_get(b, 2)), px)), LIST(_t1, _t2, _t3, any_num(Math_max(any_to_num(List_get(b, 3)), py)))));
	}
	return b;
	return NULL;
}

/* every frame, before the stage is drawn: the layers of the last frame may be used again */
void DisplayObject_layersBegin(void)
{
	DisplayObject_layerUsed = 0;
	DisplayObject__cuts = 0;
	DisplayObject_layerFrame++;
	DisplayObject_bakeBudget = DisplayObject_BAKES_PER_FRAME;
}

/* the key of what renderContent draws, when only it decides (-1: no cache; Sprite, Shape: their */
/* Graphics) */
int32_t DisplayObject_contentCacheKey(DisplayObject *self)
{
	AS3_SELF(self);
	return (-1);
	return 0;
}

/* does renderContent draw pixel by pixel (text, vector shapes)? */
bool DisplayObject_pixelContent(DisplayObject *self)
{
	AS3_SELF(self);
	return false;
	return false;
}

/* does the GPU draw renderContent by itself into target (Shape, Sprite: their Graphics.recordableOn)? */
bool DisplayObject_contentRecordable(DisplayObject *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	AS3_SELF(self);
	return false;
	return false;
}

/* renderContent, through a layer when the target is the recorded stage picture */
void DisplayObject_drawContent(DisplayObject *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	int32_t x0 = 0;
	int32_t y0_ = 0;
	int32_t x1 = 0;
	int32_t y1_ = 0;
	int32_t w = 0;
	int32_t h = 0;
	Number tx = NAN;
	Number ty = NAN;
	int32_t key = 0;
	bool noOff = false;
	bool same = false;
	bool plain = false;
	BitmapData *layer = NULL;
	AS3_SELF(self);
	/* a layer for the stage picture, and for a bitmap whose drawing is recorded for the GPU (a */
	/* camera buffer that became a GPU surface: Flixel's FlxPath.drawDebug draws FlxG.flashGfxSprite */
	/* into Camera.buffer; written straight into its pixels, the path never showed) */
	if (!(V_DisplayObject_pixelContent(self)) || (((target != DisplayObject_layerTarget) && !(NativePicture_recorded((const BitmapData *)target))))) {
		V_DisplayObject_renderContent(self, target, m, ct);
		return;
	}
	/* filled rectangles of one colour or of a gradient along one axis: GPU commands straight into the */
	/* target, no layer rasterized and uploaded (Kingdom's Sky and Haze, a new Shape every time: a new */
	/* 288x160 cache layer twice a frame while the weather changed, 2026-11-27) */
	if (V_DisplayObject_contentRecordable(self, target, m, ct)) {
		V_DisplayObject_renderContent(self, target, m, ct);
		return;
	}
	if (!(DisplayObject_boundsMeasure((DisplayObject *)self, 1, m->a, m->b, m->c, m->d, m->tx, m->ty))) {
		return;
	}
	/* a stroke reaches past the path: a margin */
	x0 = AS3_INT(Math_max(0, (as3_floor(DisplayObject_measL) - 2)));
	y0_ = AS3_INT(Math_max(0, (as3_floor(DisplayObject_measT) - 2)));
	x1 = AS3_INT(Math_min(target->width, (ceil(DisplayObject_measR) + 2)));
	y1_ = AS3_INT(Math_min(target->height, (ceil(DisplayObject_measB) + 2)));
	if ((x1 <= x0) || (y1_ <= y0_)) {
		return;
	}
	w = (int32_t)(uint32_t)(((int64_t)x1 - x0));
	h = (int32_t)(uint32_t)(((int64_t)y1_ - y0_));
	tx = (m->tx - x0);
	ty = (m->ty - y0_);
	key = V_DisplayObject_contentCacheKey(self);
	noOff = ((ct == NULL) || (((((ct->redOffset == 0) && (ct->greenOffset == 0)) && (ct->blueOffset == 0)) && (ct->alphaOffset == 0))));
	if (((key != (-1)) && (((Number)w * h) <= DisplayObject_CACHE_MAX_PIXELS)) && noOff) {
		same = (((((((((((self->_cacheBd != NULL) && (self->_cacheKey == key)) && (self->_cacheBd->width == w)) && (self->_cacheBd->height == h)) && self->_cacheHasM) && (self->_cacheMa == m->a)) && (self->_cacheMb == m->b)) && (self->_cacheMc == m->c)) && (self->_cacheMd == m->d)) && (self->_cacheMtx == tx)) && (self->_cacheMty == ty));
		/* drawn again with other content in the same frame: a recorded command still reads the */
		/* cache's pixels, so this one takes a layer */
		if (same || (self->_cacheFrame != DisplayObject_layerFrame)) {
			if (!same) {
				if (((self->_cacheBd == NULL) || (self->_cacheBd->width != w)) || (self->_cacheBd->height != h)) {
					AS3_STORE_FIELD(BitmapData *, self, self->_cacheBd, BitmapData_new(w, h, true, 0));
				} else {
					DisplayObject__scratchRect->x = 0;
					DisplayObject__scratchRect->y = 0;
					DisplayObject__scratchRect->width = w;
					DisplayObject__scratchRect->height = h;
					BitmapData_fillRect((BitmapData *)self->_cacheBd, (*DisplayObject__scratchRect), 0);
				}
				DisplayObject__scratchLmMx->a = m->a;
				DisplayObject__scratchLmMx->b = m->b;
				DisplayObject__scratchLmMx->c = m->c;
				DisplayObject__scratchLmMx->d = m->d;
				DisplayObject__scratchLmMx->tx = tx;
				DisplayObject__scratchLmMx->ty = ty;
				V_DisplayObject_renderContent(self, self->_cacheBd, DisplayObject__scratchLmMx, NULL);
				self->_cacheKey = key;
				self->_cacheMa = m->a;
				self->_cacheMb = m->b;
				self->_cacheMc = m->c;
				self->_cacheMd = m->d;
				self->_cacheMtx = tx;
				self->_cacheMty = ty;
				self->_cacheHasM = true;
				self->_cacheFrame = DisplayObject_layerFrame;
			}
			plain = ((ct == NULL) || (((((ct->redMultiplier == 1) && (ct->greenMultiplier == 1)) && (ct->blueMultiplier == 1)) && (ct->alphaMultiplier == 1))));
			if (plain && !((DisplayObject_layerSmooth && (target == DisplayObject_layerTarget)))) {
				DisplayObject__scratchRect->x = 0;
				DisplayObject__scratchRect->y = 0;
				DisplayObject__scratchRect->width = w;
				DisplayObject__scratchRect->height = h;
				DisplayObject__scratchPt->x = x0;
				DisplayObject__scratchPt->y = y0_;
				BitmapData_copyPixels((BitmapData *)target, (const BitmapData *)self->_cacheBd, (*DisplayObject__scratchRect), (*DisplayObject__scratchPt), true);
			} else {
				DisplayObject__scratchMx->a = 1;
				DisplayObject__scratchMx->b = 0;
				DisplayObject__scratchMx->c = 0;
				DisplayObject__scratchMx->d = 1;
				DisplayObject__scratchMx->tx = x0;
				DisplayObject__scratchMx->ty = y0_;
				BitmapData_draw((BitmapData *)target, (const BitmapData *)self->_cacheBd, (const Matrix *)DisplayObject__scratchMx, (const ColorTransform *)(plain ? NULL : ct), NULL, NULL, (DisplayObject_layerSmooth && (target == DisplayObject_layerTarget)));
			}
			return;
		}
	}
	DisplayObject__scratchLmMx->a = m->a;
	DisplayObject__scratchLmMx->b = m->b;
	DisplayObject__scratchLmMx->c = m->c;
	DisplayObject__scratchLmMx->d = m->d;
	DisplayObject__scratchLmMx->tx = tx;
	DisplayObject__scratchLmMx->ty = ty;
	layer = DisplayObject_layerOf(w, h);
	DisplayObject__scratchRect->x = 0;
	DisplayObject__scratchRect->y = 0;
	DisplayObject__scratchRect->width = w;
	DisplayObject__scratchRect->height = h;
	BitmapData_fillRect((BitmapData *)layer, (*DisplayObject__scratchRect), 0);
	V_DisplayObject_renderContent(self, layer, DisplayObject__scratchLmMx, ct);
	DisplayObject__scratchRect->x = 0;
	DisplayObject__scratchRect->y = 0;
	DisplayObject__scratchRect->width = w;
	DisplayObject__scratchRect->height = h;
	DisplayObject__scratchPt->x = x0;
	DisplayObject__scratchPt->y = y0_;
	if (DisplayObject_layerSmooth && (target == DisplayObject_layerTarget)) {
		DisplayObject__scratchMx->a = 1;
		DisplayObject__scratchMx->b = 0;
		DisplayObject__scratchMx->c = 0;
		DisplayObject__scratchMx->d = 1;
		DisplayObject__scratchMx->tx = x0;
		DisplayObject__scratchMx->ty = y0_;
		DisplayObject__scratchRect->x = x0;
		DisplayObject__scratchRect->y = y0_;
		/* (the layer may be larger: only its w x h part) */
		BitmapData_draw((BitmapData *)target, (const BitmapData *)layer, (const Matrix *)DisplayObject__scratchMx, NULL, NULL, (const Rectangle *)DisplayObject__scratchRect, true);
	} else {
		BitmapData_copyPixels((BitmapData *)target, (const BitmapData *)layer, (*DisplayObject__scratchRect), (*DisplayObject__scratchPt), true);
	}
}

/* a transparent bitmap of at least w x h that is not used yet this frame (a recorded command */
/* reads its pixels until the frame is drawn) */
BitmapData *DisplayObject_layerOf(int32_t w, int32_t h)
{
	BitmapData *bd = NULL;
	int32_t nw = 0;
	int32_t nh = 0;
	bd = ((BitmapData *)any_to_obj((((int64_t)DisplayObject_layerUsed < (int64_t)(List_length(AS3_NN(As3List *, DisplayObject_layerPool)))) ? List_get(DisplayObject_layerPool, DisplayObject_layerUsed) : any_obj(NULL))));
	if (((bd == NULL) || (bd->width < w)) || (bd->height < h)) {
		nw = AS3_INT(((bd == NULL) ? w : Math_max(w, bd->width)));
		nh = AS3_INT(((bd == NULL) ? h : Math_max(h, bd->height)));
		if (bd != NULL) {
			BitmapData_dispose((BitmapData *)bd);
		}
		bd = BitmapData_new(nw, nh, true, 0);
		List_set(DisplayObject_layerPool, DisplayObject_layerUsed, any_obj(bd));
	}
	DisplayObject_layerUsed++;
	return bd;
	return NULL;
}

BitmapData *DisplayObject_cutLayer(int32_t w, int32_t h)
{
	BitmapData *bd = NULL;
	bd = ((BitmapData *)any_to_obj((((int64_t)DisplayObject__cuts < (int64_t)(List_length(AS3_NN(As3List *, DisplayObject__cutPool)))) ? List_get(DisplayObject__cutPool, DisplayObject__cuts) : any_obj(NULL))));
	if (((bd == NULL) || (bd->width != w)) || (bd->height != h)) {
		if (bd != NULL) {
			BitmapData_dispose((BitmapData *)bd);
		}
		bd = BitmapData_new(w, h, true, 0);
		List_set(DisplayObject__cutPool, DisplayObject__cuts, any_obj(bd));
	}
	DisplayObject__cuts++;
	return bd;
	return NULL;
}

/* a child's colour transform: its alpha on top of the parent's */
As3List *DisplayObject_withAlpha(As3List *ct, Number alpha)
{
	return LIST(List_get(ct, 0), List_get(ct, 1), List_get(ct, 2), any_num((any_to_num(List_get(ct, 3)) * alpha)), List_get(ct, 4), List_get(ct, 5), List_get(ct, 6), List_get(ct, 7));
	return NULL;
}

As3List *DisplayObject_ownColorTransform(DisplayObject *self)
{
	As3List *c = NULL;
	AS3_SELF(self);
	c = ((self->_ct != NULL) ? self->_ct : DisplayObject_IDENTITY_CT);
	return LIST(List_get(c, 0), List_get(c, 1), List_get(c, 2), any_num(self->alpha), List_get(c, 4), List_get(c, 5), List_get(c, 6), List_get(c, 7));
	return NULL;
}

void DisplayObject_setOwnColorTransform(DisplayObject *self, As3List *c)
{
	AS3_SELF(self);
	self->alpha = any_to_num(List_get(c, 3));
	AS3_STORE_FIELD(As3List *, self, self->_ct, LIST(List_get(c, 0), List_get(c, 1), List_get(c, 2), any_num(1), List_get(c, 4), List_get(c, 5), List_get(c, 6), List_get(c, 7)));
}

/* first `inner` (the object's), then `outer` (what is around it) */
As3List *DisplayObject_composeCT(As3List *inner, As3List *outer)
{
	return LIST(any_num((any_to_num(List_get(inner, 0)) * any_to_num(List_get(outer, 0)))), any_num((any_to_num(List_get(inner, 1)) * any_to_num(List_get(outer, 1)))), any_num((any_to_num(List_get(inner, 2)) * any_to_num(List_get(outer, 2)))), any_num((any_to_num(List_get(inner, 3)) * any_to_num(List_get(outer, 3)))), any_add(any_num((any_to_num(List_get(inner, 4)) * any_to_num(List_get(outer, 0)))), List_get(outer, 4)), any_add(any_num((any_to_num(List_get(inner, 5)) * any_to_num(List_get(outer, 1)))), List_get(outer, 5)), any_add(any_num((any_to_num(List_get(inner, 6)) * any_to_num(List_get(outer, 2)))), List_get(outer, 6)), any_add(any_num((any_to_num(List_get(inner, 7)) * any_to_num(List_get(outer, 3)))), List_get(outer, 7)));
	return NULL;
}

/* the colour transform a child is drawn with: its own on top of ct */
As3List *DisplayObject_childCT(DisplayObject *self, As3List *ct)
{
	As3List *_t1;
	AS3_SELF(self);
	if (self->_ct == NULL) {
		return ((self->alpha == 1) ? ct : DisplayObject_withAlpha(ct, self->alpha));
	}
	return (_t1 = DisplayObject_ownColorTransform((DisplayObject *)self), DisplayObject_composeCT(_t1, ct));
	return NULL;
}

ColorTransform *DisplayObject_childCTTo(DisplayObject *self, ColorTransform *ct, ColorTransform *dst)
{
	As3List *inner = NULL;
	AS3_SELF(self);
	if (self->_ct == NULL) {
		if (self->alpha == 1) {
			return ct;
		}
		if (ct == NULL) {
			dst->redMultiplier = 1;
			dst->greenMultiplier = 1;
			dst->blueMultiplier = 1;
			dst->alphaMultiplier = self->alpha;
			dst->redOffset = 0;
			dst->greenOffset = 0;
			dst->blueOffset = 0;
			dst->alphaOffset = 0;
			return dst;
		}
		dst->redMultiplier = ct->redMultiplier;
		dst->greenMultiplier = ct->greenMultiplier;
		dst->blueMultiplier = ct->blueMultiplier;
		dst->alphaMultiplier = (ct->alphaMultiplier * self->alpha);
		dst->redOffset = ct->redOffset;
		dst->greenOffset = ct->greenOffset;
		dst->blueOffset = ct->blueOffset;
		dst->alphaOffset = ct->alphaOffset;
		return dst;
	}
	inner = self->_ct;
	if (ct == NULL) {
		dst->redMultiplier = any_to_num(List_get(inner, 0));
		dst->greenMultiplier = any_to_num(List_get(inner, 1));
		dst->blueMultiplier = any_to_num(List_get(inner, 2));
		dst->alphaMultiplier = self->alpha;
		dst->redOffset = any_to_num(List_get(inner, 4));
		dst->greenOffset = any_to_num(List_get(inner, 5));
		dst->blueOffset = any_to_num(List_get(inner, 6));
		dst->alphaOffset = any_to_num(List_get(inner, 7));
		return dst;
	}
	dst->redMultiplier = (any_to_num(List_get(inner, 0)) * ct->redMultiplier);
	dst->greenMultiplier = (any_to_num(List_get(inner, 1)) * ct->greenMultiplier);
	dst->blueMultiplier = (any_to_num(List_get(inner, 2)) * ct->blueMultiplier);
	dst->alphaMultiplier = (self->alpha * ct->alphaMultiplier);
	dst->redOffset = ((any_to_num(List_get(inner, 4)) * ct->redMultiplier) + ct->redOffset);
	dst->greenOffset = ((any_to_num(List_get(inner, 5)) * ct->greenMultiplier) + ct->greenOffset);
	dst->blueOffset = ((any_to_num(List_get(inner, 6)) * ct->blueMultiplier) + ct->blueOffset);
	dst->alphaOffset = ((any_to_num(List_get(inner, 7)) * ct->alphaMultiplier) + ct->alphaOffset);
	return dst;
	return NULL;
}

Transform *DisplayObject_get_transform(DisplayObject *self)
{
	AS3_SELF(self);
	return Transform_new(self);
	return NULL;
}

void DisplayObject_set_transform(DisplayObject *self, Transform *t)
{
	Matrix *m = NULL;
	ColorTransform *c = NULL;
	Transform *tr = NULL;
	AS3_SELF(self);
	m = Transform_get_matrix(t);
	c = Transform_get_colorTransform(t);
	tr = Transform_new(self);
	Transform_set_matrix(tr, m);
	Transform_set_colorTransform(tr, c);
}

/* BitmapData.draw(this, matrix, colorTransform): the object's content and children through */
/* matrix; its own x, y, scale, rotation, alpha and visible are not used (Flash) */
void DisplayObject_drawOnto(DisplayObject *self, BitmapData *target, bool hasMatrix, Matrix *matrix, bool hasColorTransform, ColorTransform *colorTransform, const char *blendMode, Rectangle *clipRect, bool smoothing)
{
	Matrix *m = NULL;
	ColorTransform *ct = NULL;
	BitmapData *layer = NULL;
	AS3_SELF(self);
	m = (((hasMatrix && (matrix != NULL))) ? matrix : DisplayObject_IDENTITY_MX);
	ct = (((hasColorTransform && (colorTransform != NULL))) ? colorTransform : NULL);
	if ((((blendMode == NULL) || as3_streq(blendMode, "normal"))) && (clipRect == NULL)) {
		V_DisplayObject_renderTree(self, target, m, ct);
		return;
	}
	/* a blend mode or a clip (they were dropped: audit GFX-03, 2026-11-25): the object drawn into a */
	/* clear layer of the target's size, the layer drawn onto the target with them */
	layer = BitmapData_new(target->width, target->height, true, 0);
	V_DisplayObject_renderTree(self, layer, m, ct);
	BitmapData_draw((BitmapData *)target, (const BitmapData *)layer, NULL, NULL, blendMode, (const Rectangle *)clipRect, smoothing);
	BitmapData_dispose((BitmapData *)layer);
}

bool DisplayObject_hitTestObject(DisplayObject *self, DisplayObject *obj)
{
	Number al = NAN;
	Number at = NAN;
	Number ar = NAN;
	Number ab = NAN;
	AS3_SELF(self);
	if (obj == NULL) {
		return false;
	}
	DisplayObject_concatenatedNow((DisplayObject *)self);
	if (!(DisplayObject_boundsMeasure((DisplayObject *)self, 0, DisplayObject_cA, DisplayObject_cB, DisplayObject_cC, DisplayObject_cD, DisplayObject_cX, DisplayObject_cY))) {
		return false;
	}
	al = DisplayObject_measL;
	at = DisplayObject_measT;
	ar = DisplayObject_measR;
	ab = DisplayObject_measB;
	DisplayObject_concatenatedNow((DisplayObject *)obj);
	if (!(DisplayObject_boundsMeasure((DisplayObject *)obj, 0, DisplayObject_cA, DisplayObject_cB, DisplayObject_cC, DisplayObject_cD, DisplayObject_cX, DisplayObject_cY))) {
		return false;
	}
	return ((((al < DisplayObject_measR) && (DisplayObject_measL < ar)) && (at < DisplayObject_measB)) && (DisplayObject_measT < ab));
	return false;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void DisplayObject_fields(DisplayObject *self)
{
	self->x = 0;
	self->y = 0;
	self->scaleX = 1;
	self->scaleY = 1;
	self->alpha = 1;
	self->visible = true;
	self->cacheAsBitmap = false;
	self->_maskLayer = false;
	self->_rotation = 0;
	self->_rotCos = 1;
	self->_rotSin = 0;
	self->_skew = false;
	self->_ma = 1;
	self->_mb = 0;
	self->_mc = 0;
	self->_md = 1;
	AS3_STORE_FIELD(const char *, self, self->blendMode, "normal");
	AS3_STORE_FIELD(As3List *, self, self->filters, List_new());
	self->opaqueBackground = ANY_NULL;
	self->accessibilityProperties = ANY_NULL;
	self->z = 0;
	self->scaleZ = 1;
	self->rotationX = 0;
	self->rotationY = 0;
	self->rotationZ = 0;
	self->_clipMade = NAN;
	self->_clipSeen = NAN;
	self->_clipStill = 0;
	self->_clipFrame = (-1);
	self->_filterKey = NAN;
	self->_filterW = 0;
	self->_filterH = 0;
	self->_filterOffX = 0;
	self->_filterOffY = 0;
	self->_filterFrame = (-1);
	self->_cacheMa = 0;
	self->_cacheMb = 0;
	self->_cacheMc = 0;
	self->_cacheMd = 0;
	self->_cacheMtx = 0;
	self->_cacheMty = 0;
	self->_cacheHasM = false;
	self->_cacheFrame = (-1);
}

bool DisplayObject_inited;
void DisplayObject_static_init(void)
{
	if (DisplayObject_inited)
		return;
	DisplayObject_inited = true;
	EventDispatcher_static_init();
	DisplayObject__broadcast = any_obj(Dict_new());
	DisplayObject__broadcastWeak = any_obj(Dict_new());
	DisplayObject__rMPool = List_new();
	DisplayObject__rCTPool = List_new();
	DisplayObject__scratchMx = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix));
	DisplayObject__rootMx = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix));
	DisplayObject__scratchLmMx = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix));
	DisplayObject_IDENTITY_MX = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix));
	DisplayObject__scratchRect = Rectangle_alloc(0, 0, 0, 0);
	DisplayObject__scratchPt = Point_alloc(0, 0);
	DisplayObject__gM = LIST(any_num(1), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0));
	DisplayObject__gCT = LIST(any_num(1), any_num(1), any_num(1), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0));
	DisplayObject_layerPool = List_new();
	DisplayObject_bakeBudget = DisplayObject_BAKES_PER_FRAME;
	DisplayObject__cutPool = List_new();
	DisplayObject_IDENTITY_CT = LIST(any_num(1), any_num(1), any_num(1), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0));
}
