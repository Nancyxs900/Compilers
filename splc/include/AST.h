#include "Node.h"

#ifndef AST_h_incl
#define AST_h_incl 1
class Program_;
typedef Program_* Program;
class Type_;
typedef Type_* Type;
class IntType_;
typedef IntType_* IntType;
class ByteType_;
typedef ByteType_* ByteType;
class FloatType_;
typedef FloatType_* FloatType;
class StringType_;
typedef StringType_* StringType;
class BooleanType_;
typedef BooleanType_* BooleanType;
class NamedType_;
typedef NamedType_* NamedType;
class ArrayType_;
typedef ArrayType_* ArrayType;
class RecordType_;
typedef RecordType_* RecordType;
class TupleType_;
typedef TupleType_* TupleType;
class FunctionType_;
typedef FunctionType_* FunctionType;
class PointerType_;
typedef PointerType_* PointerType;
class AnyType_;
typedef AnyType_* AnyType;
class NoType_;
typedef NoType_* NoType;
class Expr_;
typedef Expr_* Expr;
class Var_;
typedef Var_* Var;
class IntConst_;
typedef IntConst_* IntConst;
class FloatConst_;
typedef FloatConst_* FloatConst;
class StringConst_;
typedef StringConst_* StringConst;
class BooleanConst_;
typedef BooleanConst_* BooleanConst;
class NullExp_;
typedef NullExp_* NullExp;
class BinOpExp_;
typedef BinOpExp_* BinOpExp;
class UnOpExp_;
typedef UnOpExp_* UnOpExp;
class ArrayDeref_;
typedef ArrayDeref_* ArrayDeref;
class RecordDeref_;
typedef RecordDeref_* RecordDeref;
class TupleDeref_;
typedef TupleDeref_* TupleDeref;
class CallExp_;
typedef CallExp_* CallExp;
class RecordExp_;
typedef RecordExp_* RecordExp;
class ArrayExp_;
typedef ArrayExp_* ArrayExp;
class ArrayGen_;
typedef ArrayGen_* ArrayGen;
class TupleExp_;
typedef TupleExp_* TupleExp;
class FunctionExp_;
typedef FunctionExp_* FunctionExp;
class Stmt_;
typedef Stmt_* Stmt;
class AssignSt_;
typedef AssignSt_* AssignSt;
class CallSt_;
typedef CallSt_* CallSt;
class ReadSt_;
typedef ReadSt_* ReadSt;
class PrintSt_;
typedef PrintSt_* PrintSt;
class IfSt_;
typedef IfSt_* IfSt;
class WhileSt_;
typedef WhileSt_* WhileSt;
class LoopSt_;
typedef LoopSt_* LoopSt;
class ForSt_;
typedef ForSt_* ForSt;
class ExitSt_;
typedef ExitSt_* ExitSt;
class ReturnValueSt_;
typedef ReturnValueSt_* ReturnValueSt;
class ReturnSt_;
typedef ReturnSt_* ReturnSt;
class BlockSt_;
typedef BlockSt_* BlockSt;
class TypeDef_;
typedef TypeDef_* TypeDef;
class VarDef_;
typedef VarDef_* VarDef;
class FuncDef_;
typedef FuncDef_* FuncDef;
class Declaration_;
typedef Declaration_* Declaration;
class TypeDeclaration_;
typedef TypeDeclaration_* TypeDeclaration;
class VarDeclaration_;
typedef VarDeclaration_* VarDeclaration;
class FuncDeclaration_;
typedef FuncDeclaration_* FuncDeclaration;
class IRexp_;
typedef IRexp_* IRexp;
class BooleanValue_;
typedef BooleanValue_* BooleanValue;
class IntValue_;
typedef IntValue_* IntValue;
class FloatValue_;
typedef FloatValue_* FloatValue;
class StringValue_;
typedef StringValue_* StringValue;
class NullValue_;
typedef NullValue_* NullValue;
class Address_;
typedef Address_* Address;
class VoidValue_;
typedef VoidValue_* VoidValue;
class FramePointer_;
typedef FramePointer_* FramePointer;
class Closure_;
typedef Closure_* Closure;
class Indexed_;
typedef Indexed_* Indexed;
class TypeSize_;
typedef TypeSize_* TypeSize;
class Allocate_;
typedef Allocate_* Allocate;
class Mem_;
typedef Mem_* Mem;
class Binop_;
typedef Binop_* Binop;
class Unop_;
typedef Unop_* Unop;
class Call_;
typedef Call_* Call;
class ESeq_;
typedef ESeq_* ESeq;
class Coerce_;
typedef Coerce_* Coerce;
class IRstmt_;
typedef IRstmt_* IRstmt;
class Move_;
typedef Move_* Move;
class Label_;
typedef Label_* Label;
class Jump_;
typedef Jump_* Jump;
class CJump_;
typedef CJump_* CJump;
class Seq_;
typedef Seq_* Seq;
class CallP_;
typedef CallP_* CallP;
class SystemCall_;
typedef SystemCall_* SystemCall;
class Return_;
typedef Return_* Return;
class Assert_;
typedef Assert_* Assert;
class IRdecl_;
typedef IRdecl_* IRdecl;
class IRTypeDecl_;
typedef IRTypeDecl_* IRTypeDecl;
class IRFuncDecl_;
typedef IRFuncDecl_* IRFuncDecl;
class Value_;
typedef Value_* Value;
class IntVal_;
typedef IntVal_* IntVal;
class FloatVal_;
typedef FloatVal_* FloatVal;
class BooleanVal_;
typedef BooleanVal_* BooleanVal;
class StringVal_;
typedef StringVal_* StringVal;
class VoidVal_;
typedef VoidVal_* VoidVal;
class VectorVal_;
typedef VectorVal_* VectorVal;
class RecordVal_;
typedef RecordVal_* RecordVal;
class ClosureVal_;
typedef ClosureVal_* ClosureVal;

