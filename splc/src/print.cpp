#include <string>
#include <map>
/*#include "Node.h"*/
#include "../include/Node.h"
#include "../include/AST.h"

map<string,int> precedence{ {"or",0},
                            {"and",1},
                            {"not",2},
                            {"leq",3}, {"geq",3}, {"lt",3}, {"gt",3}, {"eq",3}, {"neq",3},
                            {"plus",4}, {"minus",4},
                            {"times",5}, {"div",5}, {"mod",5} };

map<string,string> opr{ {"plus","+"}, {"minus","-"}, {"times","*"}, {"div","/"}, {"mod","%"},
                        {"leq","<="}, {"geq",">="}, {"lt","<"}, {"gt",">"}, {"eq","=="},
                        {"neq","<>"}, {"and","&&"}, {"or","||"}, {"not","not"} };


/* print the expression AST e into a string;
   prec is the max operator precedence for embedding e in parentheses */
string print ( Expr e, int prec ) {
  /* put your code here */
    if (e->isIntConst()) {
    return to_string(e->toIntConst()->value);
    }

    if (e->isFloatConst()) {
        return to_string(e->toFloatConst()->value);
    }

    if (e->isVar()) {
        return e->toVar()->name;
    }

    if (e->isBooleanConst()) {
        return e->toBooleanConst()->value ? "true" : "false";
    }

    if (e->isStringConst()) {
        return "\"" + e->toStringConst()->value + "\"";
    }
    if (e->isNullExp()) {
        return "null";
    }
    /*if (e->isVar()) {
        return e->toVar()->toString();
    }*/


    if (e->isUnOpExp()) {
        UnOpExp u = e->toUnOpExp();
        string op = u->op;
        int myPrec = precedence[op];
        string s = opr[op] + " " + print(u->operand, myPrec);
        if (myPrec < prec) s = "(" + s + ")";
        return s;
    }

    if (e->isBinOpExp()) {
        BinOpExp b = e->toBinOpExp();
        string op = b->op;
        int myPrec = precedence[op];
        string left  = print(b->left, myPrec);
        string right = print(b->right, myPrec + 1);
        string s = left + " " + opr[op] + " " + right;
        if (myPrec < prec) s = "(" + s + ")";
        return s;
    }
    if (e->isArrayDeref()) {
    ArrayDeref a = e->toArrayDeref();
    return print(a->array, 100) + "[" + print(a->index, 0) + "]";
    }

    if (e->isRecordDeref()) {
        RecordDeref r = e->toRecordDeref();
        return print(r->record, 100) + "->" + r->attribute;
    }

    if (e->isTupleDeref()) {
        TupleDeref t = e->toTupleDeref();
        return print(t->tuple, 100) + "#" + to_string(t->index);
    }

    if (e->isCallExp()) {
        CallExp c = e->toCallExp();
        string s = c->name + "(";
        for (size_t i = 0; i < c->arguments.size(); ++i) {
            if (i > 0) s += ",";
            s += print(c->arguments[i], 0);
        }
        s += ")";
        return s;
    }

    if (e->isRecordExp()) {
        RecordExp r = e->toRecordExp();
        string s = "{";
        for (size_t i = 0; i < r->components.size(); ++i) {
            if (i > 0) s += ",";
            s += get<0>(r->components[i]) + ":" + print(get<1>(r->components[i]), 0);
        }
        s += "}";
        return s;
    }

    if (e->isArrayExp()) {
        ArrayExp a = e->toArrayExp();
        string s = "[";
        for (size_t i = 0; i < a->elements.size(); ++i) {
            if (i > 0) s += ",";
            s += print(a->elements[i], 0);
        }
        s += "]";
        return s;
    }

    if (e->isArrayGen()) {
        ArrayGen a = e->toArrayGen();
        return "[" + print(a->value, 0) + ";" + print(a->length, 0) + "]";
    }

    if (e->isTupleExp()) {
        TupleExp t = e->toTupleExp();
        string s = "(";
        for (size_t i = 0; i < t->elements.size(); ++i) {
            if (i > 0) s += ",";
            s += print(t->elements[i], 0);
        }
        s += ")";
        return s;
    }
    
  return "?";
}

string print ( Expr e ) {
  return print(e,0);
}
