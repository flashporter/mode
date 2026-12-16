/* org/flixel/FlxU.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class FlxU_class = {
	"FlxU", NULL, (void *(*)(void))FlxU_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

FlxU *FlxU_new(void)
{
	FlxU *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxU_class;
	FlxU_ctor(self);
	return self;
}

void FlxU_ctor(FlxU *self)
{
}

/**
 * Opens a web page in a new tab or window.
 * MUST be called from the UI thread or else badness.
 *
 * @param	URL		The address of the web page.
 */
void FlxU_openURL(const char *URL)
{
	URLRequest *_t1;
	_t1 = URLRequest_new(URL), pkgfn_navigateToURL_call(_t1, "_blank");
}

/**
 * Calculate the absolute value of a number.
 *
 * @param	Value	Any number.
 *
 * @return	The absolute value of that number.
 */
Number FlxU_abs(Number Value)
{
	return (((Value > 0)) ? Value : (-Value));
	return NAN;
}

/**
 * Round down to the next whole number. E.g. floor(1.7) == 1, and floor(-2.7) == -2.
 *
 * @param	Value	Any number.
 *
 * @return	The rounded value of that number.
 */
Number FlxU_floor(Number Value)
{
	Number number = NAN;
	number = AS3_INT(Value);
	return (((Value > 0)) ? (number) : ((((number != Value)) ? ((number - 1)) : (number))));
	return NAN;
}

/**
 * Round up to the next whole number.  E.g. ceil(1.3) == 2, and ceil(-2.3) == -3.
 *
 * @param	Value	Any number.
 *
 * @return	The rounded value of that number.
 */
Number FlxU_ceil(Number Value)
{
	Number number = NAN;
	number = AS3_INT(Value);
	return (((Value > 0)) ? ((((number != Value)) ? ((number + 1)) : (number))) : (number));
	return NAN;
}

/**
 * Round to the closest whole number. E.g. round(1.7) == 2, and round(-2.3) == -2.
 *
 * @param	Value	Any number.
 *
 * @return	The rounded value of that number.
 */
Number FlxU_round(Number Value)
{
	Number number = NAN;
	number = AS3_INT((Value + ((((Value > 0)) ? 0.5 : (-0.5)))));
	return (((Value > 0)) ? (number) : ((((number != Value)) ? ((number - 1)) : (number))));
	return NAN;
}

/**
 * Figure out which number is smaller.
 *
 * @param	Number1		Any number.
 * @param	Number2		Any number.
 *
 * @return	The smaller of the two numbers.
 */
Number FlxU_min(Number Number1, Number Number2)
{
	return (((Number1 <= Number2)) ? Number1 : Number2);
	return NAN;
}

/**
 * Figure out which number is larger.
 *
 * @param	Number1		Any number.
 * @param	Number2		Any number.
 *
 * @return	The larger of the two numbers.
 */
Number FlxU_max(Number Number1, Number Number2)
{
	return (((Number1 >= Number2)) ? Number1 : Number2);
	return NAN;
}

/**
 * Bound a number by a minimum and maximum.
 * Ensures that this number is no smaller than the minimum,
 * and no larger than the maximum.
 *
 * @param	Value	Any number.
 * @param	Min		Any number.
 * @param	Max		Any number.
 *
 * @return	The bounded value of the number.
 */
Number FlxU_bound(Number Value, Number Min, Number Max)
{
	Number lowerBound = NAN;
	lowerBound = (((Value < Min)) ? Min : Value);
	return (((lowerBound > Max)) ? Max : lowerBound);
	return NAN;
}

/**
 * Generates a random number based on the seed provided.
 *
 * @param	Seed	A number between 0 and 1, used to generate a predictable random number (very optional).
 *
 * @return	A <code>Number</code> between 0 and 1.
 */
Number FlxU_srand(Number Seed)
{
	return ((Number)(as3_mod((((Number)69621 * (AS3_INT((Seed * 0x7FFFFFFF))))), 0x7FFFFFFF)) / 0x7FFFFFFF);
	return NAN;
}