class Program_ { public:
BlockSt body;
int line_number;
int position;
Node* meta () const;
bool operator== ( const Program_ &that ) const;
string toString () const { return meta()->toString(); }
string pretty ( const string &prefix = "" ) const { return meta()->pretty(prefix); }
};

class Type_ { public:
int line_number;
int position;
virtual Node* meta () const = 0;
virtual bool operator== ( const Type_ &that ) const = 0;
string toString () const { return meta()->toString(); }
string pretty ( const string &prefix = "" ) const { return meta()->pretty(prefix); }
IntType toIntType () const;
inline bool isIntType () const { return toIntType() != nullptr; };
ByteType toByteType () const;
inline bool isByteType () const { return toByteType() != nullptr; };
FloatType toFloatType () const;
inline bool isFloatType () const { return toFloatType() != nullptr; };
StringType toStringType () const;
inline bool isStringType () const { return toStringType() != nullptr; };
BooleanType toBooleanType () const;
inline bool isBooleanType () const { return toBooleanType() != nullptr; };
NamedType toNamedType () const;
inline bool isNamedType () const { return toNamedType() != nullptr; };
ArrayType toArrayType () const;
inline bool isArrayType () const { return toArrayType() != nullptr; };
RecordType toRecordType () const;
inline bool isRecordType () const { return toRecordType() != nullptr; };
TupleType toTupleType () const;
inline bool isTupleType () const { return toTupleType() != nullptr; };
FunctionType toFunctionType () const;
inline bool isFunctionType () const { return toFunctionType() != nullptr; };
PointerType toPointerType () const;
inline bool isPointerType () const { return toPointerType() != nullptr; };
AnyType toAnyType () const;
inline bool isAnyType () const { return toAnyType() != nullptr; };
NoType toNoType () const;
inline bool isNoType () const { return toNoType() != nullptr; };
};

class Expr_ { public:
Type tpe;
int line_number;
int position;
virtual Node* meta () const = 0;
virtual bool operator== ( const Expr_ &that ) const = 0;
string toString () const { return meta()->toString(); }
string pretty ( const string &prefix = "" ) const { return meta()->pretty(prefix); }
Var toVar () const;
inline bool isVar () const { return toVar() != nullptr; };
IntConst toIntConst () const;
inline bool isIntConst () const { return toIntConst() != nullptr; };
FloatConst toFloatConst () const;
inline bool isFloatConst () const { return toFloatConst() != nullptr; };
StringConst toStringConst () const;
inline bool isStringConst () const { return toStringConst() != nullptr; };
BooleanConst toBooleanConst () const;
inline bool isBooleanConst () const { return toBooleanConst() != nullptr; };
NullExp toNullExp () const;
inline bool isNullExp () const { return toNullExp() != nullptr; };
BinOpExp toBinOpExp () const;
inline bool isBinOpExp () const { return toBinOpExp() != nullptr; };
UnOpExp toUnOpExp () const;
inline bool isUnOpExp () const { return toUnOpExp() != nullptr; };
ArrayDeref toArrayDeref () const;
inline bool isArrayDeref () const { return toArrayDeref() != nullptr; };
RecordDeref toRecordDeref () const;
inline bool isRecordDeref () const { return toRecordDeref() != nullptr; };
TupleDeref toTupleDeref () const;
inline bool isTupleDeref () const { return toTupleDeref() != nullptr; };
CallExp toCallExp () const;
inline bool isCallExp () const { return toCallExp() != nullptr; };
RecordExp toRecordExp () const;
inline bool isRecordExp () const { return toRecordExp() != nullptr; };
ArrayExp toArrayExp () const;
inline bool isArrayExp () const { return toArrayExp() != nullptr; };
ArrayGen toArrayGen () const;
inline bool isArrayGen () const { return toArrayGen() != nullptr; };
TupleExp toTupleExp () const;
inline bool isTupleExp () const { return toTupleExp() != nullptr; };
FunctionExp toFunctionExp () const;
inline bool isFunctionExp () const { return toFunctionExp() != nullptr; };
};

