/* flash/display/Bitmap.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Bitmap_gvt = {
	.DisplayObject_contentRect = (void *)Bitmap_contentRect,
	.DisplayObject_contentBox = (void *)Bitmap_contentBox,
	.DisplayObject_renderContent = (void *)Bitmap_renderContent,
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
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef Bitmap_gcRefs[] = {
	{(uint16_t)offsetof(Bitmap, _listeners), 1},
	{(uint16_t)offsetof(Bitmap, _dispatchTarget), 1},
	{(uint16_t)offsetof(Bitmap, name), 0},
	{(uint16_t)offsetof(Bitmap, _mask), 0},
	{(uint16_t)offsetof(Bitmap, _maskOwner), 0},
	{(uint16_t)offsetof(Bitmap, _parent), 0},
	{(uint16_t)offsetof(Bitmap, loadedBy), 0},
	{(uint16_t)offsetof(Bitmap, blendMode), 0},
	{(uint16_t)offsetof(Bitmap, filters), 0},
	{(uint16_t)offsetof(Bitmap, scrollRect), 0},
	{(uint16_t)offsetof(Bitmap, opaqueBackground), 1},
	{(uint16_t)offsetof(Bitmap, accessibilityProperties), 1},
	{(uint16_t)offsetof(Bitmap, scale9Grid), 0},
	{(uint16_t)offsetof(Bitmap, _cacheBd), 0},
	{(uint16_t)offsetof(Bitmap, _cacheM), 0},
	{(uint16_t)offsetof(Bitmap, _ct), 0},
	{(uint16_t)offsetof(Bitmap, bitmapData), 0},
	{(uint16_t)offsetof(Bitmap, pixelSnapping), 0},
};
const As3Class Bitmap_class = {
	"Bitmap", &DisplayObject_class, NULL,
	.gvt = &Bitmap_gvt,
	.gcRefs = Bitmap_gcRefs,
	.gcRefCount = 18,
};

Bitmap *Bitmap_new(BitmapData *bitmapData, const char *pixelSnapping, bool smoothing)
{
	if (!Bitmap_inited)
		Bitmap_static_init();
	Bitmap *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Bitmap_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	Bitmap_fields((Bitmap *)self);
	Bitmap_ctor(self, bitmapData, pixelSnapping, smoothing);
	return self;
}

void Bitmap_ctor(Bitmap *self, BitmapData *bitmapData, const char *pixelSnapping, bool smoothing)
{
	SUPER(DisplayObject_ctor((DisplayObject *)self));
	AS3_STORE_FIELD(BitmapData *, self, self->bitmapData, bitmapData);
	AS3_STORE_FIELD(const char *, self, self->pixelSnapping, pixelSnapping);
	self->smoothing = smoothing;
	if (bitmapData != NULL) {
		GraphicsRaster_stageBitmap(bitmapData);
	}
}

As3List *Bitmap_contentRect(Bitmap *self)
{
	AS3_SELF(self);
	return ((self->bitmapData == NULL) ? NULL : LIST(any_num(0), any_num(0), any_num(self->bitmapData->width), any_num(self->bitmapData->height)));
	return NULL;
}

/* contentRect without its Array (bounds are asked every frame; audit SINIR_METIN_SES, 2026-11-26) */
bool Bitmap_contentBox(Bitmap *self)
{
	AS3_SELF(self);
	if (self->bitmapData == NULL) {
		return false;
	}
	DisplayObject_boxL = 0;
	DisplayObject_boxT = 0;
	DisplayObject_boxR = self->bitmapData->width;
	DisplayObject_boxB = self->bitmapData->height;
	return true;
	return false;
}

void Bitmap_renderContent(Bitmap *self, BitmapData *target, As3List *m, As3List *ct)
{
	bool plain = false;
	Matrix *mx = NULL;
	const BitmapData *_t1;
	const Matrix *_t2;
	const char *_t3;
	const BitmapData *_t4;
	const Matrix *_t5;
	const ColorTransform *_t6;
	const char *_t7;
	AS3_SELF(self);
	if (self->bitmapData == NULL) {
		return;
	}
	plain = (((((((any_eq(List_get(ct, 0), any_num(1)) && any_eq(List_get(ct, 1), any_num(1))) && any_eq(List_get(ct, 2), any_num(1))) && any_eq(List_get(ct, 3), any_num(1))) && any_eq(List_get(ct, 4), any_num(0))) && any_eq(List_get(ct, 5), any_num(0))) && any_eq(List_get(ct, 6), any_num(0))) && any_eq(List_get(ct, 7), any_num(0)));
	mx = as3_copy((Matrix[]){{any_to_num(List_get(m, 0)), any_to_num(List_get(m, 1)), any_to_num(List_get(m, 2)), any_to_num(List_get(m, 3)), any_to_num(List_get(m, 4)), any_to_num(List_get(m, 5))}}, sizeof(Matrix));
	if (plain) {
		_t1 = (const BitmapData *)self->bitmapData, _t2 = (const Matrix *)mx, _t3 = DisplayObject_drawBlend((DisplayObject *)self), BitmapData_draw((BitmapData *)target, _t1, _t2, NULL, _t3, NULL, self->smoothing);
	} else {
		_t4 = (const BitmapData *)self->bitmapData, _t5 = (const Matrix *)mx, _t6 = (const ColorTransform *)as3_copy((ColorTransform[]){{any_to_num(List_get(ct, 0)), any_to_num(List_get(ct, 1)), any_to_num(List_get(ct, 2)), any_to_num(List_get(ct, 3)), any_to_num(List_get(ct, 4)), any_to_num(List_get(ct, 5)), any_to_num(List_get(ct, 6)), any_to_num(List_get(ct, 7))}}, sizeof(ColorTransform)), _t7 = DisplayObject_drawBlend((DisplayObject *)self), BitmapData_draw((BitmapData *)target, _t4, _t5, _t6, _t7, NULL, self->smoothing);
	}
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Bitmap_fields(Bitmap *self)
{
}

bool Bitmap_inited;
void Bitmap_static_init(void)
{
	if (Bitmap_inited)
		return;
	Bitmap_inited = true;
	DisplayObject_static_init();
}