/**
 * Shuffles the entries in an array into a new random order.
 * <code>FlxG.shuffle()</code> is deterministic and safe for use with replays/recordings.
 * HOWEVER, <code>FlxU.shuffle()</code> is NOT deterministic and unsafe for use with replays/recordings.
 *
 * @param	A				A Flash <code>Array</code> object containing...stuff.
 * @param	HowManyTimes	How many swaps to perform during the shuffle operation.  Good rule of thumb is 2-4 times as many objects are in the list.
 *
 * @return	The same Flash <code>Array</code> object that you passed in in the first place.
 */
As3List *FlxU_shuffle(As3List *Objects, uint32_t HowManyTimes)
{
	uint32_t i = 0;
	uint32_t index1 = 0;
	uint32_t index2 = 0;
	Any object = ANY_NULL;
	i = 0;
	while (i < HowManyTimes) {
		index1 = AS3_UINT((Math_random() * AS3_NN(As3List *, Objects)->length));
		index2 = AS3_UINT((Math_random() * AS3_NN(As3List *, Objects)->length));
		object = List_get(Objects, (int32_t)(index2));
		List_set(Objects, (int32_t)(index2), List_get(Objects, (int32_t)(index1)));
		List_set(Objects, (int32_t)(index1), object);
		i++;
	}
	return Objects;
	return NULL;
}

/**
 * Fetch a random entry from the given array.
 * Will return null if random selection is missing, or array has no entries.
 * <code>FlxG.getRandom()</code> is deterministic and safe for use with replays/recordings.
 * HOWEVER, <code>FlxU.getRandom()</code> is NOT deterministic and unsafe for use with replays/recordings.
 *
 * @param	Objects		A Flash array of objects.
 * @param	StartIndex	Optional offset off the front of the array. Default value is 0, or the beginning of the array.
 * @param	Length		Optional restriction on the number of values you want to randomly select from.
 *
 * @return	The random object that was selected.
 */
Any FlxU_getRandom(As3List *Objects, uint32_t StartIndex, uint32_t Length)
{
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	int64_t _t3;
	if (Objects != NULL) {
		l = Length;
		if ((((int64_t)l == (int64_t)0)) || (((int64_t)l > (int64_t)((int64_t)(AS3_NN(As3List *, Objects)->length) - StartIndex)))) {
			l = (uint32_t)(((int64_t)(AS3_NN(As3List *, Objects)->length) - StartIndex));
		}
		if ((int64_t)l > (int64_t)0) {
			return (_t1 = Objects, _t3 = (_t2 = StartIndex, ((int64_t)_t2 + (AS3_UINT((Math_random() * l))))), List_get(_t1, (int32_t)(uint32_t)(_t3)));
		}
	}
	return any_obj(NULL);
	return ANY_NULL;
}

/**
 * Just grabs the current "ticks" or time in milliseconds that has passed since Flash Player started up.
 * Useful for finding out how long it takes to execute specific blocks of code.
 *
 * @return	A <code>uint</code> to be passed to <code>FlxU.endProfile()</code>.
 */
uint32_t FlxU_getTicks(void)
{
	return AS3_UINT(as3_getTimer());
	return 0;
}

/**
 * Takes two "ticks" timestamps and formats them into the number of seconds that passed as a String.
 * Useful for logging, debugging, the watch window, or whatever else.
 *
 * @param	StartTicks	The first timestamp from the system.
 * @param	EndTicks	The second timestamp from the system.
 *
 * @return	A <code>String</code> containing the formatted time elapsed information.
 */
const char *FlxU_formatTicks(uint32_t StartTicks, uint32_t EndTicks)
{
	return AS3_CAT(as3_num_str((((Number)(((int64_t)EndTicks - StartTicks)) / 1000))), "s");
	return NULL;
}

/**
 * Generate a Flash <code>uint</code> color from RGBA components.
 *
 * @param   Red     The red component, between 0 and 255.
 * @param   Green   The green component, between 0 and 255.
 * @param   Blue    The blue component, between 0 and 255.
 * @param   Alpha   How opaque the color should be, either between 0 and 1 or 0 and 255.
 *
 * @return  The color as a <code>uint</code>.
 */