class Stmt_ { public:
int line_number;
int position;
virtual Node* meta () const = 0;
virtual bool operator== ( const Stmt_ &that ) const = 0;
string toString () const { return meta()->toString(); }
string pretty ( const string &prefix = "" ) const { return meta()->pretty(prefix); }
AssignSt toAssignSt () const;
inline bool isAssignSt () const { return toAssignSt() != nullptr; };
CallSt toCallSt () const;
inline bool isCallSt () const { return toCallSt() != nullptr; };
ReadSt toReadSt () const;
inline bool isReadSt () const { return toReadSt() != nullptr; };
PrintSt toPrintSt () const;
inline bool isPrintSt () const { return toPrintSt() != nullptr; };
IfSt toIfSt () const;
inline bool isIfSt () const { return toIfSt() != nullptr; };
WhileSt toWhileSt () const;
inline bool isWhileSt () const { return toWhileSt() != nullptr; };
LoopSt toLoopSt () const;
inline bool isLoopSt () const { return toLoopSt() != nullptr; };
ForSt toForSt () const;
inline bool isForSt () const { return toForSt() != nullptr; };
ExitSt toExitSt () const;
inline bool isExitSt () const { return toExitSt() != nullptr; };
ReturnValueSt toReturnValueSt () const;
inline bool isReturnValueSt () const { return toReturnValueSt() != nullptr; };
ReturnSt toReturnSt () const;
inline bool isReturnSt () const { return toReturnSt() != nullptr; };
BlockSt toBlockSt () const;
inline bool isBlockSt () const { return toBlockSt() != nullptr; };
TypeDef toTypeDef () const;
inline bool isTypeDef () const { return toTypeDef() != nullptr; };
VarDef toVarDef () const;
inline bool isVarDef () const { return toVarDef() != nullptr; };
FuncDef toFuncDef () const;
inline bool isFuncDef () const { return toFuncDef() != nullptr; };
};

class Declaration_ { public:
int line_number;
int position;
virtual Node* meta () const = 0;
virtual bool operator== ( const Declaration_ &that ) const = 0;
string toString () const { return meta()->toString(); }
string pretty ( const string &prefix = "" ) const { return meta()->pretty(prefix); }
TypeDeclaration toTypeDeclaration () const;
inline bool isTypeDeclaration () const { return toTypeDeclaration() != nullptr; };
VarDeclaration toVarDeclaration () const;
inline bool isVarDeclaration () const { return toVarDeclaration() != nullptr; };
FuncDeclaration toFuncDeclaration () const;
inline bool isFuncDeclaration () const { return toFuncDeclaration() != nullptr; };
};

class IRexp_ { public:
int line_number;
int position;
virtual Node* meta () const = 0;
virtual bool operator== ( const IRexp_ &that ) const = 0;
string toString () const { return meta()->toString(); }
string pretty ( const string &prefix = "" ) const { return meta()->pretty(prefix); }
BooleanValue toBooleanValue () const;
inline bool isBooleanValue () const { return toBooleanValue() != nullptr; };
IntValue toIntValue () const;
inline bool isIntValue () const { return toIntValue() != nullptr; };
FloatValue toFloatValue () const;
inline bool isFloatValue () const { return toFloatValue() != nullptr; };
StringValue toStringValue () const;
inline bool isStringValue () const { return toStringValue() != nullptr; };
NullValue toNullValue () const;
inline bool isNullValue () const { return toNullValue() != nullptr; };
Address toAddress () const;
inline bool isAddress () const { return toAddress() != nullptr; };
VoidValue toVoidValue () const;
inline bool isVoidValue () const { return toVoidValue() != nullptr; };
FramePointer toFramePointer () const;
inline bool isFramePointer () const { return toFramePointer() != nullptr; };
Closure toClosure () const;
inline bool isClosure () const { return toClosure() != nullptr; };
Indexed toIndexed () const;
inline bool isIndexed () const { return toIndexed() != nullptr; };
TypeSize toTypeSize () const;
inline bool isTypeSize () const { return toTypeSize() != nullptr; };
Allocate toAllocate () const;
inline bool isAllocate () const { return toAllocate() != nullptr; };
Mem toMem () const;
inline bool isMem () const { return toMem() != nullptr; };
Binop toBinop () const;
inline bool isBinop () const { return toBinop() != nullptr; };
Unop toUnop () const;
inline bool isUnop () const { return toUnop() != nullptr; };
Call toCall () const;
inline bool isCall () const { return toCall() != nullptr; };
ESeq toESeq () const;
inline bool isESeq () const { return toESeq() != nullptr; };
Coerce toCoerce () const;
inline bool isCoerce () const { return toCoerce() != nullptr; };
};

class IRstmt_ { public:
int line_number;
int position;
virtual Node* meta () const = 0;
virtual bool operator== ( const IRstmt_ &that ) const = 0;
string toString () const { return meta()->toString(); }
string pretty ( const string &prefix = "" ) const { return meta()->pretty(prefix); }
Move toMove () const;
inline bool isMove () const { return toMove() != nullptr; };
Label toLabel () const;
inline bool isLabel () const { return toLabel() != nullptr; };
Jump toJump () const;
inline bool isJump () const { return toJump() != nullptr; };
CJump toCJump () const;
inline bool isCJump () const { return toCJump() != nullptr; };
Seq toSeq () const;
inline bool isSeq () const { return toSeq() != nullptr; };
CallP toCallP () const;
inline bool isCallP () const { return toCallP() != nullptr; };
SystemCall toSystemCall () const;
inline bool isSystemCall () const { return toSystemCall() != nullptr; };
Return toReturn () const;
inline bool isReturn () const { return toReturn() != nullptr; };
Assert toAssert () const;
inline bool isAssert () const { return toAssert() != nullptr; };
};

