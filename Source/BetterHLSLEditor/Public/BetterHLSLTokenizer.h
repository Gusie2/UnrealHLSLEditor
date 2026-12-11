#pragma once

enum class EValueType
{
	Bool,
	Half,
	Float,
	Double,
	Uint, // Also includes 'dword' types, since they are actually the same type
	Int,
	String,

	// Functions only
	Void, // Absence of a return value
	Input // Determined by function input (e.g. in `abs()`)
};

enum class EValueFormat
{
	Scalar, // Single value
	Vector, // 1-dimensional array
	Matrix, // 2-dimensional array

	// Functions only
	Input, // Determined by function input
};

// Describes one type
struct FType
{
	// Scalar constructor
	explicit FType(const EValueType& ValueType) : ValueType(ValueType), Format(EValueFormat::Scalar), Width(1),
	                                              Height(1)
	{
	}

	// Vector constructor
	FType(const EValueType& ValueType, const int& Size) : ValueType(ValueType), Format(EValueFormat::Vector),
	                                                      Width(Size), Height(1)
	{
	}

	// Matrix constructor
	FType(const EValueType& ValueType, const int& Width, const int& Height) : ValueType(ValueType),
	                                                                          Format(EValueFormat::Matrix),
	                                                                          Width(Width), Height(Height)
	{
	}

	FType(const EValueType& ValueType, const EValueFormat& Format, const int& Width = 1, const int& Height = 1) :
		ValueType(ValueType), Format(Format), Width(Width), Height(Height)
	{
	}

	EValueType ValueType;
	EValueFormat Format;
	int Width;
	// For scalars this is always 1, for vectors this is the length of the vector, for matrices this is the first size component
	int Height; // For scalars and vectors this is always 1, for matrices this is the second size component

	bool operator==(const FType& OtherType) const
	{
		return ValueType == OtherType.ValueType
			&& Width == OtherType.Width
			&& Height == OtherType.Height;
	}
};

#pragma region HLSL Concepts
struct FError;
class FBetterHLSLEditorWindow;
// Miscellaneous keywords
const TArray<const TCHAR*> HlslKeywords = TArray(
	{
		TEXT("volatile"),
		TEXT("unorm"),
		TEXT("true"),
		TEXT("static"),
		TEXT("snorm"),
		TEXT("row_major"),
		TEXT("register"),
		TEXT("precise"),
		TEXT("packoffset"),
		TEXT("false"),
		TEXT("const"),
		TEXT("column_major"),
	}
);

const TArray<const TCHAR*> CustomKeywords = TArray(
	{
		TEXT("in"),
		TEXT("out"),
		TEXT("inout"),
	}
);

