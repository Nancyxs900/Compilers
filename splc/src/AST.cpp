#include "AST.h"

IntType mkIntType (  ) {
   IntType o = new (GC) IntType_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

ByteType mkByteType (  ) {
   ByteType o = new (GC) ByteType_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

FloatType mkFloatType (  ) {
   FloatType o = new (GC) FloatType_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

StringType mkStringType (  ) {
   StringType o = new (GC) StringType_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

BooleanType mkBooleanType (  ) {
   BooleanType o = new (GC) BooleanType_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

NamedType mkNamedType ( const string& name ) {
   NamedType o = new (GC) NamedType_();
   o->line_number = line_number;
   o->position = position;
   o->name = name;
   return o;
};

ArrayType mkArrayType ( const Type& element_type ) {
   ArrayType o = new (GC) ArrayType_();
   o->line_number = line_number;
   o->position = position;
   o->element_type = element_type;
   return o;
};

RecordType mkRecordType ( const vector<tuple<string,Type>>& components ) {
   RecordType o = new (GC) RecordType_();
   o->line_number = line_number;
   o->position = position;
   o->components = components;
   return o;
};

TupleType mkTupleType ( const vector<Type>& components ) {
   TupleType o = new (GC) TupleType_();
   o->line_number = line_number;
   o->position = position;
   o->components = components;
   return o;
};

FunctionType mkFunctionType ( const vector<Type>& formal_params, const Type& result_type ) {
   FunctionType o = new (GC) FunctionType_();
   o->line_number = line_number;
   o->position = position;
   o->formal_params = formal_params;
   o->result_type = result_type;
   return o;
};

PointerType mkPointerType ( const Type& address ) {
   PointerType o = new (GC) PointerType_();
   o->line_number = line_number;
   o->position = position;
   o->address = address;
   return o;
};

AnyType mkAnyType (  ) {
   AnyType o = new (GC) AnyType_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

NoType mkNoType (  ) {
   NoType o = new (GC) NoType_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

Var mkVar ( const string& name ) {
   Var o = new (GC) Var_();
   o->line_number = line_number;
   o->position = position;
   o->name = name;
   return o;
};

IntConst mkIntConst ( const int& value ) {
   IntConst o = new (GC) IntConst_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

FloatConst mkFloatConst ( const float& value ) {
   FloatConst o = new (GC) FloatConst_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

StringConst mkStringConst ( const string& value ) {
   StringConst o = new (GC) StringConst_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

BooleanConst mkBooleanConst ( const bool& value ) {
   BooleanConst o = new (GC) BooleanConst_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

NullExp mkNullExp (  ) {
   NullExp o = new (GC) NullExp_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

BinOpExp mkBinOpExp ( const string& op, const Expr& left, const Expr& right ) {
   BinOpExp o = new (GC) BinOpExp_();
   o->line_number = line_number;
   o->position = position;
   o->op = op;
   o->left = left;
   o->right = right;
   return o;
};

UnOpExp mkUnOpExp ( const string& op, const Expr& operand ) {
   UnOpExp o = new (GC) UnOpExp_();
   o->line_number = line_number;
   o->position = position;
   o->op = op;
   o->operand = operand;
   return o;
};

ArrayDeref mkArrayDeref ( const Expr& array, const Expr& index ) {
   ArrayDeref o = new (GC) ArrayDeref_();
   o->line_number = line_number;
   o->position = position;
   o->array = array;
   o->index = index;
   return o;
};

RecordDeref mkRecordDeref ( const Expr& record, const string& attribute ) {
   RecordDeref o = new (GC) RecordDeref_();
   o->line_number = line_number;
   o->position = position;
   o->record = record;
   o->attribute = attribute;
   return o;
};

TupleDeref mkTupleDeref ( const Expr& tuple, const int& index ) {
   TupleDeref o = new (GC) TupleDeref_();
   o->line_number = line_number;
   o->position = position;
   o->tuple = tuple;
   o->index = index;
   return o;
};

CallExp mkCallExp ( const string& name, const vector<Expr>& arguments ) {
   CallExp o = new (GC) CallExp_();
   o->line_number = line_number;
   o->position = position;
   o->name = name;
   o->arguments = arguments;
   return o;
};

RecordExp mkRecordExp ( const vector<tuple<string,Expr>>& components ) {
   RecordExp o = new (GC) RecordExp_();
   o->line_number = line_number;
   o->position = position;
   o->components = components;
   return o;
};

ArrayExp mkArrayExp ( const vector<Expr>& elements ) {
   ArrayExp o = new (GC) ArrayExp_();
   o->line_number = line_number;
   o->position = position;
   o->elements = elements;
   return o;
};

ArrayGen mkArrayGen ( const Expr& length, const Expr& value ) {
   ArrayGen o = new (GC) ArrayGen_();
   o->line_number = line_number;
   o->position = position;
   o->length = length;
   o->value = value;
   return o;
};

TupleExp mkTupleExp ( const vector<Expr>& elements ) {
   TupleExp o = new (GC) TupleExp_();
   o->line_number = line_number;
   o->position = position;
   o->elements = elements;
   return o;
};

FunctionExp mkFunctionExp ( const vector<tuple<string,Type>>& formal_params, const Type& result_type, const BlockSt& body ) {
   FunctionExp o = new (GC) FunctionExp_();
   o->line_number = line_number;
   o->position = position;
   o->formal_params = formal_params;
   o->result_type = result_type;
   o->body = body;
   return o;
};

AssignSt mkAssignSt ( const Expr& destination, const Expr& source ) {
   AssignSt o = new (GC) AssignSt_();
   o->line_number = line_number;
   o->position = position;
   o->destination = destination;
   o->source = source;
   return o;
};

CallSt mkCallSt ( const string& name, const vector<Expr>& arguments ) {
   CallSt o = new (GC) CallSt_();
   o->line_number = line_number;
   o->position = position;
   o->name = name;
   o->arguments = arguments;
   return o;
};

ReadSt mkReadSt ( const vector<Expr>& arguments ) {
   ReadSt o = new (GC) ReadSt_();
   o->line_number = line_number;
   o->position = position;
   o->arguments = arguments;
   return o;
};

PrintSt mkPrintSt ( const vector<Expr>& arguments ) {
   PrintSt o = new (GC) PrintSt_();
   o->line_number = line_number;
   o->position = position;
   o->arguments = arguments;
   return o;
};

IfSt mkIfSt ( const Expr& condition, const Stmt& then_stmt, const Stmt& else_stmt ) {
   IfSt o = new (GC) IfSt_();
   o->line_number = line_number;
   o->position = position;
   o->condition = condition;
   o->then_stmt = then_stmt;
   o->else_stmt = else_stmt;
   return o;
};

WhileSt mkWhileSt ( const Expr& condition, const Stmt& body ) {
   WhileSt o = new (GC) WhileSt_();
   o->line_number = line_number;
   o->position = position;
   o->condition = condition;
   o->body = body;
   return o;
};

LoopSt mkLoopSt ( const Stmt& body ) {
   LoopSt o = new (GC) LoopSt_();
   o->line_number = line_number;
   o->position = position;
   o->body = body;
   return o;
};

ForSt mkForSt ( const string& variable, const Expr& initial, const Expr& last, const Expr& increment, const Stmt& body ) {
   ForSt o = new (GC) ForSt_();
   o->line_number = line_number;
   o->position = position;
   o->variable = variable;
   o->initial = initial;
   o->last = last;
   o->increment = increment;
   o->body = body;
   return o;
};

ExitSt mkExitSt (  ) {
   ExitSt o = new (GC) ExitSt_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

ReturnValueSt mkReturnValueSt ( const Expr& value ) {
   ReturnValueSt o = new (GC) ReturnValueSt_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

ReturnSt mkReturnSt (  ) {
   ReturnSt o = new (GC) ReturnSt_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

BlockSt mkBlockSt ( const vector<Stmt>& stmts ) {
   BlockSt o = new (GC) BlockSt_();
   o->line_number = line_number;
   o->position = position;
   o->stmts = stmts;
   return o;
};

TypeDef mkTypeDef ( const string& name, const Type& hasType ) {
   TypeDef o = new (GC) TypeDef_();
   o->line_number = line_number;
   o->position = position;
   o->name = name;
   o->hasType = hasType;
   return o;
};

VarDef mkVarDef ( const string& name, const Type& hasType, const Expr& value ) {
   VarDef o = new (GC) VarDef_();
   o->line_number = line_number;
   o->position = position;
   o->name = name;
   o->hasType = hasType;
   o->value = value;
   return o;
};

FuncDef mkFuncDef ( const string& name, const vector<tuple<string,Type>>& formal_params, const Type& result_type, const BlockSt& body ) {
   FuncDef o = new (GC) FuncDef_();
   o->line_number = line_number;
   o->position = position;
   o->name = name;
   o->formal_params = formal_params;
   o->result_type = result_type;
   o->body = body;
   return o;
};

TypeDeclaration mkTypeDeclaration ( const Type& hastype ) {
   TypeDeclaration o = new (GC) TypeDeclaration_();
   o->line_number = line_number;
   o->position = position;
   o->hastype = hastype;
   return o;
};

VarDeclaration mkVarDeclaration ( const Type& vartype, const int& level, const int& offset ) {
   VarDeclaration o = new (GC) VarDeclaration_();
   o->line_number = line_number;
   o->position = position;
   o->vartype = vartype;
   o->level = level;
   o->offset = offset;
   return o;
};

FuncDeclaration mkFuncDeclaration ( const vector<tuple<string,Type>>& formal_params, const Type& result_type, const string& label, const int& level, const int& available_offset ) {
   FuncDeclaration o = new (GC) FuncDeclaration_();
   o->line_number = line_number;
   o->position = position;
   o->formal_params = formal_params;
   o->result_type = result_type;
   o->label = label;
   o->level = level;
   o->available_offset = available_offset;
   return o;
};

BooleanValue mkBooleanValue ( const bool& value ) {
   BooleanValue o = new (GC) BooleanValue_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

IntValue mkIntValue ( const int& value ) {
   IntValue o = new (GC) IntValue_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

FloatValue mkFloatValue ( const float& value ) {
   FloatValue o = new (GC) FloatValue_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

StringValue mkStringValue ( const string& value ) {
   StringValue o = new (GC) StringValue_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

NullValue mkNullValue (  ) {
   NullValue o = new (GC) NullValue_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

Address mkAddress ( const string& value ) {
   Address o = new (GC) Address_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

VoidValue mkVoidValue (  ) {
   VoidValue o = new (GC) VoidValue_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

FramePointer mkFramePointer (  ) {
   FramePointer o = new (GC) FramePointer_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

Closure mkClosure ( const string& function_name, const IRexp& static_link ) {
   Closure o = new (GC) Closure_();
   o->line_number = line_number;
   o->position = position;
   o->function_name = function_name;
   o->static_link = static_link;
   return o;
};

Indexed mkIndexed ( const IRexp& address, const IRexp& offset ) {
   Indexed o = new (GC) Indexed_();
   o->line_number = line_number;
   o->position = position;
   o->address = address;
   o->offset = offset;
   return o;
};

TypeSize mkTypeSize ( const Type& object_type ) {
   TypeSize o = new (GC) TypeSize_();
   o->line_number = line_number;
   o->position = position;
   o->object_type = object_type;
   return o;
};

Allocate mkAllocate ( const Type& otype, const IRexp& size ) {
   Allocate o = new (GC) Allocate_();
   o->line_number = line_number;
   o->position = position;
   o->otype = otype;
   o->size = size;
   return o;
};

Mem mkMem ( const IRexp& address ) {
   Mem o = new (GC) Mem_();
   o->line_number = line_number;
   o->position = position;
   o->address = address;
   return o;
};

Binop mkBinop ( const string& op, const IRexp& left, const IRexp& right ) {
   Binop o = new (GC) Binop_();
   o->line_number = line_number;
   o->position = position;
   o->op = op;
   o->left = left;
   o->right = right;
   return o;
};

Unop mkUnop ( const string& op, const IRexp& operand ) {
   Unop o = new (GC) Unop_();
   o->line_number = line_number;
   o->position = position;
   o->op = op;
   o->operand = operand;
   return o;
};

Call mkCall ( const IRexp& address, const IRexp& static_link, const vector<IRexp>& arguments ) {
   Call o = new (GC) Call_();
   o->line_number = line_number;
   o->position = position;
   o->address = address;
   o->static_link = static_link;
   o->arguments = arguments;
   return o;
};

ESeq mkESeq ( const IRstmt& stmt, const IRexp& value ) {
   ESeq o = new (GC) ESeq_();
   o->line_number = line_number;
   o->position = position;
   o->stmt = stmt;
   o->value = value;
   return o;
};

Coerce mkCoerce ( const IRexp& value, const Type& from_type, const Type& to_type ) {
   Coerce o = new (GC) Coerce_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   o->from_type = from_type;
   o->to_type = to_type;
   return o;
};

Move mkMove ( const IRexp& destination, const IRexp& source ) {
   Move o = new (GC) Move_();
   o->line_number = line_number;
   o->position = position;
   o->destination = destination;
   o->source = source;
   return o;
};

Label mkLabel ( const string& name ) {
   Label o = new (GC) Label_();
   o->line_number = line_number;
   o->position = position;
   o->name = name;
   return o;
};

Jump mkJump ( const string& label ) {
   Jump o = new (GC) Jump_();
   o->line_number = line_number;
   o->position = position;
   o->label = label;
   return o;
};

CJump mkCJump ( const IRexp& condition, const string& label ) {
   CJump o = new (GC) CJump_();
   o->line_number = line_number;
   o->position = position;
   o->condition = condition;
   o->label = label;
   return o;
};

Seq mkSeq ( const vector<IRstmt>& stmts ) {
   Seq o = new (GC) Seq_();
   o->line_number = line_number;
   o->position = position;
   o->stmts = stmts;
   return o;
};

CallP mkCallP ( const IRexp& address, const IRexp& static_link, const vector<IRexp>& arguments ) {
   CallP o = new (GC) CallP_();
   o->line_number = line_number;
   o->position = position;
   o->address = address;
   o->static_link = static_link;
   o->arguments = arguments;
   return o;
};

SystemCall mkSystemCall ( const string& name, const IRexp& arg ) {
   SystemCall o = new (GC) SystemCall_();
   o->line_number = line_number;
   o->position = position;
   o->name = name;
   o->arg = arg;
   return o;
};

Return mkReturn ( const IRexp& value ) {
   Return o = new (GC) Return_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

Assert mkAssert ( const IRexp& condition ) {
   Assert o = new (GC) Assert_();
   o->line_number = line_number;
   o->position = position;
   o->condition = condition;
   return o;
};

IRTypeDecl mkIRTypeDecl ( const string& label, const Type& hasType ) {
   IRTypeDecl o = new (GC) IRTypeDecl_();
   o->line_number = line_number;
   o->position = position;
   o->label = label;
   o->hasType = hasType;
   return o;
};

IRFuncDecl mkIRFuncDecl ( const string& label, const vector<Type>& formal_params, const Type& result_type, const vector<Type>& frame, const int& level, const vector<IRstmt>& body ) {
   IRFuncDecl o = new (GC) IRFuncDecl_();
   o->line_number = line_number;
   o->position = position;
   o->label = label;
   o->formal_params = formal_params;
   o->result_type = result_type;
   o->frame = frame;
   o->level = level;
   o->body = body;
   return o;
};

IntVal mkIntVal ( const int& value ) {
   IntVal o = new (GC) IntVal_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

FloatVal mkFloatVal ( const float& value ) {
   FloatVal o = new (GC) FloatVal_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

BooleanVal mkBooleanVal ( const bool& value ) {
   BooleanVal o = new (GC) BooleanVal_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

StringVal mkStringVal ( const string& value ) {
   StringVal o = new (GC) StringVal_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

VoidVal mkVoidVal (  ) {
   VoidVal o = new (GC) VoidVal_();
   o->line_number = line_number;
   o->position = position;
   return o;
};

VectorVal mkVectorVal ( const vector<Value>& value ) {
   VectorVal o = new (GC) VectorVal_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

RecordVal mkRecordVal ( const vector<tuple<string,Value>>& value ) {
   RecordVal o = new (GC) RecordVal_();
   o->line_number = line_number;
   o->position = position;
   o->value = value;
   return o;
};

ClosureVal mkClosureVal ( const vector<string>& args, const Stmt& body, Environment<Value>* env ) {
   ClosureVal o = new (GC) ClosureVal_();
   o->line_number = line_number;
   o->position = position;
   o->args = args;
   o->body = body;
   o->env = env;
   return o;
};

Program mkProgram( const BlockSt& body ) {
   Program o = new (GC) Program_();
   o->body = body;
   o->line_number = line_number;
   o->position = position;
   return o;
};
Node* Program_::meta () const {
   return new (GC) NCall("Program",new (GC) vector<Node*>({ (body==nullptr)?nullptr:(body->meta()), new (GC) NInt(line_number), new (GC) NInt(position) }));
};

bool Program_::operator== ( const Program_ &that ) const  {
   return *body == *that.body;
};
Node* IntType_::meta () const {
return new (GC) NId("IntType");
};

bool IntType_::operator== ( const Type_ &that ) const {
   return that.isIntType();
}
Node* ByteType_::meta () const {
return new (GC) NId("ByteType");
};

bool ByteType_::operator== ( const Type_ &that ) const {
   return that.isByteType();
}
Node* FloatType_::meta () const {
return new (GC) NId("FloatType");
};

bool FloatType_::operator== ( const Type_ &that ) const {
   return that.isFloatType();
}
Node* StringType_::meta () const {
return new (GC) NId("StringType");
};

bool StringType_::operator== ( const Type_ &that ) const {
   return that.isStringType();
}
Node* BooleanType_::meta () const {
return new (GC) NId("BooleanType");
};

bool BooleanType_::operator== ( const Type_ &that ) const {
   return that.isBooleanType();
}
Node* NamedType_::meta () const {
   return new (GC) NCall("NamedType",new (GC) vector<Node*>({ new (GC) NString(name) }));
};
bool NamedType_::operator== ( const Type_ &that ) const {
   if (that.isNamedType()) {
      auto that_ = that.toNamedType();
      return name == that_->name;
   } else return false;
};
Node* ArrayType_::meta () const {
   return new (GC) NCall("ArrayType",new (GC) vector<Node*>({ (element_type==nullptr)?nullptr:(element_type->meta()) }));
};
bool ArrayType_::operator== ( const Type_ &that ) const {
   if (that.isArrayType()) {
      auto that_ = that.toArrayType();
      return *element_type == *that_->element_type;
   } else return false;
};
Node* RecordType_::meta () const {
   vector<Node*>* x$1 = new (GC) vector<Node*>();
   for ( auto x$0: components ) {
      x$1->push_back(new (GC) NTuple(new (GC) vector<Node*>({ new (GC) NString(get<0>(x$0)), (get<1>(x$0)==nullptr)?nullptr:(get<1>(x$0)->meta()) })));
   }
   return new (GC) NCall("RecordType",new (GC) vector<Node*>({ new (GC) NVec(x$1) }));
};
bool RecordType_::operator== ( const Type_ &that ) const {
   if (that.isRecordType()) {
      auto that_ = that.toRecordType();
   if (components.size() != that_->components.size()) return false;
   for ( int i = 0; i < components.size(); i++ )
      if (!(get<0>(components[i]) == get<0>(that_->components[i]) && *get<1>(components[i]) == *get<1>(that_->components[i]))) return false;
      return true;
   } else return false;
};
Node* TupleType_::meta () const {
   vector<Node*>* x$3 = new (GC) vector<Node*>();
   for ( auto x$2: components ) {
      x$3->push_back((x$2==nullptr)?nullptr:(x$2->meta()));
   }
   return new (GC) NCall("TupleType",new (GC) vector<Node*>({ new (GC) NVec(x$3) }));
};
bool TupleType_::operator== ( const Type_ &that ) const {
   if (that.isTupleType()) {
      auto that_ = that.toTupleType();
   if (components.size() != that_->components.size()) return false;
   for ( int i = 0; i < components.size(); i++ )
      if (!(*components[i] == *that_->components[i])) return false;
      return true;
   } else return false;
};
Node* FunctionType_::meta () const {
   vector<Node*>* x$5 = new (GC) vector<Node*>();
   for ( auto x$4: formal_params ) {
      x$5->push_back((x$4==nullptr)?nullptr:(x$4->meta()));
   }
   return new (GC) NCall("FunctionType",new (GC) vector<Node*>({ new (GC) NVec(x$5), (result_type==nullptr)?nullptr:(result_type->meta()) }));
};
bool FunctionType_::operator== ( const Type_ &that ) const {
   if (that.isFunctionType()) {
      auto that_ = that.toFunctionType();
   if (formal_params.size() != that_->formal_params.size()) return false;
   for ( int i = 0; i < formal_params.size(); i++ )
      if (!(*formal_params[i] == *that_->formal_params[i])) return false;
      return true && *result_type == *that_->result_type;
   } else return false;
};
Node* PointerType_::meta () const {
   return new (GC) NCall("PointerType",new (GC) vector<Node*>({ (address==nullptr)?nullptr:(address->meta()) }));
};
bool PointerType_::operator== ( const Type_ &that ) const {
   if (that.isPointerType()) {
      auto that_ = that.toPointerType();
      return *address == *that_->address;
   } else return false;
};
Node* AnyType_::meta () const {
return new (GC) NId("AnyType");
};

bool AnyType_::operator== ( const Type_ &that ) const {
   return that.isAnyType();
}
Node* NoType_::meta () const {
return new (GC) NId("NoType");
};

bool NoType_::operator== ( const Type_ &that ) const {
   return that.isNoType();
}
Node* Var_::meta () const {
   return new (GC) NCall("Var",new (GC) vector<Node*>({ new (GC) NString(name) }));
};
bool Var_::operator== ( const Expr_ &that ) const {
   if (that.isVar()) {
      auto that_ = that.toVar();
      return name == that_->name;
   } else return false;
};
Node* IntConst_::meta () const {
   return new (GC) NCall("IntConst",new (GC) vector<Node*>({ new (GC) NInt(value) }));
};
bool IntConst_::operator== ( const Expr_ &that ) const {
   if (that.isIntConst()) {
      auto that_ = that.toIntConst();
      return value == that_->value;
   } else return false;
};
Node* FloatConst_::meta () const {
   return new (GC) NCall("FloatConst",new (GC) vector<Node*>({ new (GC) NFloat(value) }));
};
bool FloatConst_::operator== ( const Expr_ &that ) const {
   if (that.isFloatConst()) {
      auto that_ = that.toFloatConst();
      return value == that_->value;
   } else return false;
};
Node* StringConst_::meta () const {
   return new (GC) NCall("StringConst",new (GC) vector<Node*>({ new (GC) NString(value) }));
};
bool StringConst_::operator== ( const Expr_ &that ) const {
   if (that.isStringConst()) {
      auto that_ = that.toStringConst();
      return value == that_->value;
   } else return false;
};
Node* BooleanConst_::meta () const {
   return new (GC) NCall("BooleanConst",new (GC) vector<Node*>({ new (GC) NBool(value) }));
};
bool BooleanConst_::operator== ( const Expr_ &that ) const {
   if (that.isBooleanConst()) {
      auto that_ = that.toBooleanConst();
      return value == that_->value;
   } else return false;
};
Node* NullExp_::meta () const {
return new (GC) NId("NullExp");
};

bool NullExp_::operator== ( const Expr_ &that ) const {
   return that.isNullExp();
}
Node* BinOpExp_::meta () const {
   return new (GC) NCall("BinOpExp",new (GC) vector<Node*>({ new (GC) NString(op), (left==nullptr)?nullptr:(left->meta()), (right==nullptr)?nullptr:(right->meta()) }));
};
bool BinOpExp_::operator== ( const Expr_ &that ) const {
   if (that.isBinOpExp()) {
      auto that_ = that.toBinOpExp();
      return op == that_->op && *left == *that_->left && *right == *that_->right;
   } else return false;
};
Node* UnOpExp_::meta () const {
   return new (GC) NCall("UnOpExp",new (GC) vector<Node*>({ new (GC) NString(op), (operand==nullptr)?nullptr:(operand->meta()) }));
};
bool UnOpExp_::operator== ( const Expr_ &that ) const {
   if (that.isUnOpExp()) {
      auto that_ = that.toUnOpExp();
      return op == that_->op && *operand == *that_->operand;
   } else return false;
};
Node* ArrayDeref_::meta () const {
   return new (GC) NCall("ArrayDeref",new (GC) vector<Node*>({ (array==nullptr)?nullptr:(array->meta()), (index==nullptr)?nullptr:(index->meta()) }));
};
bool ArrayDeref_::operator== ( const Expr_ &that ) const {
   if (that.isArrayDeref()) {
      auto that_ = that.toArrayDeref();
      return *array == *that_->array && *index == *that_->index;
   } else return false;
};
Node* RecordDeref_::meta () const {
   return new (GC) NCall("RecordDeref",new (GC) vector<Node*>({ (record==nullptr)?nullptr:(record->meta()), new (GC) NString(attribute) }));
};
bool RecordDeref_::operator== ( const Expr_ &that ) const {
   if (that.isRecordDeref()) {
      auto that_ = that.toRecordDeref();
      return *record == *that_->record && attribute == that_->attribute;
   } else return false;
};
Node* TupleDeref_::meta () const {
   return new (GC) NCall("TupleDeref",new (GC) vector<Node*>({ (tuple==nullptr)?nullptr:(tuple->meta()), new (GC) NInt(index) }));
};
bool TupleDeref_::operator== ( const Expr_ &that ) const {
   if (that.isTupleDeref()) {
      auto that_ = that.toTupleDeref();
      return *tuple == *that_->tuple && index == that_->index;
   } else return false;
};
Node* CallExp_::meta () const {
   vector<Node*>* x$7 = new (GC) vector<Node*>();
   for ( auto x$6: arguments ) {
      x$7->push_back((x$6==nullptr)?nullptr:(x$6->meta()));
   }
   return new (GC) NCall("CallExp",new (GC) vector<Node*>({ new (GC) NString(name), new (GC) NVec(x$7) }));
};
bool CallExp_::operator== ( const Expr_ &that ) const {
   if (that.isCallExp()) {
      auto that_ = that.toCallExp();
   if (arguments.size() != that_->arguments.size()) return false;
   for ( int i = 0; i < arguments.size(); i++ )
      if (!(*arguments[i] == *that_->arguments[i])) return false;
      return name == that_->name && true;
   } else return false;
};
Node* RecordExp_::meta () const {
   vector<Node*>* x$9 = new (GC) vector<Node*>();
   for ( auto x$8: components ) {
      x$9->push_back(new (GC) NTuple(new (GC) vector<Node*>({ new (GC) NString(get<0>(x$8)), (get<1>(x$8)==nullptr)?nullptr:(get<1>(x$8)->meta()) })));
   }
   return new (GC) NCall("RecordExp",new (GC) vector<Node*>({ new (GC) NVec(x$9) }));
};
bool RecordExp_::operator== ( const Expr_ &that ) const {
   if (that.isRecordExp()) {
      auto that_ = that.toRecordExp();
   if (components.size() != that_->components.size()) return false;
   for ( int i = 0; i < components.size(); i++ )
      if (!(get<0>(components[i]) == get<0>(that_->components[i]) && *get<1>(components[i]) == *get<1>(that_->components[i]))) return false;
      return true;
   } else return false;
};
Node* ArrayExp_::meta () const {
   vector<Node*>* x$11 = new (GC) vector<Node*>();
   for ( auto x$10: elements ) {
      x$11->push_back((x$10==nullptr)?nullptr:(x$10->meta()));
   }
   return new (GC) NCall("ArrayExp",new (GC) vector<Node*>({ new (GC) NVec(x$11) }));
};
bool ArrayExp_::operator== ( const Expr_ &that ) const {
   if (that.isArrayExp()) {
      auto that_ = that.toArrayExp();
   if (elements.size() != that_->elements.size()) return false;
   for ( int i = 0; i < elements.size(); i++ )
      if (!(*elements[i] == *that_->elements[i])) return false;
      return true;
   } else return false;
};
Node* ArrayGen_::meta () const {
   return new (GC) NCall("ArrayGen",new (GC) vector<Node*>({ (length==nullptr)?nullptr:(length->meta()), (value==nullptr)?nullptr:(value->meta()) }));
};
bool ArrayGen_::operator== ( const Expr_ &that ) const {
   if (that.isArrayGen()) {
      auto that_ = that.toArrayGen();
      return *length == *that_->length && *value == *that_->value;
   } else return false;
};
Node* TupleExp_::meta () const {
   vector<Node*>* x$13 = new (GC) vector<Node*>();
   for ( auto x$12: elements ) {
      x$13->push_back((x$12==nullptr)?nullptr:(x$12->meta()));
   }
   return new (GC) NCall("TupleExp",new (GC) vector<Node*>({ new (GC) NVec(x$13) }));
};
bool TupleExp_::operator== ( const Expr_ &that ) const {
   if (that.isTupleExp()) {
      auto that_ = that.toTupleExp();
   if (elements.size() != that_->elements.size()) return false;
   for ( int i = 0; i < elements.size(); i++ )
      if (!(*elements[i] == *that_->elements[i])) return false;
      return true;
   } else return false;
};
Node* FunctionExp_::meta () const {
   vector<Node*>* x$15 = new (GC) vector<Node*>();
   for ( auto x$14: formal_params ) {
      x$15->push_back(new (GC) NTuple(new (GC) vector<Node*>({ new (GC) NString(get<0>(x$14)), (get<1>(x$14)==nullptr)?nullptr:(get<1>(x$14)->meta()) })));
   }
   return new (GC) NCall("FunctionExp",new (GC) vector<Node*>({ new (GC) NVec(x$15), (result_type==nullptr)?nullptr:(result_type->meta()), (body==nullptr)?nullptr:(body->meta()) }));
};
bool FunctionExp_::operator== ( const Expr_ &that ) const {
   if (that.isFunctionExp()) {
      auto that_ = that.toFunctionExp();
   if (formal_params.size() != that_->formal_params.size()) return false;
   for ( int i = 0; i < formal_params.size(); i++ )
      if (!(get<0>(formal_params[i]) == get<0>(that_->formal_params[i]) && *get<1>(formal_params[i]) == *get<1>(that_->formal_params[i]))) return false;
      return true && *result_type == *that_->result_type && *body == *that_->body;
   } else return false;
};
Node* AssignSt_::meta () const {
   return new (GC) NCall("AssignSt",new (GC) vector<Node*>({ (destination==nullptr)?nullptr:(destination->meta()), (source==nullptr)?nullptr:(source->meta()) }));
};
bool AssignSt_::operator== ( const Stmt_ &that ) const {
   if (that.isAssignSt()) {
      auto that_ = that.toAssignSt();
      return *destination == *that_->destination && *source == *that_->source;
   } else return false;
};
Node* CallSt_::meta () const {
   vector<Node*>* x$17 = new (GC) vector<Node*>();
   for ( auto x$16: arguments ) {
      x$17->push_back((x$16==nullptr)?nullptr:(x$16->meta()));
   }
   return new (GC) NCall("CallSt",new (GC) vector<Node*>({ new (GC) NString(name), new (GC) NVec(x$17) }));
};
bool CallSt_::operator== ( const Stmt_ &that ) const {
   if (that.isCallSt()) {
      auto that_ = that.toCallSt();
   if (arguments.size() != that_->arguments.size()) return false;
   for ( int i = 0; i < arguments.size(); i++ )
      if (!(*arguments[i] == *that_->arguments[i])) return false;
      return name == that_->name && true;
   } else return false;
};
Node* ReadSt_::meta () const {
   vector<Node*>* x$19 = new (GC) vector<Node*>();
   for ( auto x$18: arguments ) {
      x$19->push_back((x$18==nullptr)?nullptr:(x$18->meta()));
   }
   return new (GC) NCall("ReadSt",new (GC) vector<Node*>({ new (GC) NVec(x$19) }));
};
bool ReadSt_::operator== ( const Stmt_ &that ) const {
   if (that.isReadSt()) {
      auto that_ = that.toReadSt();
   if (arguments.size() != that_->arguments.size()) return false;
   for ( int i = 0; i < arguments.size(); i++ )
      if (!(*arguments[i] == *that_->arguments[i])) return false;
      return true;
   } else return false;
};
Node* PrintSt_::meta () const {
   vector<Node*>* x$21 = new (GC) vector<Node*>();
   for ( auto x$20: arguments ) {
      x$21->push_back((x$20==nullptr)?nullptr:(x$20->meta()));
   }
   return new (GC) NCall("PrintSt",new (GC) vector<Node*>({ new (GC) NVec(x$21) }));
};
bool PrintSt_::operator== ( const Stmt_ &that ) const {
   if (that.isPrintSt()) {
      auto that_ = that.toPrintSt();
   if (arguments.size() != that_->arguments.size()) return false;
   for ( int i = 0; i < arguments.size(); i++ )
      if (!(*arguments[i] == *that_->arguments[i])) return false;
      return true;
   } else return false;
};
Node* IfSt_::meta () const {
   return new (GC) NCall("IfSt",new (GC) vector<Node*>({ (condition==nullptr)?nullptr:(condition->meta()), (then_stmt==nullptr)?nullptr:(then_stmt->meta()), (else_stmt==nullptr)?nullptr:(else_stmt->meta()) }));
};
bool IfSt_::operator== ( const Stmt_ &that ) const {
   if (that.isIfSt()) {
      auto that_ = that.toIfSt();
      return *condition == *that_->condition && *then_stmt == *that_->then_stmt && *else_stmt == *that_->else_stmt;
   } else return false;
};
Node* WhileSt_::meta () const {
   return new (GC) NCall("WhileSt",new (GC) vector<Node*>({ (condition==nullptr)?nullptr:(condition->meta()), (body==nullptr)?nullptr:(body->meta()) }));
};
bool WhileSt_::operator== ( const Stmt_ &that ) const {
   if (that.isWhileSt()) {
      auto that_ = that.toWhileSt();
      return *condition == *that_->condition && *body == *that_->body;
   } else return false;
};
Node* LoopSt_::meta () const {
   return new (GC) NCall("LoopSt",new (GC) vector<Node*>({ (body==nullptr)?nullptr:(body->meta()) }));
};
bool LoopSt_::operator== ( const Stmt_ &that ) const {
   if (that.isLoopSt()) {
      auto that_ = that.toLoopSt();
      return *body == *that_->body;
   } else return false;
};
Node* ForSt_::meta () const {
   return new (GC) NCall("ForSt",new (GC) vector<Node*>({ new (GC) NString(variable), (initial==nullptr)?nullptr:(initial->meta()), (last==nullptr)?nullptr:(last->meta()), (increment==nullptr)?nullptr:(increment->meta()), (body==nullptr)?nullptr:(body->meta()) }));
};
bool ForSt_::operator== ( const Stmt_ &that ) const {
   if (that.isForSt()) {
      auto that_ = that.toForSt();
      return variable == that_->variable && *initial == *that_->initial && *last == *that_->last && *increment == *that_->increment && *body == *that_->body;
   } else return false;
};
Node* ExitSt_::meta () const {
return new (GC) NId("ExitSt");
};

bool ExitSt_::operator== ( const Stmt_ &that ) const {
   return that.isExitSt();
}
Node* ReturnValueSt_::meta () const {
   return new (GC) NCall("ReturnValueSt",new (GC) vector<Node*>({ (value==nullptr)?nullptr:(value->meta()) }));
};
bool ReturnValueSt_::operator== ( const Stmt_ &that ) const {
   if (that.isReturnValueSt()) {
      auto that_ = that.toReturnValueSt();
      return *value == *that_->value;
   } else return false;
};
Node* ReturnSt_::meta () const {
return new (GC) NId("ReturnSt");
};

bool ReturnSt_::operator== ( const Stmt_ &that ) const {
   return that.isReturnSt();
}
Node* BlockSt_::meta () const {
   vector<Node*>* x$23 = new (GC) vector<Node*>();
   for ( auto x$22: stmts ) {
      x$23->push_back((x$22==nullptr)?nullptr:(x$22->meta()));
   }
   return new (GC) NCall("BlockSt",new (GC) vector<Node*>({ new (GC) NVec(x$23) }));
};
bool BlockSt_::operator== ( const Stmt_ &that ) const {
   if (that.isBlockSt()) {
      auto that_ = that.toBlockSt();
   if (stmts.size() != that_->stmts.size()) return false;
   for ( int i = 0; i < stmts.size(); i++ )
      if (!(*stmts[i] == *that_->stmts[i])) return false;
      return true;
   } else return false;
};
Node* TypeDef_::meta () const {
   return new (GC) NCall("TypeDef",new (GC) vector<Node*>({ new (GC) NString(name), (hasType==nullptr)?nullptr:(hasType->meta()) }));
};
bool TypeDef_::operator== ( const Stmt_ &that ) const {
   if (that.isTypeDef()) {
      auto that_ = that.toTypeDef();
      return name == that_->name && *hasType == *that_->hasType;
   } else return false;
};
Node* VarDef_::meta () const {
   return new (GC) NCall("VarDef",new (GC) vector<Node*>({ new (GC) NString(name), (hasType==nullptr)?nullptr:(hasType->meta()), (value==nullptr)?nullptr:(value->meta()) }));
};
bool VarDef_::operator== ( const Stmt_ &that ) const {
   if (that.isVarDef()) {
      auto that_ = that.toVarDef();
      return name == that_->name && *hasType == *that_->hasType && *value == *that_->value;
   } else return false;
};
Node* FuncDef_::meta () const {
   vector<Node*>* x$25 = new (GC) vector<Node*>();
   for ( auto x$24: formal_params ) {
      x$25->push_back(new (GC) NTuple(new (GC) vector<Node*>({ new (GC) NString(get<0>(x$24)), (get<1>(x$24)==nullptr)?nullptr:(get<1>(x$24)->meta()) })));
   }
   return new (GC) NCall("FuncDef",new (GC) vector<Node*>({ new (GC) NString(name), new (GC) NVec(x$25), (result_type==nullptr)?nullptr:(result_type->meta()), (body==nullptr)?nullptr:(body->meta()) }));
};
bool FuncDef_::operator== ( const Stmt_ &that ) const {
   if (that.isFuncDef()) {
      auto that_ = that.toFuncDef();
   if (formal_params.size() != that_->formal_params.size()) return false;
   for ( int i = 0; i < formal_params.size(); i++ )
      if (!(get<0>(formal_params[i]) == get<0>(that_->formal_params[i]) && *get<1>(formal_params[i]) == *get<1>(that_->formal_params[i]))) return false;
      return name == that_->name && true && *result_type == *that_->result_type && *body == *that_->body;
   } else return false;
};
Node* TypeDeclaration_::meta () const {
   return new (GC) NCall("TypeDeclaration",new (GC) vector<Node*>({ (hastype==nullptr)?nullptr:(hastype->meta()) }));
};
bool TypeDeclaration_::operator== ( const Declaration_ &that ) const {
   if (that.isTypeDeclaration()) {
      auto that_ = that.toTypeDeclaration();
      return *hastype == *that_->hastype;
   } else return false;
};
Node* VarDeclaration_::meta () const {
   return new (GC) NCall("VarDeclaration",new (GC) vector<Node*>({ (vartype==nullptr)?nullptr:(vartype->meta()), new (GC) NInt(level), new (GC) NInt(offset) }));
};
bool VarDeclaration_::operator== ( const Declaration_ &that ) const {
   if (that.isVarDeclaration()) {
      auto that_ = that.toVarDeclaration();
      return *vartype == *that_->vartype && level == that_->level && offset == that_->offset;
   } else return false;
};
Node* FuncDeclaration_::meta () const {
   vector<Node*>* x$27 = new (GC) vector<Node*>();
   for ( auto x$26: formal_params ) {
      x$27->push_back(new (GC) NTuple(new (GC) vector<Node*>({ new (GC) NString(get<0>(x$26)), (get<1>(x$26)==nullptr)?nullptr:(get<1>(x$26)->meta()) })));
   }
   return new (GC) NCall("FuncDeclaration",new (GC) vector<Node*>({ new (GC) NVec(x$27), (result_type==nullptr)?nullptr:(result_type->meta()), new (GC) NString(label), new (GC) NInt(level), new (GC) NInt(available_offset) }));
};
bool FuncDeclaration_::operator== ( const Declaration_ &that ) const {
   if (that.isFuncDeclaration()) {
      auto that_ = that.toFuncDeclaration();
   if (formal_params.size() != that_->formal_params.size()) return false;
   for ( int i = 0; i < formal_params.size(); i++ )
      if (!(get<0>(formal_params[i]) == get<0>(that_->formal_params[i]) && *get<1>(formal_params[i]) == *get<1>(that_->formal_params[i]))) return false;
      return true && *result_type == *that_->result_type && label == that_->label && level == that_->level && available_offset == that_->available_offset;
   } else return false;
};
Node* BooleanValue_::meta () const {
   return new (GC) NCall("BooleanValue",new (GC) vector<Node*>({ new (GC) NBool(value) }));
};
bool BooleanValue_::operator== ( const IRexp_ &that ) const {
   if (that.isBooleanValue()) {
      auto that_ = that.toBooleanValue();
      return value == that_->value;
   } else return false;
};
Node* IntValue_::meta () const {
   return new (GC) NCall("IntValue",new (GC) vector<Node*>({ new (GC) NInt(value) }));
};
bool IntValue_::operator== ( const IRexp_ &that ) const {
   if (that.isIntValue()) {
      auto that_ = that.toIntValue();
      return value == that_->value;
   } else return false;
};
Node* FloatValue_::meta () const {
   return new (GC) NCall("FloatValue",new (GC) vector<Node*>({ new (GC) NFloat(value) }));
};
bool FloatValue_::operator== ( const IRexp_ &that ) const {
   if (that.isFloatValue()) {
      auto that_ = that.toFloatValue();
      return value == that_->value;
   } else return false;
};
Node* StringValue_::meta () const {
   return new (GC) NCall("StringValue",new (GC) vector<Node*>({ new (GC) NString(value) }));
};
bool StringValue_::operator== ( const IRexp_ &that ) const {
   if (that.isStringValue()) {
      auto that_ = that.toStringValue();
      return value == that_->value;
   } else return false;
};
Node* NullValue_::meta () const {
return new (GC) NId("NullValue");
};

bool NullValue_::operator== ( const IRexp_ &that ) const {
   return that.isNullValue();
}
Node* Address_::meta () const {
   return new (GC) NCall("Address",new (GC) vector<Node*>({ new (GC) NString(value) }));
};
bool Address_::operator== ( const IRexp_ &that ) const {
   if (that.isAddress()) {
      auto that_ = that.toAddress();
      return value == that_->value;
   } else return false;
};
Node* VoidValue_::meta () const {
return new (GC) NId("VoidValue");
};

bool VoidValue_::operator== ( const IRexp_ &that ) const {
   return that.isVoidValue();
}
Node* FramePointer_::meta () const {
return new (GC) NId("FramePointer");
};

bool FramePointer_::operator== ( const IRexp_ &that ) const {
   return that.isFramePointer();
}
Node* Closure_::meta () const {
   return new (GC) NCall("Closure",new (GC) vector<Node*>({ new (GC) NString(function_name), (static_link==nullptr)?nullptr:(static_link->meta()) }));
};
bool Closure_::operator== ( const IRexp_ &that ) const {
   if (that.isClosure()) {
      auto that_ = that.toClosure();
      return function_name == that_->function_name && *static_link == *that_->static_link;
   } else return false;
};
Node* Indexed_::meta () const {
   return new (GC) NCall("Indexed",new (GC) vector<Node*>({ (address==nullptr)?nullptr:(address->meta()), (offset==nullptr)?nullptr:(offset->meta()) }));
};
bool Indexed_::operator== ( const IRexp_ &that ) const {
   if (that.isIndexed()) {
      auto that_ = that.toIndexed();
      return *address == *that_->address && *offset == *that_->offset;
   } else return false;
};
Node* TypeSize_::meta () const {
   return new (GC) NCall("TypeSize",new (GC) vector<Node*>({ (object_type==nullptr)?nullptr:(object_type->meta()) }));
};
bool TypeSize_::operator== ( const IRexp_ &that ) const {
   if (that.isTypeSize()) {
      auto that_ = that.toTypeSize();
      return *object_type == *that_->object_type;
   } else return false;
};
Node* Allocate_::meta () const {
   return new (GC) NCall("Allocate",new (GC) vector<Node*>({ (otype==nullptr)?nullptr:(otype->meta()), (size==nullptr)?nullptr:(size->meta()) }));
};
bool Allocate_::operator== ( const IRexp_ &that ) const {
   if (that.isAllocate()) {
      auto that_ = that.toAllocate();
      return *otype == *that_->otype && *size == *that_->size;
   } else return false;
};
Node* Mem_::meta () const {
   return new (GC) NCall("Mem",new (GC) vector<Node*>({ (address==nullptr)?nullptr:(address->meta()) }));
};
bool Mem_::operator== ( const IRexp_ &that ) const {
   if (that.isMem()) {
      auto that_ = that.toMem();
      return *address == *that_->address;
   } else return false;
};
Node* Binop_::meta () const {
   return new (GC) NCall("Binop",new (GC) vector<Node*>({ new (GC) NString(op), (left==nullptr)?nullptr:(left->meta()), (right==nullptr)?nullptr:(right->meta()) }));
};
bool Binop_::operator== ( const IRexp_ &that ) const {
   if (that.isBinop()) {
      auto that_ = that.toBinop();
      return op == that_->op && *left == *that_->left && *right == *that_->right;
   } else return false;
};
Node* Unop_::meta () const {
   return new (GC) NCall("Unop",new (GC) vector<Node*>({ new (GC) NString(op), (operand==nullptr)?nullptr:(operand->meta()) }));
};
bool Unop_::operator== ( const IRexp_ &that ) const {
   if (that.isUnop()) {
      auto that_ = that.toUnop();
      return op == that_->op && *operand == *that_->operand;
   } else return false;
};
Node* Call_::meta () const {
   vector<Node*>* x$29 = new (GC) vector<Node*>();
   for ( auto x$28: arguments ) {
      x$29->push_back((x$28==nullptr)?nullptr:(x$28->meta()));
   }
   return new (GC) NCall("Call",new (GC) vector<Node*>({ (address==nullptr)?nullptr:(address->meta()), (static_link==nullptr)?nullptr:(static_link->meta()), new (GC) NVec(x$29) }));
};
bool Call_::operator== ( const IRexp_ &that ) const {
   if (that.isCall()) {
      auto that_ = that.toCall();
   if (arguments.size() != that_->arguments.size()) return false;
   for ( int i = 0; i < arguments.size(); i++ )
      if (!(*arguments[i] == *that_->arguments[i])) return false;
      return *address == *that_->address && *static_link == *that_->static_link && true;
   } else return false;
};
Node* ESeq_::meta () const {
   return new (GC) NCall("ESeq",new (GC) vector<Node*>({ (stmt==nullptr)?nullptr:(stmt->meta()), (value==nullptr)?nullptr:(value->meta()) }));
};
bool ESeq_::operator== ( const IRexp_ &that ) const {
   if (that.isESeq()) {
      auto that_ = that.toESeq();
      return *stmt == *that_->stmt && *value == *that_->value;
   } else return false;
};
Node* Coerce_::meta () const {
   return new (GC) NCall("Coerce",new (GC) vector<Node*>({ (value==nullptr)?nullptr:(value->meta()), (from_type==nullptr)?nullptr:(from_type->meta()), (to_type==nullptr)?nullptr:(to_type->meta()) }));
};
bool Coerce_::operator== ( const IRexp_ &that ) const {
   if (that.isCoerce()) {
      auto that_ = that.toCoerce();
      return *value == *that_->value && *from_type == *that_->from_type && *to_type == *that_->to_type;
   } else return false;
};
Node* Move_::meta () const {
   return new (GC) NCall("Move",new (GC) vector<Node*>({ (destination==nullptr)?nullptr:(destination->meta()), (source==nullptr)?nullptr:(source->meta()) }));
};
bool Move_::operator== ( const IRstmt_ &that ) const {
   if (that.isMove()) {
      auto that_ = that.toMove();
      return *destination == *that_->destination && *source == *that_->source;
   } else return false;
};
Node* Label_::meta () const {
   return new (GC) NCall("Label",new (GC) vector<Node*>({ new (GC) NString(name) }));
};
bool Label_::operator== ( const IRstmt_ &that ) const {
   if (that.isLabel()) {
      auto that_ = that.toLabel();
      return name == that_->name;
   } else return false;
};
Node* Jump_::meta () const {
   return new (GC) NCall("Jump",new (GC) vector<Node*>({ new (GC) NString(label) }));
};
bool Jump_::operator== ( const IRstmt_ &that ) const {
   if (that.isJump()) {
      auto that_ = that.toJump();
      return label == that_->label;
   } else return false;
};
Node* CJump_::meta () const {
   return new (GC) NCall("CJump",new (GC) vector<Node*>({ (condition==nullptr)?nullptr:(condition->meta()), new (GC) NString(label) }));
};
bool CJump_::operator== ( const IRstmt_ &that ) const {
   if (that.isCJump()) {
      auto that_ = that.toCJump();
      return *condition == *that_->condition && label == that_->label;
   } else return false;
};
Node* Seq_::meta () const {
   vector<Node*>* x$31 = new (GC) vector<Node*>();
   for ( auto x$30: stmts ) {
      x$31->push_back((x$30==nullptr)?nullptr:(x$30->meta()));
   }
   return new (GC) NCall("Seq",new (GC) vector<Node*>({ new (GC) NVec(x$31) }));
};
bool Seq_::operator== ( const IRstmt_ &that ) const {
   if (that.isSeq()) {
      auto that_ = that.toSeq();
   if (stmts.size() != that_->stmts.size()) return false;
   for ( int i = 0; i < stmts.size(); i++ )
      if (!(*stmts[i] == *that_->stmts[i])) return false;
      return true;
   } else return false;
};
Node* CallP_::meta () const {
   vector<Node*>* x$33 = new (GC) vector<Node*>();
   for ( auto x$32: arguments ) {
      x$33->push_back((x$32==nullptr)?nullptr:(x$32->meta()));
   }
   return new (GC) NCall("CallP",new (GC) vector<Node*>({ (address==nullptr)?nullptr:(address->meta()), (static_link==nullptr)?nullptr:(static_link->meta()), new (GC) NVec(x$33) }));
};
bool CallP_::operator== ( const IRstmt_ &that ) const {
   if (that.isCallP()) {
      auto that_ = that.toCallP();
   if (arguments.size() != that_->arguments.size()) return false;
   for ( int i = 0; i < arguments.size(); i++ )
      if (!(*arguments[i] == *that_->arguments[i])) return false;
      return *address == *that_->address && *static_link == *that_->static_link && true;
   } else return false;
};
Node* SystemCall_::meta () const {
   return new (GC) NCall("SystemCall",new (GC) vector<Node*>({ new (GC) NString(name), (arg==nullptr)?nullptr:(arg->meta()) }));
};
bool SystemCall_::operator== ( const IRstmt_ &that ) const {
   if (that.isSystemCall()) {
      auto that_ = that.toSystemCall();
      return name == that_->name && *arg == *that_->arg;
   } else return false;
};
Node* Return_::meta () const {
   return new (GC) NCall("Return",new (GC) vector<Node*>({ (value==nullptr)?nullptr:(value->meta()) }));
};
bool Return_::operator== ( const IRstmt_ &that ) const {
   if (that.isReturn()) {
      auto that_ = that.toReturn();
      return *value == *that_->value;
   } else return false;
};
Node* Assert_::meta () const {
   return new (GC) NCall("Assert",new (GC) vector<Node*>({ (condition==nullptr)?nullptr:(condition->meta()) }));
};
bool Assert_::operator== ( const IRstmt_ &that ) const {
   if (that.isAssert()) {
      auto that_ = that.toAssert();
      return *condition == *that_->condition;
   } else return false;
};
Node* IRTypeDecl_::meta () const {
   return new (GC) NCall("IRTypeDecl",new (GC) vector<Node*>({ new (GC) NString(label), (hasType==nullptr)?nullptr:(hasType->meta()) }));
};
bool IRTypeDecl_::operator== ( const IRdecl_ &that ) const {
   if (that.isIRTypeDecl()) {
      auto that_ = that.toIRTypeDecl();
      return label == that_->label && *hasType == *that_->hasType;
   } else return false;
};
Node* IRFuncDecl_::meta () const {
   vector<Node*>* x$35 = new (GC) vector<Node*>();
   for ( auto x$34: formal_params ) {
      x$35->push_back((x$34==nullptr)?nullptr:(x$34->meta()));
   }
   vector<Node*>* x$37 = new (GC) vector<Node*>();
   for ( auto x$36: frame ) {
      x$37->push_back((x$36==nullptr)?nullptr:(x$36->meta()));
   }
   vector<Node*>* x$39 = new (GC) vector<Node*>();
   for ( auto x$38: body ) {
      x$39->push_back((x$38==nullptr)?nullptr:(x$38->meta()));
   }
   return new (GC) NCall("IRFuncDecl",new (GC) vector<Node*>({ new (GC) NString(label), new (GC) NVec(x$35), (result_type==nullptr)?nullptr:(result_type->meta()), new (GC) NVec(x$37), new (GC) NInt(level), new (GC) NVec(x$39) }));
};
bool IRFuncDecl_::operator== ( const IRdecl_ &that ) const {
   if (that.isIRFuncDecl()) {
      auto that_ = that.toIRFuncDecl();
   if (formal_params.size() != that_->formal_params.size()) return false;
   for ( int i = 0; i < formal_params.size(); i++ )
      if (!(*formal_params[i] == *that_->formal_params[i])) return false;
   if (frame.size() != that_->frame.size()) return false;
   for ( int i = 0; i < frame.size(); i++ )
      if (!(*frame[i] == *that_->frame[i])) return false;
   if (body.size() != that_->body.size()) return false;
   for ( int i = 0; i < body.size(); i++ )
      if (!(*body[i] == *that_->body[i])) return false;
      return label == that_->label && true && *result_type == *that_->result_type && true && level == that_->level && true;
   } else return false;
};
Node* IntVal_::meta () const {
   return new (GC) NCall("IntVal",new (GC) vector<Node*>({ new (GC) NInt(value) }));
};
bool IntVal_::operator== ( const Value_ &that ) const {
   if (that.isIntVal()) {
      auto that_ = that.toIntVal();
      return value == that_->value;
   } else return false;
};
Node* FloatVal_::meta () const {
   return new (GC) NCall("FloatVal",new (GC) vector<Node*>({ new (GC) NFloat(value) }));
};
bool FloatVal_::operator== ( const Value_ &that ) const {
   if (that.isFloatVal()) {
      auto that_ = that.toFloatVal();
      return value == that_->value;
   } else return false;
};
Node* BooleanVal_::meta () const {
   return new (GC) NCall("BooleanVal",new (GC) vector<Node*>({ new (GC) NBool(value) }));
};
bool BooleanVal_::operator== ( const Value_ &that ) const {
   if (that.isBooleanVal()) {
      auto that_ = that.toBooleanVal();
      return value == that_->value;
   } else return false;
};
Node* StringVal_::meta () const {
   return new (GC) NCall("StringVal",new (GC) vector<Node*>({ new (GC) NString(value) }));
};
bool StringVal_::operator== ( const Value_ &that ) const {
   if (that.isStringVal()) {
      auto that_ = that.toStringVal();
      return value == that_->value;
   } else return false;
};
Node* VoidVal_::meta () const {
return new (GC) NId("VoidVal");
};

bool VoidVal_::operator== ( const Value_ &that ) const {
   return that.isVoidVal();
}
Node* VectorVal_::meta () const {
   vector<Node*>* x$41 = new (GC) vector<Node*>();
   for ( auto x$40: value ) {
      x$41->push_back((x$40==nullptr)?nullptr:(x$40->meta()));
   }
   return new (GC) NCall("VectorVal",new (GC) vector<Node*>({ new (GC) NVec(x$41) }));
};
bool VectorVal_::operator== ( const Value_ &that ) const {
   if (that.isVectorVal()) {
      auto that_ = that.toVectorVal();
   if (value.size() != that_->value.size()) return false;
   for ( int i = 0; i < value.size(); i++ )
      if (!(*value[i] == *that_->value[i])) return false;
      return true;
   } else return false;
};
Node* RecordVal_::meta () const {
   vector<Node*>* x$43 = new (GC) vector<Node*>();
   for ( auto x$42: value ) {
      x$43->push_back(new (GC) NTuple(new (GC) vector<Node*>({ new (GC) NString(get<0>(x$42)), (get<1>(x$42)==nullptr)?nullptr:(get<1>(x$42)->meta()) })));
   }
   return new (GC) NCall("RecordVal",new (GC) vector<Node*>({ new (GC) NVec(x$43) }));
};
bool RecordVal_::operator== ( const Value_ &that ) const {
   if (that.isRecordVal()) {
      auto that_ = that.toRecordVal();
   if (value.size() != that_->value.size()) return false;
   for ( int i = 0; i < value.size(); i++ )
      if (!(get<0>(value[i]) == get<0>(that_->value[i]) && *get<1>(value[i]) == *get<1>(that_->value[i]))) return false;
      return true;
   } else return false;
};
Node* ClosureVal_::meta () const {
   vector<Node*>* x$45 = new (GC) vector<Node*>();
   for ( auto x$44: args ) {
      x$45->push_back(new (GC) NString(x$44));
   }
   return new (GC) NCall("ClosureVal",new (GC) vector<Node*>({ new (GC) NVec(x$45), (body==nullptr)?nullptr:(body->meta()), new (GC) NId("Environment") }));
};
bool ClosureVal_::operator== ( const Value_ &that ) const {
   if (that.isClosureVal()) {
      auto that_ = that.toClosureVal();
   if (args.size() != that_->args.size()) return false;
   for ( int i = 0; i < args.size(); i++ )
      if (!(args[i] == that_->args[i])) return false;
      return true && *body == *that_->body && true;
   } else return false;
};