class IRdecl_ { public:
int line_number;
int position;
virtual Node* meta () const = 0;
virtual bool operator== ( const IRdecl_ &that ) const = 0;
string toString () const { return meta()->toString(); }
string pretty ( const string &prefix = "" ) const { return meta()->pretty(prefix); }
IRTypeDecl toIRTypeDecl () const;
inline bool isIRTypeDecl () const { return toIRTypeDecl() != nullptr; };
IRFuncDecl toIRFuncDecl () const;
inline bool isIRFuncDecl () const { return toIRFuncDecl() != nullptr; };
};

class Value_ { public:
int line_number;
int position;
virtual Node* meta () const = 0;
virtual bool operator== ( const Value_ &that ) const = 0;
string toString () const { return meta()->toString(); }
string pretty ( const string &prefix = "" ) const { return meta()->pretty(prefix); }
IntVal toIntVal () const;
inline bool isIntVal () const { return toIntVal() != nullptr; };
FloatVal toFloatVal () const;
inline bool isFloatVal () const { return toFloatVal() != nullptr; };
BooleanVal toBooleanVal () const;
inline bool isBooleanVal () const { return toBooleanVal() != nullptr; };
StringVal toStringVal () const;
inline bool isStringVal () const { return toStringVal() != nullptr; };
VoidVal toVoidVal () const;
inline bool isVoidVal () const { return toVoidVal() != nullptr; };
VectorVal toVectorVal () const;
inline bool isVectorVal () const { return toVectorVal() != nullptr; };
RecordVal toRecordVal () const;
inline bool isRecordVal () const { return toRecordVal() != nullptr; };
ClosureVal toClosureVal () const;
inline bool isClosureVal () const { return toClosureVal() != nullptr; };
};

