#include <iostream>
#include <list>
#include "Node.h"
#include "AST.h"

extern bool trace_typecheck;
extern int tabs;

/** symbol table to store declarations */
Environment<Declaration>* st = new (GC) Environment<Declaration>();

Type int_type = mkIntType();
Type float_type = mkFloatType();
Type bool_type = mkBooleanType();
Type string_type = mkStringType();
Type any_type = mkAnyType();


int clear_tabs () {
  tabs = 0;
  return tabs;
}

#define type_error(e,msg) throw runtime_error("Typechecking error on line "+to_string(e->line_number)+" at "+to_string(e->position+clear_tabs())+": "+msg)

/** Print the type into a string (used for printing the result) */
string toString ( Type v ) {
  if (v->isIntType()) return "int";
  else if (v->isFloatType()) return "float";
  else if (v->isStringType()) return "string";
  else if (v->isBooleanType()) return "boolean";
  else if (v->isArrayType())
    return "array["+toString(v->toArrayType()->element_type)+"]";
  else if (v->isTupleType()) {
    auto z = v->toTupleType();
    string s = "( ";
    int i = 0;
    for ( auto t: z->components ) {
      if (i > 0) s += ", ";
      s += toString(t);
      i++;
    }
    return s+" )";
  } else if (v->isRecordType()) {
    auto z = v->toRecordType();
    string s = "{ ";
    int i = 0;
    for ( auto t: z->components ) {
      if (i > 0) s += ", ";
      s += get<0>(t)+": "+toString(get<1>(t));
      i++;
    }
    return s+" }";
  } else if (v->isFunctionType()) {
    auto z = v->toFunctionType();
    string s = "( ";
    int i = 0;
    for ( auto t: z->formal_params ) {
      if (i > 0) s += ", ";
      s += toString(t);
      i++;
    }
    return s+" ) -> "+toString(z->result_type);
  } else return "()";
}

/** If tp is a named type, expand it */
Type expand_type ( Type tp ) {
  if (tp->isNamedType()) {
    auto ntp = tp->toNamedType();
    if (st->exists(ntp->name)) {
      auto td = st->lookup(ntp->name);
      if (td->isTypeDeclaration())
        return expand_type(td->toTypeDeclaration()->hastype);
    }
    type_error(tp,"Undeclared type: "+ntp->name);
  } else return tp;
}

/** Check if tp is a valid type */
void check_type ( Type tp ) {

  /* PUT YOUR CODE HERE */
  tp = expand_type(tp);
    if (tp->isArrayType()) {
        check_type(expand_type(tp->toArrayType()->element_type));
    } else if (tp->isTupleType()) {
        for (auto t : tp->toTupleType()->components)
            check_type(expand_type(t));
    } else if (tp->isRecordType()) {
        for (auto c : tp->toRecordType()->components)
            check_type(expand_type(get<1>(c)));
    } else if (!tp->isIntType() && !tp->isFloatType() &&
         !tp->isBooleanType() && !tp->isStringType() &&
         !tp->isFunctionType() && !tp->isNoType() &&
         !tp->isAnyType() && !tp->isByteType() && !tp->isPointerType() &&
         !tp->isNamedType()) {
        type_error(tp, "Unknown type");
    }
}




/** returns true if the types tp1 and tp2 are equal under structural equivalence */
bool typeEquivalence ( Type tp1, Type tp2 ) {
  if (*tp1 == *tp2 || tp1->isAnyType() || tp2->isAnyType())
    return true;
  Type etp1 = expand_type(tp1);
  Type etp2 = expand_type(tp2);
  if (etp1->isArrayType() && etp2->isArrayType())
      return typeEquivalence(etp1->toArrayType()->element_type,
                             etp2->toArrayType()->element_type);
  //else 

  /* PUT YOUR CODE HERE */
  else if (etp1->isTupleType() && etp2->isTupleType()) {
      auto t1 = etp1->toTupleType()->components;
      auto t2 = etp2->toTupleType()->components;
      if (t1.size() != t2.size()) return false;
      for (size_t i=0;i<t1.size();i++)
          if (!typeEquivalence(t1[i], t2[i])) return false;
      return true;
  } else if (etp1->isRecordType() && etp2->isRecordType()) {
      auto r1 = etp1->toRecordType()->components;
      auto r2 = etp2->toRecordType()->components;
      if (r1.size() != r2.size()) return false;
      for (size_t i=0;i<r1.size();i++)
          if (get<0>(r1[i]) != get<0>(r2[i]) ||
              !typeEquivalence(get<1>(r1[i]), get<1>(r2[i])))
              return false;
      return true;
  } else if (etp1->isFunctionType() && etp2->isFunctionType()) {
    auto f1 = etp1->toFunctionType();
    auto f2 = etp2->toFunctionType();
    if (f1->formal_params.size() != f2->formal_params.size()) return false;
    for (size_t i = 0; i < f1->formal_params.size(); i++)
        if (!typeEquivalence(f1->formal_params[i], f2->formal_params[i]))
            return false;
    return typeEquivalence(f1->result_type, f2->result_type);
}



  return false;
}

