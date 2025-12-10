#include <iostream>
#include <sstream>
#include <list>
#include "Node.h"
#include "AST.h"

extern bool trace_eval;
extern int tabs;

typedef Environment<Value>* Env;

Env global_env = new (GC) Environment<Value>();

Value true_val = mkBooleanVal(true);
Value false_val = mkBooleanVal(false);

bool loop_exit = false;

/** Coerce a value to a float */
float toFloat ( Value v ) {
  if (v->isFloatVal())
    return v->toFloatVal()->value;
  else if (v->isIntVal())
    return (float)v->toIntVal()->value;
  else splc_error("Cannot coerce "+v->pretty("")+" to a float");
}

/** Print the value into a string */
string toString ( Value v ) {
  if (v->isIntVal())
    return to_string(v->toIntVal()->value);
  else if (v->isFloatVal()) {
    ostringstream out;
    out << v->toFloatVal()->value;
    return out.str();
  } else if (v->isBooleanVal())
    return (v->toBooleanVal()->value) ? "true" : "false";
  else if (v->isStringVal())
    return "\""+v->toStringVal()->value+"\"";
  else if (v->isVoidVal())
    return "()";
  else if (v->isRecordVal()) {
    string s = "{ ";
    int i = 0;
    for ( auto t: v->toRecordVal()->value ) {
      if (i > 0) s += ", ";
      s += get<0>(t)+" = "+toString(get<1>(t));
      i++;
    }
    return s+" }";
  } else if (v->isVectorVal()) {
    string s = "( ";
    int i = 0;
    for ( auto x: v->toVectorVal()->value ) {
      if (i > 0) s += ", ";
      s += toString(x);
      i++;
    }
    return s+" )";
  } else if (v->isClosureVal())
    return "<closure>";
  else splc_error("Expected a value to print: " + v->pretty());
}

void eval ( Stmt e, Env env );

Value eval_ ( Expr e, Env env );
Value eval ( Expr e, Env env ) {
  if (trace_eval)
    cout << string((tabs++)*3,' ') << "** " << e->toString() << endl;
  auto res = eval_(e,env);
  if (trace_eval)
    cout << string((--tabs)*3,' ') << "-> " << res->toString() << endl;
  return res;
}