uint32_t FlxU_makeColor(uint32_t Red, uint32_t Green, uint32_t Blue, Number Alpha)
{
	return AS3_UINT((((((int32_t)((uint32_t)((AS3_INT(((((Alpha > 1)) ? Alpha : ((Alpha * 255))))) & 0xFF)) << (24 & 31))) | ((int32_t)((uint32_t)(((int32_t)(Red) & 0xFF)) << (16 & 31)))) | ((int32_t)((uint32_t)(((int32_t)(Green) & 0xFF)) << (8 & 31)))) | (((int32_t)(Blue) & 0xFF))));
	return 0;
}

/**
 * Generate a Flash <code>uint</code> color from HSB components.
 *
 * @param	Hue			A number between 0 and 360, indicating position on a color strip or wheel.
 * @param	Saturation	A number between 0 and 1, indicating how colorful or gray the color should be.  0 is gray, 1 is vibrant.
 * @param	Brightness	A number between 0 and 1, indicating how bright the color should be.  0 is black, 1 is full bright.
 * @param   Alpha   	How opaque the color should be, either between 0 and 1 or 0 and 255.
 *
 * @return	The color as a <code>uint</code>.
 */
uint32_t FlxU_makeColorFromHSB(Number Hue, Number Saturation, Number Brightness, Number Alpha)
{
	Number red = NAN;
	Number green = NAN;
	Number blue = NAN;
	int32_t slice = 0;
	Number hf = NAN;
	Number aa = NAN;
	Number bb = NAN;
	Number cc = NAN;
	int32_t _t1;
	int32_t _t2;
	int32_t _t3;
	if (Saturation == 0.0) {
		red = Brightness;
		green = Brightness;
		blue = Brightness;
	} else {
		if (Hue == 360) {
			Hue = 0;
		}
		slice = AS3_INT(((Number)Hue / 60));
		hf = (((Number)Hue / 60) - slice);
		aa = (Brightness * ((1 - Saturation)));
		bb = (Brightness * ((1 - (Saturation * hf))));
		cc = (Brightness * ((1 - (Saturation * ((1.0 - hf))))));
		switch (slice) {
		case 0:
			red = Brightness;
			green = cc;
			blue = aa;
			break;
		case 1:
			red = bb;
			green = Brightness;
			blue = aa;
			break;
		case 2:
			red = aa;
			green = Brightness;
			blue = cc;
			break;
		case 3:
			red = aa;
			green = bb;
			blue = Brightness;
			break;
		case 4:
			red = cc;
			green = aa;
			blue = Brightness;
			break;
		case 5:
			red = Brightness;
			green = aa;
			blue = bb;
			break;
		default:
			red = 0;
			green = 0;
			blue = 0;
			break;
			;
		}
	}
	return AS3_UINT((_t3 = (_t2 = (_t1 = ((int32_t)((uint32_t)((AS3_INT(((((Alpha > 1)) ? Alpha : ((Alpha * 255))))) & 0xFF)) << (24 & 31))), (_t1 | ((int32_t)((uint32_t)(int32_t)(AS3_UINT((red * 255))) << (16 & 31))))), (_t2 | ((int32_t)((uint32_t)(int32_t)(AS3_UINT((green * 255))) << (8 & 31))))), (_t3 | (int32_t)(AS3_UINT((blue * 255))))));
	return 0;
}

/**
 * Loads an array with the RGBA values of a Flash <code>uint</code> color.
 * RGB values are stored 0-255.  Alpha is stored as a floating point number between 0 and 1.
 *
 * @param	Color	The color you want to break into components.
 * @param	Results	An optional parameter, allows you to use an array that already exists in memory to store the result.
 *
 * @return	An <code>Array</code> object containing the Red, Green, Blue and Alpha values of the given color.
 */
