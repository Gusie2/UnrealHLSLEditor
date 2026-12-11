#include "HLSLExpressions.h"

FString FUnary::Print() const
{
	TStringBuilder<128> Builder;
	Builder.Append("(");
	Builder.Append(Operator.Source);
	Builder.Append(" ");
	Builder.Append(Child->Print());
	Builder.Append(")");
	return Builder.ToString();
}

FType FUnary::GetType() const
{
	// There are no unary operators that change the type of their operand
	return Child->GetType();
}

FString FCall::Print() const
{
	TStringBuilder<128> Builder;
	Builder.Append("(");
	Builder.Append(Callee.Source);
	Builder.Append(" ");
	for (const auto& Argument : Arguments)
	{
		Builder.Append(Argument->Print());
		Builder.Append(" ");
	}
	Builder.Append(")");
	return Builder.ToString();
}

FType FCall::GetType() const
{
	return ReturnType;
}

FString FBinary::Print() const
{
	TStringBuilder<128> Builder;
	Builder.Append("(");
	Builder.Append(Operator.Source);
	Builder.Append(" ");
	Builder.Append(Left->Print());
	Builder.Append(" ");
	Builder.Append(Right->Print());
	Builder.Append(")");
	return Builder.ToString();
}

FType FBinary::GetType() const
{
	return Left->GetType();
}

FString FObjectAccess::Print() const
{
	TStringBuilder<128> Builder;
	Builder.Append(Object->Print());
	Builder.Append(".");
	Builder.Append(PropertyName.Source);
	return Builder.ToString();
}

FString FTernary::Print() const
{
	TStringBuilder<128> Builder;
	Builder.Append("(? ");
	Builder.Append(Boolean->Print());
	Builder.Append(" ");
	Builder.Append(TrueExpression->Print());
	Builder.Append(" ");
	Builder.Append(FalseExpression->Print());
	Builder.Append(")");
	return Builder.ToString();
}

FType FTernary::GetType() const
{
	// The true and false expression are always of the same type
	// So we can always return the type of one of them
	return TrueExpression->GetType();
}

FString FLiteral::Print() const
{
	return ToString(Type.ValueType);
}

FString FGrouping::Print() const
{
	TStringBuilder<128> Builder;
	Builder.Append("(group ");
	Builder.Append(Expression->Print());
	Builder.Append(")");
	return Builder.ToString();
}

FType FGrouping::GetType() const
{
	return Expression->GetType();
}

FString FAssign::Print() const
{
	TStringBuilder<128> Builder;
	Builder.Append("(");
	Builder.Append(Operator.Source);
	Builder.Append(" ");
	Builder.Append(Name->Print());
	Builder.Append(" ");
	Builder.Append(Value->Print());
	Builder.Append(")");
	return Builder.ToString();
}

FType FAssign::GetType() const
{
	return Name->GetType();
}

FString FCast::Print() const
{
	TStringBuilder<128> Builder;
	Builder.Append("(Cast ");
	Builder.Append(Expression->Print());
	Builder.Append(" to ");
	Builder.Append(ToString(ResultingType.ValueType));
	Builder.Append(")");
	return Builder.ToString();
}

FType FCast::GetType() const
{
	// A cast expression assumes that the cast is possible
	// If it isn't, it is a runtime error and not a compiler error

	return ResultingType;
}

FString FArrayIndex::Print() const
{
	TStringBuilder<128> Builder;
	Builder.Append("(");
	Builder.Append(Indexee->Print());
	Builder.Append("@");
	Builder.Append(Index->Print());
	Builder.Append(")");
	return Builder.ToString();
}

FString FVariable::Print() const
{
	return Name.Source;
}

FType FVariable::GetType() const
{
	return Type;
}