void typecheck ( Stmt e, Type expected_type );

Type typecheck_ ( Expr e );
Type typecheck ( Expr e ) {
  if (trace_typecheck)
    cout << string((tabs++)*3,' ') << "** " << e->toString() << endl;
  auto tp = (e->tpe != nullptr) ? e->tpe : typecheck_(e);
  e->tpe = tp;   // store the type in the Expr node
  if (trace_typecheck)
    cout << string((--tabs)*3,' ') << "-> " << tp->toString() << endl;
  return tp;
}

/** typecheck an expression AST */
Type typecheck_ ( Expr e ) {
  if (e->isIntConst())
    return int_type;
  else if (e->isCallExp()) {
    auto z = e->toCallExp();
    if (!st->exists(z->name))
      type_error(e,"Undefined function: "+z->name);
    auto d = st->lookup(z->name);
    if (d->isFuncDeclaration()) {
      auto fd = d->toFuncDeclaration();
      if (z->arguments.size() != fd->formal_params.size())
        type_error(e,"Number of formal parameters does not match the number of arguments in call: "
                   +e->toString());
      int i = 0;
      for ( auto arg: z->arguments ){
      if (!typeEquivalence(typecheck(arg), get<1>(fd->formal_params[i++])))
                type_error(e, "Type mismatch in argument " + arg->toString() +
                               " for function " + z->name);
        }
      return fd->result_type;
    } else if (d->isVarDeclaration() && d->toVarDeclaration()->vartype->isFunctionType()) {
      auto ft = d->toVarDeclaration()->vartype->toFunctionType();
      if (z->arguments.size() != ft->formal_params.size())
        type_error(e,"Number of formal parameters does not match the number of arguments in call: "
                   +e->toString());
      int i = 0;
      for ( auto arg: z->arguments )
        if (!typeEquivalence(typecheck(arg),ft->formal_params[i++]))
          type_error(e,"The type of call argument "+arg->toString()
                     +" does not match the type of the formal parameter: "
                     +toString(ft->formal_params[i-1]));
      return ft->result_type;
    } else type_error(e,"Not a function: "+z->name);
  }

  /* PUT YOUR CODE HERE */
  else if (e->isFloatConst())
    return float_type;
else if (e->isBooleanConst())
    return bool_type;
else if (e->isStringConst())
    return string_type;
else if (e->isVar()) {
    auto z = e->toVar();
    if (!st->exists(z->name))
        type_error(e,"Undefined variable: "+z->name);
    auto d = st->lookup(z->name);
    if (d->isVarDeclaration())
        return d->toVarDeclaration()->vartype;
    else type_error(e,z->name+" is not a variable");
}
else if (e->isNullExp())
    return any_type;

else if (e->isBinOpExp()) {
    auto z = e->toBinOpExp();
    Type ltp = typecheck(z->left);
    Type rtp = typecheck(z->right);

    if (z->op == "plus" || z->op == "minus" || z->op == "times" || z->op == "div") {
        // implicit coercion: int -> float
        if (ltp->isFloatType() || rtp->isFloatType())
            return float_type;
        else if (ltp->isIntType() && rtp->isIntType())
            return int_type;
        else
            type_error(e,"Arithmetic requires numeric types: "+e->toString());
    }
    else if (z->op == "and" || z->op == "or") {
        if (ltp->isBooleanType() && rtp->isBooleanType())
            return bool_type;
        else
            type_error(e,"Logical operator requires booleans: "+e->toString());
    }
    else if (z->op == "eq" || z->op == "neq" ||
         z->op == "lt" || z->op == "leq" ||
         z->op == "gt" || z->op == "geq")
{
    /* require structurally equal types; result is always boolean */
    if (!typeEquivalence(ltp, rtp))
        type_error(e, "Incompatible types in comparison: " + e->toString());
    return bool_type;
}
    else
        type_error(e,"Unknown binary operator: "+z->op);
}
  else if (e->isUnOpExp()) {
      auto z = e->toUnOpExp();
      Type t = typecheck(z->operand);
      if (z->op == "not") {
          if (!t->isBooleanType()) type_error(e,"not needs boolean");
          return bool_type;
      }
      else if (z->op == "minus") {
          if (!t->isIntType() && !t->isFloatType())
              type_error(e,"unary minus needs numeric");
          return t;
      }
      else type_error(e,"unknown unary operator");
  }

  else if (e->isTupleDeref()) {
      auto z = e->toTupleDeref();
      Type t = typecheck(z->tuple);
      if (!t->isTupleType()) type_error(e,"tuple dereference on non-tuple");
      auto comps = t->toTupleType()->components;
      if (z->index >= comps.size())
          type_error(e,"tuple index out of range");
      return comps[z->index];
  }

  else if (e->isRecordDeref()) {
      auto z = e->toRecordDeref();
      Type t = typecheck(z->record);
      if (!t->isRecordType()) type_error(e,"record dereference on non-record");
      auto &comps = t->toRecordType()->components;
      for (auto &c : comps)
          if (get<0>(c) == z->attribute) return get<1>(c);
      type_error(e,"field "+z->attribute+" not found in record");
  }

  else if (e->isArrayDeref()) {
    auto z = e->toArrayDeref();
    Type idx = typecheck(z->index);
    Type arr = typecheck(z->array);

    if (!arr->isArrayType()) type_error(e,"array dereference on non-array");
    if (!idx->isIntType())   type_error(e,"array index must be int");
    return arr->toArrayType()->element_type;
}


  else if (e->isTupleExp()) {
      auto z = e->toTupleExp();
      vector<Type> comps;
      for (auto ex : z->elements) comps.push_back(typecheck(ex));
      return mkTupleType(comps);
  }

  else if (e->isRecordExp()) {
    auto z = e->toRecordExp();
    vector< tuple<string,Type> > comps;          // ordinary local vector
    for (auto &f : z->components) {            // f is pair<string,Expr>
        Type ft = typecheck(get<1>(f));
        comps.emplace_back(get<0>(f), ft);
    }
    return mkRecordType(comps);
}

  else if (e->isArrayExp()) {
      auto z = e->toArrayExp();
      if (z->elements.empty()) type_error(e,"array literal must have ≥1 element");
      Type et = typecheck(z->elements[0]);
      for (size_t i=1;i<z->elements.size();++i)
          if (!typeEquivalence(typecheck(z->elements[i]), et))
              type_error(e,"array literal elements must have same type");
      return mkArrayType(et);
  }

  else if (e->isArrayGen()) {
      auto z = e->toArrayGen();
      Type sz = typecheck(z->length);
      Type init = typecheck(z->value);
      if (!sz->isIntType()) type_error(e,"array size must be int");
      return mkArrayType(init);
  }

  else if (e->isFunctionExp()) {
    auto z = e->toFunctionExp();
    /* check signature */
    for (auto &p : z->formal_params) check_type(get<1>(p));
    check_type(z->result_type);
    /* type-check body in new scope */
    st->begin_scope();
    for (auto &p : z->formal_params)
        st->insert(get<0>(p),
                   mkVarDeclaration(get<1>(p), z->line_number, z->position));
    typecheck(z->body, z->result_type);
    st->end_scope();
    /* build the literal function type */
    vector<Type> formals;
    for (auto &p : z->formal_params) formals.push_back(get<1>(p));
    return mkFunctionType(formals, z->result_type);
}




  else type_error(e,"Unknown expression: "+e->toString());
}