As3List *FlxU_getRGBA(uint32_t Color, As3List *Results)
{
	As3List *_t1;
	Number _t2;
	if (Results == NULL) {
		Results = List_new();
	}
	List_set(Results, 0, any_num(((AS3_SAR((int32_t)(Color), 16)) & 0xFF)));
	List_set(Results, 1, any_num(((AS3_SAR((int32_t)(Color), 8)) & 0xFF)));
	List_set(Results, 2, any_num(((int32_t)(Color) & 0xFF)));
	_t1 = Results, _t2 = ((Number)((AS3_SAR((int32_t)(Color), 24)) & 0xFF) / 255), List_set(_t1, 3, any_num(_t2));
	return Results;
	return NULL;
}

/**
 * Loads an array with the HSB values of a Flash <code>uint</code> color.
 * Hue is a value between 0 and 360.  Saturation, Brightness and Alpha
 * are as floating point numbers between 0 and 1.
 *
 * @param	Color	The color you want to break into components.
 * @param	Results	An optional parameter, allows you to use an array that already exists in memory to store the result.
 *
 * @return	An <code>Array</code> object containing the Red, Green, Blue and Alpha values of the given color.
 */
As3List *FlxU_getHSB(uint32_t Color, As3List *Results)
{
	Number red = NAN;
	Number green = NAN;
	Number blue = NAN;
	Number m = NAN;
	Number dmax = NAN;
	Number dmin = NAN;
	Number range = NAN;
	As3List *_t1;
	Number _t2;
	if (Results == NULL) {
		Results = List_new();
	}
	red = ((Number)((AS3_SAR((int32_t)(Color), 16)) & 0xFF) / 255);
	green = ((Number)((AS3_SAR((int32_t)(Color), 8)) & 0xFF) / 255);
	blue = ((Number)((int32_t)((Color)) & 0xFF) / 255);
	m = (((red > green)) ? red : green);
	dmax = (((m > blue)) ? m : blue);
	m = (((red > green)) ? green : red);
	dmin = (((m > blue)) ? blue : m);
	range = (dmax - dmin);
	List_set(Results, 2, any_num(dmax));
	List_set(Results, 1, any_num(0));
	List_set(Results, 0, any_num(0));
	if (dmax != 0) {
		List_set(Results, 1, any_num(((Number)range / dmax)));
	}
	if (!any_eq(List_get(Results, 1), any_num(0))) {
		if (red == dmax) {
			List_set(Results, 0, any_num(((Number)((green - blue)) / range)));
		} else if (green == dmax) {
			List_set(Results, 0, any_num((2 + ((Number)((blue - red)) / range))));
		} else if (blue == dmax) {
			List_set(Results, 0, any_num((4 + ((Number)((red - green)) / range))));
		}
		List_set(Results, 0, any_num((any_to_num(List_get(Results, 0)) * 60)));
		if (any_to_num(List_get(Results, 0)) < 0) {
			List_set(Results, 0, any_add(List_get(Results, 0), any_num(360)));
		}
	}
	_t1 = Results, _t2 = ((Number)((AS3_SAR((int32_t)(Color), 24)) & 0xFF) / 255), List_set(_t1, 3, any_num(_t2));
	return Results;
	return NULL;
}

/**
 * Format seconds as minutes with a colon, an optionally with milliseconds too.
 *
 * @param	Seconds		The number of seconds (for example, time remaining, time spent, etc).
 * @param	ShowMS		Whether to show milliseconds after a "." as well.  Default value is false.
 *
 * @return	A nicely formatted <code>String</code>, like "1:03".
 */
const char *FlxU_formatTime(Number Seconds, bool ShowMS)
{
	const char *timeString = NULL;
	int32_t timeStringHelper = 0;
	As3StrOwn timeString_own = {0};
	Number _t1;
	timeString = AS3_CAT(as3_num_str(AS3_INT(((Number)Seconds / 60))), ":");
	timeStringHelper = AS3_INT(as3_mod(AS3_INT(Seconds), 60));
	if (timeStringHelper < 10) {
		timeString = AS3_CAT_OWN(&timeString_own, timeString, "0");
	}
	timeString = AS3_CAT_OWN(&timeString_own, as3_str_or_empty(timeString), as3_num_str(timeStringHelper));
	if (ShowMS) {
		timeString = AS3_CAT_OWN(&timeString_own, timeString, ".");
		timeStringHelper = AS3_INT((((_t1 = Seconds, (_t1 - AS3_INT(Seconds)))) * 100));
		if (timeStringHelper < 10) {
			timeString = AS3_CAT_OWN(&timeString_own, timeString, "0");
		}
		timeString = AS3_CAT_OWN(&timeString_own, as3_str_or_empty(timeString), as3_num_str(timeStringHelper));
	}
	return timeString;
	return NULL;
}