/** Evaluate an expression AST e under the binding environment env */
Value eval_ ( Expr e, Env env ) {
   if (e->isIntConst())
    return mkIntVal(e->toIntConst()->value);
  else if (e->isCallExp()) {
    auto z = e->toCallExp();
    auto x = env->lookup(z->name);
    if (x->isClosureVal()) {
      auto c = x->toClosureVal();
      if (c->args.size() == z->arguments.size()) {
        int i = 0;
        Env nenv = c->env->clone();
        for ( auto v: z->arguments )
          nenv->insert((c->args)[i++],eval(v,env));
        nenv->begin_scope();
        try { // functions return values by throwing an exception
          eval(c->body,nenv);
        } catch (Value v) {
          nenv->end_scope();
          return v;
        }
        splc_error("Returned from the function "+z->name+" without a value");
     } else splc_error("Number of formal parameters does not match with the number of arguments in: "
                   +e->pretty());
    } else splc_error("Undefined function: "+z->name);
  } else if (e->isFunctionExp()) {
    auto z = e->toFunctionExp();
    vector<string> params;
    for ( auto t: z->formal_params )
      params.push_back(get<0>(t));
    return mkClosureVal(params,z->body,env->clone());
  }
  /* PUT YOUR CODE HERE */

  else if (e->isFloatConst())
    return mkFloatVal(e->toFloatConst()->value);

  else if (e->isBooleanConst())
    return e->toBooleanConst()->value ? true_val : false_val;

  else if (e->isStringConst())
    return mkStringVal(e->toStringConst()->value);

  else if (e->isVar())
    return env->lookup(e->toVar()->name);

  else if (e->isNullExp())
    return mkVoidVal();


  else if (e->isArrayDeref()) {
    auto z = e->toArrayDeref();
    auto a = eval(z->array, env);
    auto i = eval(z->index, env);

    if (!i->isIntVal())
      splc_error("Array index must be integer: " + e->pretty());
    if (!a->isVectorVal())
      splc_error("Array indexing can only be done on arrays: " + e->pretty());

    int index = i->toIntVal()->value;
    auto &vec = a->toVectorVal()->value;
    if (index < 0 || index >= (int)vec.size())
      splc_error("Array index "+to_string(index)+" is out of bounds in "+e->pretty());

    return vec[index];
  }

  else if (e->isArrayExp()) {
    auto z = e->toArrayExp();
    vector<Value> vals;
    for (auto el : z->elements)
      vals.push_back(eval(el, env));
    return mkVectorVal(vals);
  }

  else if (e->isArrayGen()) {
    auto z = e->toArrayGen();
    int n = eval(z->length, env)->toIntVal()->value;
    Value init = eval(z->value, env);
    vector<Value> vals(n, init);
    return mkVectorVal(vals);
  }

  else if (e->isRecordExp()) {
    auto z = e->toRecordExp();
    vector<tuple<string, Value>> fields;
    for (auto f : z->components) {
      string name = get<0>(f);
      Expr exp = get<1>(f);
      fields.push_back(make_tuple(name, eval(exp, env)));
    }
    return mkRecordVal(fields);
  }

  // Record field read: r.A or a.length (debug notes)
  else if (e->isRecordDeref()) {
    auto z = e->toRecordDeref();
    Value base = eval(z->record, env);
    string name = z->attribute;

    // Normal record case
    if (base->isRecordVal()) {
      for (auto &t : base->toRecordVal()->value) {
        if (get<0>(t) == name)
          return get<1>(t);
      }
      splc_error("Unknown field "+name+" in record expression: "+e->pretty());
    }

    // Special case: a.length for arrays
    if (base->isVectorVal() && name == "length") {
      int n = (int)base->toVectorVal()->value.size();
      return mkIntVal(n);
    }

    splc_error("Record dereference on non-record: "+e->pretty());
  }

  // Tuple literal
  else if (e->isTupleExp()) {
    auto z = e->toTupleExp();
    vector<Value> vals;
    for (auto ex : z->elements)
      vals.push_back(eval(ex, env));
    return mkVectorVal(vals);
  }

  // Tuple projection
  else if (e->isTupleDeref()) {
    auto z = e->toTupleDeref();
    auto t = eval(z->tuple, env);
    if (!t->isVectorVal())
      splc_error("Tuple dereference on non-tuple: "+e->pretty());

    int idx = z->index; // assuming a 0-based index
    auto &vec = t->toVectorVal()->value;
    if (idx < 0 || idx >= (int)vec.size())
      splc_error("Tuple index out of bounds in: "+e->pretty());
    return vec[idx];
  }

  // Unary operators: not e, -e
  else if (e->isUnOpExp()) {
    auto u = e->toUnOpExp();
    string op = u->op;
    Value v = eval(u->operand, env);

    if (op == "minus") {          // unary minus
      if (v->isIntVal())
        return mkIntVal(-v->toIntVal()->value);
      float f = toFloat(v);
      return mkFloatVal(-f);
    }
    else if (op == "not") {       // logical not
      if (!v->isBooleanVal())
        splc_error("Operand of 'not' must be boolean: "+e->pretty());
      return v->toBooleanVal()->value ? false_val : true_val;
    }

    splc_error("Unknown unary operator '"+op+"' in "+e->pretty());
  }

  // Binary operators: +, -, *, /, <, >, <=, >=, ==, !=, and, or
  else if (e->isBinOpExp()) {
    auto b = e->toBinOpExp();
    string op = b->op;
    Value l = eval(b->left, env);
    Value r = eval(b->right, env);

    // arithmetic
    if (op == "plus") {
      if (l->isIntVal() && r->isIntVal())
        return mkIntVal(l->toIntVal()->value + r->toIntVal()->value);
      float lf = toFloat(l), rf = toFloat(r);
      return mkFloatVal(lf + rf);
    } else if (op == "minus") {
      if (l->isIntVal() && r->isIntVal())
        return mkIntVal(l->toIntVal()->value - r->toIntVal()->value);
      float lf = toFloat(l), rf = toFloat(r);
      return mkFloatVal(lf - rf);
    } else if (op == "times") {
      if (l->isIntVal() && r->isIntVal())
        return mkIntVal(l->toIntVal()->value * r->toIntVal()->value);
      float lf = toFloat(l), rf = toFloat(r);
      return mkFloatVal(lf * rf);
    } else if (op == "divide") {      // adjust if your AST uses a different name
      float lf = toFloat(l), rf = toFloat(r);
      return mkFloatVal(lf / rf);
    }

    // comparisons
    else if (op == "lt") {
      return toFloat(l) < toFloat(r) ? true_val : false_val;
    } else if (op == "gt") {
      return toFloat(l) > toFloat(r) ? true_val : false_val;
    } else if (op == "le") {
      return toFloat(l) <= toFloat(r) ? true_val : false_val;
    } else if (op == "ge") {
      return toFloat(l) >= toFloat(r) ? true_val : false_val;
    } else if (op == "eq") {
      if (l->isIntVal() && r->isIntVal())
        return (l->toIntVal()->value == r->toIntVal()->value) ? true_val : false_val;
      if (l->isFloatVal() || r->isFloatVal())
        return (toFloat(l) == toFloat(r)) ? true_val : false_val;
      if (l->isBooleanVal() && r->isBooleanVal())
        return (l->toBooleanVal()->value == r->toBooleanVal()->value) ? true_val : false_val;
      if (l->isStringVal() && r->isStringVal())
        return (l->toStringVal()->value == r->toStringVal()->value) ? true_val : false_val;
      splc_error("Unsupported == comparison: "+l->pretty()+", "+r->pretty());
    } else if (op == "ne") {
      // not equal
      if (l->isIntVal() && r->isIntVal())
        return (l->toIntVal()->value != r->toIntVal()->value) ? true_val : false_val;
      if (l->isFloatVal() || r->isFloatVal())
        return (toFloat(l) != toFloat(r)) ? true_val : false_val;
      if (l->isBooleanVal() && r->isBooleanVal())
        return (l->toBooleanVal()->value != r->toBooleanVal()->value) ? true_val : false_val;
      if (l->isStringVal() && r->isStringVal())
        return (l->toStringVal()->value != r->toStringVal()->value) ? true_val : false_val;
      splc_error("Unsupported != comparison: "+l->pretty()+", "+r->pretty());
    }

    // logical
    else if (op == "and") {
      if (!l->isBooleanVal() || !r->isBooleanVal())
        splc_error("Logical 'and' requires boolean operands: "+e->pretty());
      return (l->toBooleanVal()->value && r->toBooleanVal()->value) ? true_val : false_val;
    } else if (op == "or") {
      if (!l->isBooleanVal() || !r->isBooleanVal())
        splc_error("Logical 'or' requires boolean operands: "+e->pretty());
      return (l->toBooleanVal()->value || r->toBooleanVal()->value) ? true_val : false_val;
    }

    splc_error("Unknown binary operator '"+op+"' in "+e->pretty()); // just to help debug
  }

   
   splc_error("Wrong l-value: "+e->pretty()); //else splc_error("Wrong l-value: "+e->pretty()); original line
}