class IntType_: public Type_ { public:
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
IntType mkIntType (  );
inline IntType Type_::toIntType () const { return dynamic_cast<IntType_*>((Type)this); }

class ByteType_: public Type_ { public:
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
ByteType mkByteType (  );
inline ByteType Type_::toByteType () const { return dynamic_cast<ByteType_*>((Type)this); }

class FloatType_: public Type_ { public:
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
FloatType mkFloatType (  );
inline FloatType Type_::toFloatType () const { return dynamic_cast<FloatType_*>((Type)this); }

class StringType_: public Type_ { public:
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
StringType mkStringType (  );
inline StringType Type_::toStringType () const { return dynamic_cast<StringType_*>((Type)this); }

class BooleanType_: public Type_ { public:
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
BooleanType mkBooleanType (  );
inline BooleanType Type_::toBooleanType () const { return dynamic_cast<BooleanType_*>((Type)this); }

class NamedType_: public Type_ { public:
string name;
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
NamedType mkNamedType ( const string& name );
inline NamedType Type_::toNamedType () const { return dynamic_cast<NamedType_*>((Type)this); }

class ArrayType_: public Type_ { public:
Type element_type;
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
ArrayType mkArrayType ( const Type& element_type );
inline ArrayType Type_::toArrayType () const { return dynamic_cast<ArrayType_*>((Type)this); }

class RecordType_: public Type_ { public:
vector<tuple<string,Type>> components;
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
RecordType mkRecordType ( const vector<tuple<string,Type>>& components );
inline RecordType Type_::toRecordType () const { return dynamic_cast<RecordType_*>((Type)this); }

class TupleType_: public Type_ { public:
vector<Type> components;
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
TupleType mkTupleType ( const vector<Type>& components );
inline TupleType Type_::toTupleType () const { return dynamic_cast<TupleType_*>((Type)this); }

class FunctionType_: public Type_ { public:
vector<Type> formal_params;
Type result_type;
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
FunctionType mkFunctionType ( const vector<Type>& formal_params, const Type& result_type );
inline FunctionType Type_::toFunctionType () const { return dynamic_cast<FunctionType_*>((Type)this); }

class PointerType_: public Type_ { public:
Type address;
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
PointerType mkPointerType ( const Type& address );
inline PointerType Type_::toPointerType () const { return dynamic_cast<PointerType_*>((Type)this); }

class AnyType_: public Type_ { public:
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
AnyType mkAnyType (  );
inline AnyType Type_::toAnyType () const { return dynamic_cast<AnyType_*>((Type)this); }

class NoType_: public Type_ { public:
Node* meta () const;
bool operator== ( const Type_ &that ) const;
};
NoType mkNoType (  );
inline NoType Type_::toNoType () const { return dynamic_cast<NoType_*>((Type)this); }

class Var_: public Expr_ { public:
string name;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
Var mkVar ( const string& name );
inline Var Expr_::toVar () const { return dynamic_cast<Var_*>((Expr)this); }

class IntConst_: public Expr_ { public:
int value;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
IntConst mkIntConst ( const int& value );
inline IntConst Expr_::toIntConst () const { return dynamic_cast<IntConst_*>((Expr)this); }

class FloatConst_: public Expr_ { public:
float value;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
FloatConst mkFloatConst ( const float& value );
inline FloatConst Expr_::toFloatConst () const { return dynamic_cast<FloatConst_*>((Expr)this); }

class StringConst_: public Expr_ { public:
string value;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
StringConst mkStringConst ( const string& value );
inline StringConst Expr_::toStringConst () const { return dynamic_cast<StringConst_*>((Expr)this); }

class BooleanConst_: public Expr_ { public:
bool value;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
BooleanConst mkBooleanConst ( const bool& value );
inline BooleanConst Expr_::toBooleanConst () const { return dynamic_cast<BooleanConst_*>((Expr)this); }

class NullExp_: public Expr_ { public:
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
NullExp mkNullExp (  );
inline NullExp Expr_::toNullExp () const { return dynamic_cast<NullExp_*>((Expr)this); }

class BinOpExp_: public Expr_ { public:
string op;
Expr left;
Expr right;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
BinOpExp mkBinOpExp ( const string& op, const Expr& left, const Expr& right );
inline BinOpExp Expr_::toBinOpExp () const { return dynamic_cast<BinOpExp_*>((Expr)this); }

class UnOpExp_: public Expr_ { public:
string op;
Expr operand;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
UnOpExp mkUnOpExp ( const string& op, const Expr& operand );
inline UnOpExp Expr_::toUnOpExp () const { return dynamic_cast<UnOpExp_*>((Expr)this); }

class ArrayDeref_: public Expr_ { public:
Expr array;
Expr index;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
ArrayDeref mkArrayDeref ( const Expr& array, const Expr& index );
inline ArrayDeref Expr_::toArrayDeref () const { return dynamic_cast<ArrayDeref_*>((Expr)this); }

class RecordDeref_: public Expr_ { public:
Expr record;
string attribute;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
RecordDeref mkRecordDeref ( const Expr& record, const string& attribute );
inline RecordDeref Expr_::toRecordDeref () const { return dynamic_cast<RecordDeref_*>((Expr)this); }

class TupleDeref_: public Expr_ { public:
Expr tuple;
int index;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
TupleDeref mkTupleDeref ( const Expr& tuple, const int& index );
inline TupleDeref Expr_::toTupleDeref () const { return dynamic_cast<TupleDeref_*>((Expr)this); }

class CallExp_: public Expr_ { public:
string name;
vector<Expr> arguments;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
CallExp mkCallExp ( const string& name, const vector<Expr>& arguments );
inline CallExp Expr_::toCallExp () const { return dynamic_cast<CallExp_*>((Expr)this); }

class RecordExp_: public Expr_ { public:
vector<tuple<string,Expr>> components;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
RecordExp mkRecordExp ( const vector<tuple<string,Expr>>& components );
inline RecordExp Expr_::toRecordExp () const { return dynamic_cast<RecordExp_*>((Expr)this); }

class ArrayExp_: public Expr_ { public:
vector<Expr> elements;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
ArrayExp mkArrayExp ( const vector<Expr>& elements );
inline ArrayExp Expr_::toArrayExp () const { return dynamic_cast<ArrayExp_*>((Expr)this); }

class ArrayGen_: public Expr_ { public:
Expr length;
Expr value;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
ArrayGen mkArrayGen ( const Expr& length, const Expr& value );
inline ArrayGen Expr_::toArrayGen () const { return dynamic_cast<ArrayGen_*>((Expr)this); }

class TupleExp_: public Expr_ { public:
vector<Expr> elements;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
TupleExp mkTupleExp ( const vector<Expr>& elements );
inline TupleExp Expr_::toTupleExp () const { return dynamic_cast<TupleExp_*>((Expr)this); }

class FunctionExp_: public Expr_ { public:
vector<tuple<string,Type>> formal_params;
Type result_type;
BlockSt body;
Node* meta () const;
bool operator== ( const Expr_ &that ) const;
};
FunctionExp mkFunctionExp ( const vector<tuple<string,Type>>& formal_params, const Type& result_type, const BlockSt& body );
inline FunctionExp Expr_::toFunctionExp () const { return dynamic_cast<FunctionExp_*>((Expr)this); }

class AssignSt_: public Stmt_ { public:
Expr destination;
Expr source;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
AssignSt mkAssignSt ( const Expr& destination, const Expr& source );
inline AssignSt Stmt_::toAssignSt () const { return dynamic_cast<AssignSt_*>((Stmt)this); }

class CallSt_: public Stmt_ { public:
string name;
vector<Expr> arguments;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
CallSt mkCallSt ( const string& name, const vector<Expr>& arguments );
inline CallSt Stmt_::toCallSt () const { return dynamic_cast<CallSt_*>((Stmt)this); }

class ReadSt_: public Stmt_ { public:
vector<Expr> arguments;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
ReadSt mkReadSt ( const vector<Expr>& arguments );
inline ReadSt Stmt_::toReadSt () const { return dynamic_cast<ReadSt_*>((Stmt)this); }

class PrintSt_: public Stmt_ { public:
vector<Expr> arguments;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
PrintSt mkPrintSt ( const vector<Expr>& arguments );
inline PrintSt Stmt_::toPrintSt () const { return dynamic_cast<PrintSt_*>((Stmt)this); }

class IfSt_: public Stmt_ { public:
Expr condition;
Stmt then_stmt;
Stmt else_stmt;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
IfSt mkIfSt ( const Expr& condition, const Stmt& then_stmt, const Stmt& else_stmt );
inline IfSt Stmt_::toIfSt () const { return dynamic_cast<IfSt_*>((Stmt)this); }

class WhileSt_: public Stmt_ { public:
Expr condition;
Stmt body;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
WhileSt mkWhileSt ( const Expr& condition, const Stmt& body );
inline WhileSt Stmt_::toWhileSt () const { return dynamic_cast<WhileSt_*>((Stmt)this); }

class LoopSt_: public Stmt_ { public:
Stmt body;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
LoopSt mkLoopSt ( const Stmt& body );
inline LoopSt Stmt_::toLoopSt () const { return dynamic_cast<LoopSt_*>((Stmt)this); }

class ForSt_: public Stmt_ { public:
string variable;
Expr initial;
Expr last;
Expr increment;
Stmt body;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
ForSt mkForSt ( const string& variable, const Expr& initial, const Expr& last, const Expr& increment, const Stmt& body );
inline ForSt Stmt_::toForSt () const { return dynamic_cast<ForSt_*>((Stmt)this); }

class ExitSt_: public Stmt_ { public:
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
ExitSt mkExitSt (  );
inline ExitSt Stmt_::toExitSt () const { return dynamic_cast<ExitSt_*>((Stmt)this); }

class ReturnValueSt_: public Stmt_ { public:
Expr value;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
ReturnValueSt mkReturnValueSt ( const Expr& value );
inline ReturnValueSt Stmt_::toReturnValueSt () const { return dynamic_cast<ReturnValueSt_*>((Stmt)this); }

class ReturnSt_: public Stmt_ { public:
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
ReturnSt mkReturnSt (  );
inline ReturnSt Stmt_::toReturnSt () const { return dynamic_cast<ReturnSt_*>((Stmt)this); }

class BlockSt_: public Stmt_ { public:
vector<Stmt> stmts;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
BlockSt mkBlockSt ( const vector<Stmt>& stmts );
inline BlockSt Stmt_::toBlockSt () const { return dynamic_cast<BlockSt_*>((Stmt)this); }

class TypeDef_: public Stmt_ { public:
string name;
Type hasType;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
TypeDef mkTypeDef ( const string& name, const Type& hasType );
inline TypeDef Stmt_::toTypeDef () const { return dynamic_cast<TypeDef_*>((Stmt)this); }

class VarDef_: public Stmt_ { public:
string name;
Type hasType;
Expr value;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
VarDef mkVarDef ( const string& name, const Type& hasType, const Expr& value );
inline VarDef Stmt_::toVarDef () const { return dynamic_cast<VarDef_*>((Stmt)this); }

class FuncDef_: public Stmt_ { public:
string name;
vector<tuple<string,Type>> formal_params;
Type result_type;
BlockSt body;
Node* meta () const;
bool operator== ( const Stmt_ &that ) const;
};
FuncDef mkFuncDef ( const string& name, const vector<tuple<string,Type>>& formal_params, const Type& result_type, const BlockSt& body );
inline FuncDef Stmt_::toFuncDef () const { return dynamic_cast<FuncDef_*>((Stmt)this); }

class TypeDeclaration_: public Declaration_ { public:
Type hastype;
Node* meta () const;
bool operator== ( const Declaration_ &that ) const;
};
TypeDeclaration mkTypeDeclaration ( const Type& hastype );
inline TypeDeclaration Declaration_::toTypeDeclaration () const { return dynamic_cast<TypeDeclaration_*>((Declaration)this); }

class VarDeclaration_: public Declaration_ { public:
Type vartype;
int level;
int offset;
Node* meta () const;
bool operator== ( const Declaration_ &that ) const;
};
VarDeclaration mkVarDeclaration ( const Type& vartype, const int& level, const int& offset );
inline VarDeclaration Declaration_::toVarDeclaration () const { return dynamic_cast<VarDeclaration_*>((Declaration)this); }

class FuncDeclaration_: public Declaration_ { public:
vector<tuple<string,Type>> formal_params;
Type result_type;
string label;
int level;
int available_offset;
Node* meta () const;
bool operator== ( const Declaration_ &that ) const;
};
FuncDeclaration mkFuncDeclaration ( const vector<tuple<string,Type>>& formal_params, const Type& result_type, const string& label, const int& level, const int& available_offset );
inline FuncDeclaration Declaration_::toFuncDeclaration () const { return dynamic_cast<FuncDeclaration_*>((Declaration)this); }

class BooleanValue_: public IRexp_ { public:
bool value;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
BooleanValue mkBooleanValue ( const bool& value );
inline BooleanValue IRexp_::toBooleanValue () const { return dynamic_cast<BooleanValue_*>((IRexp)this); }

class IntValue_: public IRexp_ { public:
int value;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
IntValue mkIntValue ( const int& value );
inline IntValue IRexp_::toIntValue () const { return dynamic_cast<IntValue_*>((IRexp)this); }

class FloatValue_: public IRexp_ { public:
float value;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
FloatValue mkFloatValue ( const float& value );
inline FloatValue IRexp_::toFloatValue () const { return dynamic_cast<FloatValue_*>((IRexp)this); }

class StringValue_: public IRexp_ { public:
string value;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
StringValue mkStringValue ( const string& value );
inline StringValue IRexp_::toStringValue () const { return dynamic_cast<StringValue_*>((IRexp)this); }

class NullValue_: public IRexp_ { public:
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
NullValue mkNullValue (  );
inline NullValue IRexp_::toNullValue () const { return dynamic_cast<NullValue_*>((IRexp)this); }

class Address_: public IRexp_ { public:
string value;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
Address mkAddress ( const string& value );
inline Address IRexp_::toAddress () const { return dynamic_cast<Address_*>((IRexp)this); }

class VoidValue_: public IRexp_ { public:
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
VoidValue mkVoidValue (  );
inline VoidValue IRexp_::toVoidValue () const { return dynamic_cast<VoidValue_*>((IRexp)this); }

class FramePointer_: public IRexp_ { public:
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
FramePointer mkFramePointer (  );
inline FramePointer IRexp_::toFramePointer () const { return dynamic_cast<FramePointer_*>((IRexp)this); }

class Closure_: public IRexp_ { public:
string function_name;
IRexp static_link;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
Closure mkClosure ( const string& function_name, const IRexp& static_link );
inline Closure IRexp_::toClosure () const { return dynamic_cast<Closure_*>((IRexp)this); }

class Indexed_: public IRexp_ { public:
IRexp address;
IRexp offset;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
Indexed mkIndexed ( const IRexp& address, const IRexp& offset );
inline Indexed IRexp_::toIndexed () const { return dynamic_cast<Indexed_*>((IRexp)this); }

class TypeSize_: public IRexp_ { public:
Type object_type;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
TypeSize mkTypeSize ( const Type& object_type );
inline TypeSize IRexp_::toTypeSize () const { return dynamic_cast<TypeSize_*>((IRexp)this); }

class Allocate_: public IRexp_ { public:
Type otype;
IRexp size;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
Allocate mkAllocate ( const Type& otype, const IRexp& size );
inline Allocate IRexp_::toAllocate () const { return dynamic_cast<Allocate_*>((IRexp)this); }

class Mem_: public IRexp_ { public:
IRexp address;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
Mem mkMem ( const IRexp& address );
inline Mem IRexp_::toMem () const { return dynamic_cast<Mem_*>((IRexp)this); }

class Binop_: public IRexp_ { public:
string op;
IRexp left;
IRexp right;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
Binop mkBinop ( const string& op, const IRexp& left, const IRexp& right );
inline Binop IRexp_::toBinop () const { return dynamic_cast<Binop_*>((IRexp)this); }

class Unop_: public IRexp_ { public:
string op;
IRexp operand;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
Unop mkUnop ( const string& op, const IRexp& operand );
inline Unop IRexp_::toUnop () const { return dynamic_cast<Unop_*>((IRexp)this); }

class Call_: public IRexp_ { public:
IRexp address;
IRexp static_link;
vector<IRexp> arguments;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
Call mkCall ( const IRexp& address, const IRexp& static_link, const vector<IRexp>& arguments );
inline Call IRexp_::toCall () const { return dynamic_cast<Call_*>((IRexp)this); }

class ESeq_: public IRexp_ { public:
IRstmt stmt;
IRexp value;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
ESeq mkESeq ( const IRstmt& stmt, const IRexp& value );
inline ESeq IRexp_::toESeq () const { return dynamic_cast<ESeq_*>((IRexp)this); }

class Coerce_: public IRexp_ { public:
IRexp value;
Type from_type;
Type to_type;
Node* meta () const;
bool operator== ( const IRexp_ &that ) const;
};
Coerce mkCoerce ( const IRexp& value, const Type& from_type, const Type& to_type );
inline Coerce IRexp_::toCoerce () const { return dynamic_cast<Coerce_*>((IRexp)this); }

class Move_: public IRstmt_ { public:
IRexp destination;
IRexp source;
Node* meta () const;
bool operator== ( const IRstmt_ &that ) const;
};
Move mkMove ( const IRexp& destination, const IRexp& source );
inline Move IRstmt_::toMove () const { return dynamic_cast<Move_*>((IRstmt)this); }

class Label_: public IRstmt_ { public:
string name;
Node* meta () const;
bool operator== ( const IRstmt_ &that ) const;
};
Label mkLabel ( const string& name );
inline Label IRstmt_::toLabel () const { return dynamic_cast<Label_*>((IRstmt)this); }

class Jump_: public IRstmt_ { public:
string label;
Node* meta () const;
bool operator== ( const IRstmt_ &that ) const;
};
Jump mkJump ( const string& label );
inline Jump IRstmt_::toJump () const { return dynamic_cast<Jump_*>((IRstmt)this); }

class CJump_: public IRstmt_ { public:
IRexp condition;
string label;
Node* meta () const;
bool operator== ( const IRstmt_ &that ) const;
};
CJump mkCJump ( const IRexp& condition, const string& label );
inline CJump IRstmt_::toCJump () const { return dynamic_cast<CJump_*>((IRstmt)this); }

class Seq_: public IRstmt_ { public:
vector<IRstmt> stmts;
Node* meta () const;
bool operator== ( const IRstmt_ &that ) const;
};
Seq mkSeq ( const vector<IRstmt>& stmts );
inline Seq IRstmt_::toSeq () const { return dynamic_cast<Seq_*>((IRstmt)this); }

class CallP_: public IRstmt_ { public:
IRexp address;
IRexp static_link;
vector<IRexp> arguments;
Node* meta () const;
bool operator== ( const IRstmt_ &that ) const;
};
CallP mkCallP ( const IRexp& address, const IRexp& static_link, const vector<IRexp>& arguments );
inline CallP IRstmt_::toCallP () const { return dynamic_cast<CallP_*>((IRstmt)this); }

class SystemCall_: public IRstmt_ { public:
string name;
IRexp arg;
Node* meta () const;
bool operator== ( const IRstmt_ &that ) const;
};
SystemCall mkSystemCall ( const string& name, const IRexp& arg );
inline SystemCall IRstmt_::toSystemCall () const { return dynamic_cast<SystemCall_*>((IRstmt)this); }

class Return_: public IRstmt_ { public:
IRexp value;
Node* meta () const;
bool operator== ( const IRstmt_ &that ) const;
};
Return mkReturn ( const IRexp& value );
inline Return IRstmt_::toReturn () const { return dynamic_cast<Return_*>((IRstmt)this); }

class Assert_: public IRstmt_ { public:
IRexp condition;
Node* meta () const;
bool operator== ( const IRstmt_ &that ) const;
};
Assert mkAssert ( const IRexp& condition );
inline Assert IRstmt_::toAssert () const { return dynamic_cast<Assert_*>((IRstmt)this); }

class IRTypeDecl_: public IRdecl_ { public:
string label;
Type hasType;
Node* meta () const;
bool operator== ( const IRdecl_ &that ) const;
};
IRTypeDecl mkIRTypeDecl ( const string& label, const Type& hasType );
inline IRTypeDecl IRdecl_::toIRTypeDecl () const { return dynamic_cast<IRTypeDecl_*>((IRdecl)this); }

class IRFuncDecl_: public IRdecl_ { public:
string label;
vector<Type> formal_params;
Type result_type;
vector<Type> frame;
int level;
vector<IRstmt> body;
Node* meta () const;
bool operator== ( const IRdecl_ &that ) const;
};
IRFuncDecl mkIRFuncDecl ( const string& label, const vector<Type>& formal_params, const Type& result_type, const vector<Type>& frame, const int& level, const vector<IRstmt>& body );
inline IRFuncDecl IRdecl_::toIRFuncDecl () const { return dynamic_cast<IRFuncDecl_*>((IRdecl)this); }

class IntVal_: public Value_ { public:
int value;
Node* meta () const;
bool operator== ( const Value_ &that ) const;
};
IntVal mkIntVal ( const int& value );
inline IntVal Value_::toIntVal () const { return dynamic_cast<IntVal_*>((Value)this); }

class FloatVal_: public Value_ { public:
float value;
Node* meta () const;
bool operator== ( const Value_ &that ) const;
};
FloatVal mkFloatVal ( const float& value );
inline FloatVal Value_::toFloatVal () const { return dynamic_cast<FloatVal_*>((Value)this); }

class BooleanVal_: public Value_ { public:
bool value;
Node* meta () const;
bool operator== ( const Value_ &that ) const;
};
BooleanVal mkBooleanVal ( const bool& value );
inline BooleanVal Value_::toBooleanVal () const { return dynamic_cast<BooleanVal_*>((Value)this); }

class StringVal_: public Value_ { public:
string value;
Node* meta () const;
bool operator== ( const Value_ &that ) const;
};
StringVal mkStringVal ( const string& value );
inline StringVal Value_::toStringVal () const { return dynamic_cast<StringVal_*>((Value)this); }

class VoidVal_: public Value_ { public:
Node* meta () const;
bool operator== ( const Value_ &that ) const;
};
VoidVal mkVoidVal (  );
inline VoidVal Value_::toVoidVal () const { return dynamic_cast<VoidVal_*>((Value)this); }

class VectorVal_: public Value_ { public:
vector<Value> value;
Node* meta () const;
bool operator== ( const Value_ &that ) const;
};
VectorVal mkVectorVal ( const vector<Value>& value );
inline VectorVal Value_::toVectorVal () const { return dynamic_cast<VectorVal_*>((Value)this); }

class RecordVal_: public Value_ { public:
vector<tuple<string,Value>> value;
Node* meta () const;
bool operator== ( const Value_ &that ) const;
};
RecordVal mkRecordVal ( const vector<tuple<string,Value>>& value );
inline RecordVal Value_::toRecordVal () const { return dynamic_cast<RecordVal_*>((Value)this); }

class ClosureVal_: public Value_ { public:
vector<string> args;
Stmt body;
Environment<Value>* env;
Node* meta () const;
bool operator== ( const Value_ &that ) const;
};
ClosureVal mkClosureVal ( const vector<string>& args, const Stmt& body, Environment<Value>* env );
inline ClosureVal Value_::toClosureVal () const { return dynamic_cast<ClosureVal_*>((Value)this); }

Program mkProgram( const BlockSt& body );
#endif