/**
 * Generate a comma-separated string from an array.
 * Especially useful for tracing or other debug output.
 *
 * @param	AnyArray	Any <code>Array</code> object.
 *
 * @return	A comma-separated <code>String</code> containing the <code>.toString()</code> output of each element in the array.
 */
const char *FlxU_formatArray(As3List *AnyArray)
{
	const char *string = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	As3StrOwn string_own = {0};
	if (((AnyArray == NULL)) || (((int64_t)(AS3_NN(As3List *, AnyArray)->length) <= (int64_t)0))) {
		return "";
	}
	string = any_to_str(List_get(AnyArray, 0));
	i = 0;
	l = AS3_NN(As3List *, AnyArray)->length;
	while (i < l) {
		string = AS3_CAT_OWN(&string_own, string, AS3_CAT(", ", any_to_str((_t1 = AnyArray, _t2 = i++, List_get(_t1, (int32_t)(_t2))))));
	}
	return string;
	return NULL;
}

/**
 * Automatically commas and decimals in the right places for displaying money amounts.
 * Does not include a dollar sign or anything, so doesn't really do much
 * if you call say <code>var results:String = FlxU.formatMoney(10,false);</code>
 * However, very handy for displaying large sums or decimal money values.
 *
 * @param	Amount			How much moneys (in dollars, or the equivalent "main" currency - i.e. not cents).
 * @param	ShowDecimal		Whether to show the decimals/cents component. Default value is true.
 * @param	EnglishStyle	Major quantities (thousands, millions, etc) separated by commas, and decimal by a period.  Default value is true.
 *
 * @return	A nicely formatted <code>String</code>.  Does not include a dollar sign or anything!
 */
const char *FlxU_formatMoney(Number Amount, bool ShowDecimal, bool EnglishStyle)
{
	int32_t helper = 0;
	int32_t amount = 0;
	const char *string = NULL;
	const char *comma = NULL;
	const char *zeroes = NULL;
	int32_t _t1;
	int32_t _t2;
	amount = AS3_INT(Amount);
	string = "";
	comma = "";
	zeroes = "";
	while (amount > 0) {
		if (((as3_strlen(AS3_NN(const char *, string)) > 0)) && (as3_strlen(AS3_NN(const char *, comma)) <= 0)) {
			if (EnglishStyle) {
				comma = ",";
			} else {
				comma = ".";
			}
		}
		zeroes = "";
		helper = AS3_INT((_t1 = amount, (_t1 - ((Number)(AS3_INT(((Number)amount / 1000))) * 1000))));
		amount = AS3_INT(((Number)amount / 1000));
		if (amount > 0) {
			if (helper < 100) {
				zeroes = AS3_CAT(zeroes, "0");
			}
			if (helper < 10) {
				zeroes = AS3_CAT(zeroes, "0");
			}
		}
		string = AS3_CAT(as3_str_or_empty(zeroes), as3_num_str(helper), comma, string);
	}
	if (ShowDecimal) {
		amount = AS3_INT((_t2 = AS3_INT((Amount * 100)), (_t2 - (((Number)(AS3_INT(Amount)) * 100)))));
		string = AS3_CAT(string, AS3_CAT(as3_str_or_empty(((EnglishStyle ? "." : ","))), as3_num_str(amount)));
		if (amount < 10) {
			string = AS3_CAT(string, "0");
		}
	}
	return string;
	return NULL;
}

/**
 * Get the <code>String</code> name of any <code>Object</code>.
 *
 * @param	Obj		The <code>Object</code> object in question.
 * @param	Simple	Returns only the class name, not the package or packages.
 *
 * @return	The name of the <code>Class</code> as a <code>String</code> object.
 */