void assign ( Expr e, Value v, Env env ) {
  if (e->isVar())
    env->replace(e->toVar()->name,v);
  else if (e->isArrayDeref()) {
    auto z = e->toArrayDeref();
    auto a = eval(z->array,env);
    auto i = eval(z->index,env);
    if (!i->isIntVal())
      splc_error("Array index must be integer: " + e->pretty());
    if (!a->isVectorVal())
      splc_error("Array indexing can only be done on arrays: " + e->pretty());
    auto index = i->toIntVal()->value;
    if (index < 0 || index >= a->toVectorVal()->value.size())
      splc_error("Array index "+to_string(index)+" is out of bounds in"+e->pretty());
    a->toVectorVal()->value[index] = v;
  }

  /* PUT YOUR CODE HERE */
    else if (e->isRecordDeref()) {
    auto z = e->toRecordDeref();
    auto recVal = eval(z->record, env);

    if (!recVal->isRecordVal())
      splc_error("Record dereference on non-record value in: " + e->pretty());

    auto &fields = recVal->toRecordVal()->value; 
    bool found = false;
    for (auto &field : fields) {
      if (get<0>(field) == z->attribute) {       
        get<1>(field) = v;                        // basically overwrite the value
        found = true;
        break;
      }
    }
    if (!found)
      splc_error("Unknown record attribute '"+z->attribute+"' in: " + e->pretty());


  } else if (e->isTupleDeref()) {
    auto z = e->toTupleDeref();
    auto tupVal = eval(z->tuple, env);

    if (!tupVal->isVectorVal())
      splc_error("Tuple dereference on non-tuple value in: " + e->pretty());

    auto &elems = tupVal->toVectorVal()->value;   
    int idx = z->index;                           
    if (idx < 0 || idx >= (int)elems.size())
      splc_error("Tuple index " + to_string(idx) +
                 " is out of bounds in: " + e->pretty());

    elems[idx] = v;    
  }


  else splc_error("Wrong l-value: "+e->pretty());
}

void eval_ ( Stmt e, Env env );
void eval ( Stmt e, Env env ) {
  if (trace_eval)
    cout << string((tabs++)*3,' ') << "** " << e->toString() << endl;
  try {
    eval_(e,env);
  } catch (Value s) {
    if (trace_eval)
      cout << string((--tabs)*3,' ') << "-> return " << s->toString() << endl;
    throw s;
  }
  if (trace_eval)
    cout << string((--tabs)*3,' ') << "-> " << endl;
}