void typecheck_ ( Stmt e, Type expected_type );
void typecheck ( Stmt e, Type expected_type ) {
  if (trace_typecheck)
    cout << string((tabs++)*3,' ') << "** " << e->toString() << endl;
  typecheck_(e,expected_type);
  if (trace_typecheck)
    cout << string((--tabs)*3,' ') << "->" << endl;
}

/** Typecheck a statement using the expected type of the return value 
    from the current function */
void typecheck_ ( Stmt e, Type expected_type ) {
  if (e->isAssignSt()) {
    auto z = e->toAssignSt();
    if (!typeEquivalence(typecheck(z->destination),typecheck(z->source)))
      type_error(e,"Incompatible types in assignment: "+e->toString());
  }

  /* PUT YOUR CODE HERE */
  else if (e->isIfSt()) {
      auto z = e->toIfSt();
      if (!typeEquivalence(typecheck(z->condition), bool_type))
          type_error(e,"If condition must be boolean: "+e->toString());
      typecheck(z->then_stmt, expected_type);
      if (z->else_stmt) typecheck(z->else_stmt, expected_type);
  }
  else if (e->isWhileSt()) {
      auto z = e->toWhileSt();
      if (!typeEquivalence(typecheck(z->condition), bool_type))
          type_error(e,"While condition must be boolean: "+e->toString());
      typecheck(z->body, expected_type);
  }
  else if (e->isForSt()) {
    auto f = e->toForSt();
    st->begin_scope();
    // Correct constructor and cast
    st->insert(f->variable, mkVarDeclaration(int_type, 0, 0));
    typecheck(f->body, expected_type);
    st->end_scope();
}

 else if (e->isReturnSt()) {
    auto r = e->toReturnSt();
    // Bare return has no value, so use mkNoType()
    Type retType = mkNoType();
    if (!typeEquivalence(retType, expected_type))
        type_error(e,"Return type mismatch: "+e->toString());
}
else if (e->isReturnValueSt()) {
    auto rv = e->toReturnValueSt();
    // Return with value
    Type retType = typecheck(rv->value);
    if (!typeEquivalence(retType, expected_type))
        type_error(e,"Return type mismatch: "+e->toString());
}
  else if (e->isBlockSt()) {
      auto b = e->toBlockSt();
      st->begin_scope();
      for (auto s : b->stmts) typecheck(s, expected_type);
      st->end_scope();
  }
  else if (e->isVarDef()) {
      auto z = e->toVarDef();
      check_type(z->hasType);                 // make sure the written type exists
     // Type rhs = (!z->value->isNullExp()) ? typecheck(z->value)
                                       // : z->hasType;
    Type rhs = typecheck(z->value);
    if (z->hasType->isAnyType() || z->hasType->isNoType()) {
        z->hasType = rhs;  // infer type from initializer
    } else {
        check_type(z->hasType);
        if (!typeEquivalence(rhs, z->hasType))
            type_error(e, "Initializer type does not match declared type");
    }
    st->insert(z->name, mkVarDeclaration(z->hasType,
                                         z->line_number,
                                         z->position));
                                         
}

  else if (e->isTypeDef()) {
      auto z = e->toTypeDef();
      check_type(z->hasType);                 // check the RHS type
      if (st->exists(z->name))
          type_error(e, "Type alias already defined in this scope: " + z->name);
      st->insert(z->name, mkTypeDeclaration(z->hasType));
  }

  else if (e->isFuncDef()) {
      auto z = e->toFuncDef();
      /* check the signature */
      for (auto &p : z->formal_params) check_type(get<1>(p));
      check_type(z->result_type);

      /* enter function name in outer scope so recursion works */
      st->insert(z->name,
                 mkFuncDeclaration(z->formal_params,
                                   z->result_type,
                                   z->name,
                                   0,
                                   0));

      /* type-check body in new scope with formals visible */
      st->begin_scope();
      for (auto &p : z->formal_params)
          st->insert(get<0>(p),
                     mkVarDeclaration(get<1>(p),
                                      z->line_number,
                                      z->position));
      typecheck(z->body, z->result_type);     // expected_type == result_type
      st->end_scope();
  }

 else if (e->isPrintSt()) {
    auto z = e->toPrintSt();
    for (auto ex : z->arguments)    
        typecheck(ex);
}

else if (e->isReadSt()) {
    auto z = e->toReadSt();
    for (auto ex : z->arguments) {    
        Type t = typecheck(ex);
        if (!t->isIntType() && !t->isFloatType() && !t->isStringType())
            type_error(e,"read argument must be int/float/string l-value");
    }
}
  else if (e->isLoopSt()) {
      auto z = e->toLoopSt();
      typecheck(z->body, expected_type);   // expected_type propagated
  }

  else if (e->isExitSt()) {
      /* exit is always legal inside a loop; no value */
  }


  else type_error(e,"Unrecognized statement: "+e->toString());
}

/** typecheck the main program */
void typecheck ( Program e ) {
  typecheck(e->body,mkNoType());
}