const char *FlxU_getClassName(Any Obj, bool Simple)
{
	const char *string = NULL;
	string = any_className(Obj);
	string = as3_str_replace(AS3_NN(const char *, string), any_str("::"), any_str("."));
	if (Simple) {
		string = as3_str_substr(AS3_NN(const char *, string), (Number)(((int64_t)(as3_str_lastIndexOf(AS3_NN(const char *, string), ".", 0x7fffffff)) + 1)), 0x7fffffff);
	}
	return string;
	return NULL;
}

/**
 * Check to see if two objects have the same class name.
 *
 * @param	Object1		The first object you want to check.
 * @param	Object2		The second object you want to check.
 *
 * @return	Whether they have the same class name or not.
 */
bool FlxU_compareClassNames(Any Object1, Any Object2)
{
	return as3_streq(any_className(Object1), any_className(Object2));
	return false;
}

/**
 * Look up a <code>Class</code> object by its string name.
 *
 * @param	Name	The <code>String</code> name of the <code>Class</code> you are interested in.
 *
 * @return	A <code>Class</code> object.
 */
const void *FlxU_getClass(const char *Name)
{
	Any _t1;
	return ((_t1 = any_classref(as3_getDefinitionByName(Name))), _t1.tag == ANY_T_CLASS ? any_to_classref(_t1) : NULL);
	return NULL;
}

/**
 * A tween-like function that takes a starting velocity
 * and some other factors and returns an altered velocity.
 *
 * @param	Velocity		Any component of velocity (e.g. 20).
 * @param	Acceleration	Rate at which the velocity is changing.
 * @param	Drag			Really kind of a deceleration, this is how much the velocity changes if Acceleration is not set.
 * @param	Max				An absolute value cap for the velocity.
 *
 * @return	The altered Velocity value.
 */
Number FlxU_computeVelocity(Number Velocity, Number Acceleration, Number Drag, Number Max)
{
	Number drag = NAN;
	if (Acceleration != 0) {
		Velocity += (Acceleration * FlxG_elapsed);
	} else if (Drag != 0) {
		drag = (Drag * FlxG_elapsed);
		if ((Velocity - drag) > 0) {
			Velocity = (Velocity - drag);
		} else if ((Velocity + drag) < 0) {
			Velocity += drag;
		} else {
			Velocity = 0;
		}
	}
	if (((Velocity != 0)) && ((Max != 10000))) {
		if (Velocity > Max) {
			Velocity = Max;
		} else if (Velocity < (-Max)) {
			Velocity = (-Max);
		}
	}
	return Velocity;
	return NAN;
}

/* *** NOTE: THESE LAST THREE FUNCTIONS REQUIRE FLXPOINT *** // */
/**
 * Rotates a point in 2D space around another point by the given angle.
 *
 * @param	X		The X coordinate of the point you want to rotate.
 * @param	Y		The Y coordinate of the point you want to rotate.
 * @param	PivotX	The X coordinate of the point you want to rotate around.
 * @param	PivotY	The Y coordinate of the point you want to rotate around.
 * @param	Angle	Rotate the point by this many degrees.
 * @param	Point	Optional <code>FlxPoint</code> to store the results in.
 *
 * @return	A <code>FlxPoint</code> containing the coordinates of the rotated point.
 */