/** Evaluate a statement AST under the binding environment env */
void eval_ ( Stmt e, Env env ) {
if (e->isAssignSt()) {
    auto z = e->toAssignSt();
    Expr dst = z->destination;
    Value src_val = eval(z->source, env);

    if (dst->isVar()) {
        env->replace(dst->toVar()->name, src_val);
    } else if (dst->isArrayDeref()) {
        auto z_arr = dst->toArrayDeref();
        auto a = eval(z_arr->array, env);
        int index = eval(z_arr->index, env)->toIntVal()->value;
        a->toVectorVal()->value[index] = src_val;
    } else if (dst->isRecordDeref()) {
        auto z_rec = dst->toRecordDeref();
        auto r = eval(z_rec->record, env);
        string fname = z_rec->attribute;
        for (auto &t : r->toRecordVal()->value) {
            if (get<0>(t) == fname) { get<1>(t) = src_val; break; }
        }
    } else {
        splc_error("Wrong l-value: " + dst->pretty());
    }
}
 else if (e->isCallSt()) {
    auto z = e->toCallSt();
    auto x = env->lookup(z->name);
    if (x->isClosureVal()) {
      auto c = x->toClosureVal();
      if (c->args.size() == z->arguments.size()) {
        int i = 0;
        Env nenv = c->env->clone();
        for ( auto v: z->arguments )
          nenv->insert((c->args)[i++],eval(v,env));
        nenv->begin_scope();
        try { // functions return values by throwing an exception
          eval(c->body,nenv);
        } catch (Value v) {
          if (!v->isVoidVal())
            splc_error("Returning with a value from a void function: "+v->toString());
        }
        nenv->end_scope();
      } else splc_error("Number of formal parameters does not match with the number of arguments in: "
                   +e->pretty());
    } else splc_error("Undefined function: "+z->name);
  } else if (e->isFuncDef()) {
    auto z = e->toFuncDef();
    vector<string> ps;
    for ( auto fp: z->formal_params )
      ps.push_back(get<0>(fp));
    auto closure = mkClosureVal(ps,z->body,env);
    // the closure environment must contain the function to allow recursion
    env->insert(z->name,closure);
    closure->env = env->clone();
  }

  /* PUT YOUR CODE HERE */
    /* --- STATEMENT CASES (third PUT YOUR CODE HERE) --- */

   else if (e->isVarDef()) {
    auto z = e->toVarDef();
    Value v = eval(z->value, env);
    env->insert(z->name, v);
}


  else if (e->isTypeDef()) {
    // nothing to do here :D
  }

  else if (e->isIfSt()) {
    auto z = e->toIfSt();
    Value c = eval(z->condition, env);
    if (!c->isBooleanVal())
      splc_error("Condition must be boolean: " + e->pretty());
    if (c->toBooleanVal()->value)
      eval(z->then_stmt, env);
    else if (z->else_stmt)
      eval(z->else_stmt, env);
  }

  else if (e->isWhileSt()) {
    auto z = e->toWhileSt();
    while (true) {
      Value c = eval(z->condition, env);
      if (!c->isBooleanVal())
        splc_error("Condition must be boolean: " + e->pretty());
      if (!c->toBooleanVal()->value)
        break;
      eval(z->body, env);
      if (loop_exit) { // justttt in case exit is used 
        loop_exit = false;
        break;
      }
    }
  }

  else if (e->isLoopSt()) {
    auto z = e->toLoopSt();
    while (true) {
      eval(z->body, env);
      if (loop_exit) {
        loop_exit = false;
        break;
      }
    }
  }

  else if (e->isExitSt()) {
    loop_exit = true;
  }

  else if (e->isForSt()) {
    auto z = e->toForSt();

    std::string vname = z->variable;
    int from = eval(z->initial,   env)->toIntVal()->value;
    int to   = eval(z->last,      env)->toIntVal()->value;
    int step = eval(z->increment, env)->toIntVal()->value;

    env->begin_scope();
    env->insert(vname, mkIntVal(from));

    for (int i = from;
         (step > 0 ? i <= to : i >= to);
         i += step) {

        env->replace(vname, mkIntVal(i));
        eval(z->body, env);

        if (loop_exit) {
            loop_exit = false;
            break;
        }
    }

    env->end_scope();
}


  else if (e->isReturnSt()) {
    throw mkVoidVal();
}
else if (e->isReturnValueSt()) {
    auto z = e->toReturnValueSt();
    Value v = eval(z->value, env);  
    throw v;
}


  else if (e->isBlockSt()) {
    auto z = e->toBlockSt();
    env->begin_scope();
    for (auto s : z->stmts)
      eval(s, env);
    env->end_scope();
  }

  else if (e->isPrintSt()) {
    auto z = e->toPrintSt();
    for (auto arg : z->arguments) {
      Value v = eval(arg, env);
      cout << toString(v) << endl;
    }
  }

  /* end statement cases */


  else splc_error("Unrecognized statement: "+e->toString());
}

void eval ( Stmt e ) {
  eval(e,global_env);
}

/** Evaluate the main program using the interpreter */
void eval ( Program e ) {
  eval(e->body);
}