// HLSL built-in functions
// *Map filled in by Claude using the enums and structs defined by me*
const TMap<FString, FType> HlslFunctions = TMap<FString, FType>(
	{
		{TEXT("abort"), FType(EValueType::Void)},
		{TEXT("abs"), FType(EValueType::Input, EValueFormat::Input)},
		{TEXT("acos"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("all"), FType(EValueType::Bool)},
		{TEXT("AllMemoryBarrier"), FType(EValueType::Void)},
		{TEXT("AllMemoryBarrierWithGroupSync"), FType(EValueType::Void)},
		{TEXT("any"), FType(EValueType::Bool)},
		{TEXT("asdouble"), FType(EValueType::Double)},
		{TEXT("asfloat"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("asin"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("asint"), FType(EValueType::Int, EValueFormat::Input)},
		{TEXT("asuint"), FType(EValueType::Uint, EValueFormat::Input)},
		{TEXT("atan"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("atan2"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("ceil"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("CheckAccessFullyMapped"), FType(EValueType::Bool)},
		{TEXT("clamp"), FType(EValueType::Input, EValueFormat::Input)},
		{TEXT("clip"), FType(EValueType::Void)},
		{TEXT("cos"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("cosh"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("countbits"), FType(EValueType::Uint, EValueFormat::Input)},
		{TEXT("cross"), FType(EValueType::Float, 3)},
		{TEXT("D3DCOLORtoUBYTE4"), FType(EValueType::Int, 4)},
		{TEXT("ddx"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("ddx_coarse"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("ddx_fine"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("ddy"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("ddy_coarse"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("ddy_fine"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("degrees"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("determinant"), FType(EValueType::Float)},
		{TEXT("DeviceMemoryBarrier"), FType(EValueType::Void)},
		{TEXT("DeviceMemoryBarrierWithGroupSync"), FType(EValueType::Void)},
		{TEXT("distance"), FType(EValueType::Float)},
		{TEXT("dot"), FType(EValueType::Input, EValueFormat::Scalar)},
		{TEXT("dst"), FType(EValueType::Float, 4)},
		{TEXT("errorf"), FType(EValueType::Void)},
		{TEXT("EvaluateAttributeCentroid"), FType(EValueType::Input, EValueFormat::Input)},
		{TEXT("EvaluateAttributeAtSample"), FType(EValueType::Input, EValueFormat::Input)},
		{TEXT("EvaluateAttributeSnapped"), FType(EValueType::Input, EValueFormat::Input)},
		{TEXT("exp"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("exp2"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("f16tof32"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("f32tof16"), FType(EValueType::Uint, EValueFormat::Input)},
		{TEXT("faceforward"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("firstbithigh"), FType(EValueType::Uint, EValueFormat::Input)},
		{TEXT("firstbitlow"), FType(EValueType::Uint, EValueFormat::Input)},
		{TEXT("floor"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("fma"), FType(EValueType::Double, EValueFormat::Input)},
		{TEXT("fmod"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("frac"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("frexp"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("fwidth"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("GetRenderTargetSampleCount"), FType(EValueType::Uint)},
		{TEXT("GetRenderTargetSamplePosition"), FType(EValueType::Float, 2)},
		{TEXT("GroupMemoryBarrier"), FType(EValueType::Void)},
		{TEXT("GroupMemoryBarrierWithGroupSync"), FType(EValueType::Void)},
		{TEXT("InterlockedAdd"), FType(EValueType::Void)},
		{TEXT("InterlockedAnd"), FType(EValueType::Void)},
		{TEXT("InterlockedCompareExchange"), FType(EValueType::Void)},
		{TEXT("InterlockedCompareStore"), FType(EValueType::Void)},
		{TEXT("InterlockedExchange"), FType(EValueType::Void)},
		{TEXT("InterlockedMax"), FType(EValueType::Void)},
		{TEXT("InterlockedMin"), FType(EValueType::Void)},
		{TEXT("InterlockedOr"), FType(EValueType::Void)},
		{TEXT("InterlockedXor"), FType(EValueType::Void)},
		{TEXT("isfinite"), FType(EValueType::Bool, EValueFormat::Input)},
		{TEXT("isinf"), FType(EValueType::Bool, EValueFormat::Input)},
		{TEXT("isnan"), FType(EValueType::Bool, EValueFormat::Input)},
		{TEXT("ldexp"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("length"), FType(EValueType::Float)},
		{TEXT("lerp"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("lit"), FType(EValueType::Float, 4)},
		{TEXT("log"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("log10"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("log2"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("mad"), FType(EValueType::Input, EValueFormat::Input)},
		{TEXT("max"), FType(EValueType::Input, EValueFormat::Input)},
		{TEXT("min"), FType(EValueType::Input, EValueFormat::Input)},
		{TEXT("modf"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("msad4"), FType(EValueType::Uint, 4)},
		{TEXT("mul"), FType(EValueType::Input, EValueFormat::Input)}, // Format depends on operand shapes
		{TEXT("noise"), FType(EValueType::Float)},
		{TEXT("normalize"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("pow"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("printf"), FType(EValueType::Void)},
		{TEXT("Process2DQuadTessFactorsAvg"), FType(EValueType::Void)},
		{TEXT("Process2DQuadTessFactorsMax"), FType(EValueType::Void)},
		{TEXT("Process2DQuadTessFactorsMin"), FType(EValueType::Void)},
		{TEXT("ProcessIsolineTessFactors"), FType(EValueType::Void)},
		{TEXT("ProcessQuadTessFactorsAvg"), FType(EValueType::Void)},
		{TEXT("ProcessQuadTessFactorsMax"), FType(EValueType::Void)},
		{TEXT("ProcessQuadTessFactorsMin"), FType(EValueType::Void)},
		{TEXT("ProcessTriTessFactorsAvg"), FType(EValueType::Void)},
		{TEXT("ProcessTriTessFactorsMax"), FType(EValueType::Void)},
		{TEXT("ProcessTriTessFactorsMin"), FType(EValueType::Void)},
		{TEXT("radians"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("rcp"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("reflect"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("refract"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("reversebits"), FType(EValueType::Uint, EValueFormat::Input)},
		{TEXT("round"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("rsqrt"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("saturate"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("sign"), FType(EValueType::Int, EValueFormat::Input)},
		{TEXT("sin"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("sincos"), FType(EValueType::Void)},
		{TEXT("sinh"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("smoothstep"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("sqrt"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("step"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("tan"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("tanh"), FType(EValueType::Float, EValueFormat::Input)},
		{TEXT("tex1D"), FType(EValueType::Float, 4)},
		{TEXT("tex1Dbias"), FType(EValueType::Float, 4)},
		{TEXT("tex1Dgrad"), FType(EValueType::Float, 4)},
		{TEXT("tex1Dlod"), FType(EValueType::Float, 4)},
		{TEXT("tex1Dproj"), FType(EValueType::Float, 4)},
		{TEXT("tex2D"), FType(EValueType::Float, 4)},
		{TEXT("tex2Dbias"), FType(EValueType::Float, 4)},
		{TEXT("tex2Dgrad"), FType(EValueType::Float, 4)},
		{TEXT("tex2Dlod"), FType(EValueType::Float, 4)},
		{TEXT("tex2Dproj"), FType(EValueType::Float, 4)},
		{TEXT("tex3D"), FType(EValueType::Float, 4)},
		{TEXT("tex3Dbias"), FType(EValueType::Float, 4)},
		{TEXT("tex3Dgrad"), FType(EValueType::Float, 4)},
		{TEXT("tex3Dlod"), FType(EValueType::Float, 4)},
		{TEXT("tex3Dproj"), FType(EValueType::Float, 4)},
		{TEXT("texCUBE"), FType(EValueType::Float, 4)},
		{TEXT("texCUBEbias"), FType(EValueType::Float, 4)},
		{TEXT("texCUBEgrad"), FType(EValueType::Float, 4)},
		{TEXT("texCUBElod"), FType(EValueType::Float, 4)},
		{TEXT("texCUBEproj"), FType(EValueType::Float, 4)},
		{TEXT("transpose"), FType(EValueType::Input, EValueFormat::Input)}, // Width/Height swapped relative to input
		{TEXT("trunc"), FType(EValueType::Float, EValueFormat::Input)},
	}
);

// Recognized preprocessor directives
const TArray<const TCHAR*> HlslPreProcessorKeywords = TArray(
	{
		TEXT("#include"),
		TEXT("#define"),
		TEXT("#ifndef"),
		TEXT("#ifdef"),
		TEXT("#if"),
		TEXT("#else"),
		TEXT("#endif"),
		TEXT("#pragma"),
		TEXT("#undef"),
	}
);

// Keywords used to define a new type
const TArray<const TCHAR*> HlslTypeKeywords = TArray(
	{
		TEXT("struct"),
		TEXT("enum"),
	}
);

// HLSL primitive types
const TArray<const TCHAR*> BoolKeywords = TArray(
	{
		TEXT("bool4x4"),
		TEXT("bool4x3"),
		TEXT("bool4x2"),
		TEXT("bool4x1"),
		TEXT("bool4"),
		TEXT("bool3x4"),
		TEXT("bool3x3"),
		TEXT("bool3x2"),
		TEXT("bool3x1"),
		TEXT("bool3"),
		TEXT("bool2x4"),
		TEXT("bool2x3"),
		TEXT("bool2x2"),
		TEXT("bool2x1"),
		TEXT("bool2"),
		TEXT("bool1x4"),
		TEXT("bool1x3"),
		TEXT("bool1x2"),
		TEXT("bool1x1"),
		TEXT("bool1"),
		TEXT("bool")
	}
);

const TArray<const TCHAR*> HalfKeywords = TArray(
	{
		TEXT("half4x4"),
		TEXT("half4x3"),
		TEXT("half4x2"),
		TEXT("half4x1"),
		TEXT("half4"),
		TEXT("half3x4"),
		TEXT("half3x3"),
		TEXT("half3x2"),
		TEXT("half3x1"),
		TEXT("half3"),
		TEXT("half2x4"),
		TEXT("half2x3"),
		TEXT("half2x2"),
		TEXT("half2x1"),
		TEXT("half2"),
		TEXT("half1x4"),
		TEXT("half1x3"),
		TEXT("half1x2"),
		TEXT("half1x1"),
		TEXT("half1"),
		TEXT("half")
	}
);

const TArray<const TCHAR*> FloatKeywords = TArray(
	{
		TEXT("float4x4"),
		TEXT("float4x3"),
		TEXT("float4x2"),
		TEXT("float4x1"),
		TEXT("float4"),
		TEXT("float3x4"),
		TEXT("float3x3"),
		TEXT("float3x2"),
		TEXT("float3x1"),
		TEXT("float3"),
		TEXT("float2x4"),
		TEXT("float2x3"),
		TEXT("float2x2"),
		TEXT("float2x1"),
		TEXT("float2"),
		TEXT("float1x4"),
		TEXT("float1x3"),
		TEXT("float1x2"),
		TEXT("float1x1"),
		TEXT("float1"),
		TEXT("float")
	}
);

const TArray<const TCHAR*> DoubleKeywords = TArray(
	{
		TEXT("double4x4"),
		TEXT("double4x3"),
		TEXT("double4x2"),
		TEXT("double4x1"),
		TEXT("double4"),
		TEXT("double3x4"),
		TEXT("double3x3"),
		TEXT("double3x2"),
		TEXT("double3x1"),
		TEXT("double3"),
		TEXT("double2x4"),
		TEXT("double2x3"),
		TEXT("double2x2"),
		TEXT("double2x1"),
		TEXT("double2"),
		TEXT("double1x4"),
		TEXT("double1x3"),
		TEXT("double1x2"),
		TEXT("double1x1"),
		TEXT("double1"),
		TEXT("double")
	}
);

const TArray<const TCHAR*> UintKeywords = TArray(
	{
		// uints
		TEXT("uint4x4"),
		TEXT("uint4x3"),
		TEXT("uint4x2"),
		TEXT("uint4x1"),
		TEXT("uint4"),
		TEXT("uint3x4"),
		TEXT("uint3x3"),
		TEXT("uint3x2"),
		TEXT("uint3x1"),
		TEXT("uint3"),
		TEXT("uint2x4"),
		TEXT("uint2x3"),
		TEXT("uint2x2"),
		TEXT("uint2x1"),
		TEXT("uint2"),
		TEXT("uint1x4"),
		TEXT("uint1x3"),
		TEXT("uint1x2"),
		TEXT("uint1x1"),
		TEXT("uint1"),
		TEXT("uint"),

		// dwords
		TEXT("dword4x4"),
		TEXT("dword4x3"),
		TEXT("dword4x2"),
		TEXT("dword4x1"),
		TEXT("dword4"),
		TEXT("dword3x4"),
		TEXT("dword3x3"),
		TEXT("dword3x2"),
		TEXT("dword3x1"),
		TEXT("dword3"),
		TEXT("dword2x4"),
		TEXT("dword2x3"),
		TEXT("dword2x2"),
		TEXT("dword2x1"),
		TEXT("dword2"),
		TEXT("dword1x4"),
		TEXT("dword1x3"),
		TEXT("dword1x2"),
		TEXT("dword1x1"),
		TEXT("dword1"),
		TEXT("dword")
	}
);

const TArray<const TCHAR*> IntKeywords = TArray(
	{
		TEXT("int4x4"),
		TEXT("int4x3"),
		TEXT("int4x2"),
		TEXT("int4x1"),
		TEXT("int4"),
		TEXT("int3x4"),
		TEXT("int3x3"),
		TEXT("int3x2"),
		TEXT("int3x1"),
		TEXT("int3"),
		TEXT("int2x4"),
		TEXT("int2x3"),
		TEXT("int2x2"),
		TEXT("int2x1"),
		TEXT("int2"),
		TEXT("int1x4"),
		TEXT("int1x3"),
		TEXT("int1x2"),
		TEXT("int1x1"),
		TEXT("int1"),
		TEXT("int")
	}
);
#pragma endregion

// A large enum with every operator, reserved keyword and identifier in HLSL
enum class EHLSLTokenType
{
	// Identifiers
	CustomIdentifier,

	Bool,
	Half,
	Float,
	Double,
	Uint, // Also includes 'dword' types, since they are the same in practice
	Int,

	Vector,
	Matrix,
	Buffer,

	TypeKeyword,
	Function,
	Keyword,

	// Flow control keywords
	If,
	Else,
	For,
	While,
	Do,
	Continue,
	Goto,
	Switch,
	Case,
	Default,
	Break,
	Return,

	// Literals
	True,
	False,
	String,
	HalfLiteral,
	FloatLiteral,
	DoubleLiteral,
	IntLiteral,
	UintLiteral,

	// Grouping operators
	LeftParenthesis, // (
	RightParenthesis, // )
	LeftSquareBracket, // [
	RightSquareBracket, // ]
	LeftCurlyBrace, // {
	RightCurlyBrace, // }

	// Bitwise operators
	BitwiseNot, // ~
	XOR, // ^
	XOREquals, // ^=
	BitwiseAnd, // &
	BitwiseAndEquals, // &=
	BitwiseOr, // |
	BitwiseOrEquals, // |=
	ShiftLeft, // <<
	ShiftLeftEquals, // <<=
	ShiftRight, // >>
	ShiftRightEquals, // >>=

	// Boolean operators
	BooleanNot, // !
	BooleanAnd, // &&
	BooleanOr, // ||

	// Equality operators
	Equals, // ==
	NotEquals, // !=
	LessThan, // <
	LessThanEquals, // <=
	GreaterThan, // >
	GreaterThanEquals, // >=

	// Mathematical operators
	Plus, // +
	PlusEquals, // +=
	Minus, // -
	MinusEquals, // -=
	PrePostFixOperator, // ++ and --
	Asterisk, // *
	AsteriskEquals, // *=
	Modulo, // %
	ModuloEquals, // %=
	Division, // /
	DivisionEquals, // /=

	// Other special operators
	Dot, // .	
	SemiColon, // ;
	DoubleColon, // ::
	QuestionMark, // ?
	Colon, // :
	Comma, // ,
	Assignment, // =

	// Misc markers
	InKeyword,
	OutKeyword,
	InOutKeyword,
	Comment,
	Whitespace,
	Unknown,
	NewLine,
	EndOfFile
};

struct FHLSLToken
{
	int32 LineNumber;
	FTextRange Range;
	FTextRange RangeInLine;
	EHLSLTokenType Type = EHLSLTokenType::Unknown;
	FString Source = "";
};

// Based on the book Crafting Interpreters by Robert Nystrom, chapter 4
// https://craftinginterpreters.com/scanning.html
class FBetterHLSLTokenizer
{
public:
	static TSharedRef<FBetterHLSLTokenizer> Create(TArray<TSharedPtr<FError>>& Errors);

	void Process(TArray<FHLSLToken>& OutTokens, const FString& Input);

protected:
	FBetterHLSLTokenizer(TArray<TSharedPtr<FError>>& Errors);

	bool AtEnd() const;

	// Consumes the next character in the input
	TCHAR Advance();

	// Check if the next character matches the given character
	// If it matches, consumes the next character
	bool Match(const TCHAR Char);

	/// Returns the next character without consuming it
	/// @param PeekOffset How far to look ahead
	TCHAR Peek(const uint32 PeekOffset = 0);

	void ScanTokens();

	void AddToken(EHLSLTokenType Type);

	// Read a string literal
	void String();

	// Read a number literal, including decimal digits
	void Number();

	// Read an identifier name
	void Identifier();

	void Error(FString Message);

	FString Source;
	int32 LineNumber;
	int32 LineIndex;
	int32 StartIndex; // The character index of the start of the current token
	int32 CurrentIndex; // The index of the character that is currently being considered
	TArray<FHLSLToken> Tokens;

	TArray<TSharedPtr<FError>>& Errors;
};