FlxPoint *FlxU_rotatePoint(Number X, Number Y, Number PivotX, Number PivotY, Number Angle, FlxPoint *Point)
{
	Number sin_ = NAN;
	Number cos_ = NAN;
	Number radians = NAN;
	Number dx = NAN;
	Number dy = NAN;
	sin_ = 0;
	cos_ = 0;
	radians = (Angle * (-0.017453293));
	while (radians < (-3.14159265)) {
		radians += 6.28318531;
	}
	while (radians > 3.14159265) {
		radians = (radians - 6.28318531);
	}
	if (radians < 0) {
		sin_ = ((1.27323954 * radians) + ((.405284735 * radians) * radians));
		if (sin_ < 0) {
			sin_ = ((.225 * (((sin_ * (-sin_)) - sin_))) + sin_);
		} else {
			sin_ = ((.225 * (((sin_ * sin_) - sin_))) + sin_);
		}
	} else {
		sin_ = ((1.27323954 * radians) - ((0.405284735 * radians) * radians));
		if (sin_ < 0) {
			sin_ = ((.225 * (((sin_ * (-sin_)) - sin_))) + sin_);
		} else {
			sin_ = ((.225 * (((sin_ * sin_) - sin_))) + sin_);
		}
	}
	radians += 1.57079632;
	if (radians > 3.14159265) {
		radians = (radians - 6.28318531);
	}
	if (radians < 0) {
		cos_ = ((1.27323954 * radians) + ((0.405284735 * radians) * radians));
		if (cos_ < 0) {
			cos_ = ((.225 * (((cos_ * (-cos_)) - cos_))) + cos_);
		} else {
			cos_ = ((.225 * (((cos_ * cos_) - cos_))) + cos_);
		}
	} else {
		cos_ = ((1.27323954 * radians) - ((0.405284735 * radians) * radians));
		if (cos_ < 0) {
			cos_ = ((.225 * (((cos_ * (-cos_)) - cos_))) + cos_);
		} else {
			cos_ = ((.225 * (((cos_ * cos_) - cos_))) + cos_);
		}
	}
	dx = (X - PivotX);
	dy = (PivotY + Y);
	/* Y axis is inverted in flash, normally this would be a subtract operation */
	if (Point == NULL) {
		Point = FlxPoint_new(0, 0);
	}
	AS3_NN(FlxPoint *, Point)->x = ((PivotX + (cos_ * dx)) - (sin_ * dy));
	AS3_NN(FlxPoint *, Point)->y = ((PivotY - (sin_ * dx)) - (cos_ * dy));
	return Point;
	return NULL;
}

/**
 * Calculates the angle between two points.  0 degrees points straight up.
 *
 * @param	Point1		The X coordinate of the point.
 * @param	Point2		The Y coordinate of the point.
 *
 * @return	The angle in degrees, between -180 and 180.
 */
Number FlxU_getAngle(FlxPoint *Point1, FlxPoint *Point2)
{
	Number x = NAN;
	Number y = NAN;
	Number c1 = NAN;
	Number c2 = NAN;
	Number ay = NAN;
	Number angle = NAN;
	x = (AS3_NN(FlxPoint *, Point2)->x - AS3_NN(FlxPoint *, Point1)->x);
	y = (AS3_NN(FlxPoint *, Point2)->y - AS3_NN(FlxPoint *, Point1)->y);
	if (((x == 0)) && ((y == 0))) {
		return 0;
	}
	c1 = (3.14159265 * 0.25);
	c2 = (3 * c1);
	ay = (((y < 0)) ? (-y) : y);
	angle = 0;
	if (x >= 0) {
		angle = (c1 - (c1 * (((Number)((x - ay)) / ((x + ay))))));
	} else {
		angle = (c2 - (c1 * (((Number)((x + ay)) / ((ay - x))))));
	}
	angle = (((((y < 0)) ? (-angle) : angle)) * 57.2957796);
	if (angle > 90) {
		angle = (angle - 270);
	} else {
		angle += 90;
	}
	return angle;
	return NAN;
}

/**
 * Calculate the distance between two points.
 *
 * @param Point1	A <code>FlxPoint</code> object referring to the first location.
 * @param Point2	A <code>FlxPoint</code> object referring to the second location.
 *
 * @return	The distance between the two points as a floating point <code>Number</code> object.
 */
Number FlxU_getDistance(FlxPoint *Point1, FlxPoint *Point2)
{
	Number dx = NAN;
	Number dy = NAN;
	dx = (AS3_NN(FlxPoint *, Point1)->x - AS3_NN(FlxPoint *, Point2)->x);
	dy = (AS3_NN(FlxPoint *, Point1)->y - AS3_NN(FlxPoint *, Point2)->y);
	return Math_sqrt(((dx * dx) + (dy * dy)));
	return NAN;
}

void FlxU_static_init(void)
{
}
