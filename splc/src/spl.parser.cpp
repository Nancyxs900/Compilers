// A Bison parser, made by GNU Bison 3.8.2.

// Skeleton implementation for Bison LALR(1) parsers in C++

// Copyright (C) 2002-2015, 2018-2021 Free Software Foundation, Inc.

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// As a special exception, you may create a larger work that contains
// part or all of the Bison parser skeleton and distribute that work
// under terms of your choice, so long as that work isn't itself a
// parser generator using the skeleton or a modified version thereof
// as a parser skeleton.  Alternatively, if you modify or redistribute
// the parser skeleton itself, you may (at your option) remove this
// special exception, which will cause the skeleton and the resulting
// Bison output files to be licensed under the GNU General Public
// License without this special exception.

// This special exception was added by the Free Software Foundation in
// version 2.2 of Bison.

// DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
// especially those whose name start with YY_ or yy_.  They are
// private implementation details that can be changed or removed.



// First part of user prologue.
#line 1 "spl.y"

#include "Node.h"
#include "AST.h"
#include <stdio.h>
#include <iostream>
#include <cstring>
#include <FlexLexer.h>
#line 20 "spl.y"

Program program;

/* return a vector with one element */
template< typename T >
vector<T> elem ( T x ) {
  return vector<T>({ x });
}

Stmt empty_block = mkBlockSt(vector<Stmt>());

#line 61 "src/spl.parser.cpp"


#include "spl.parser.h"


// Unqualified %code blocks.
#line 39 "spl.y"

#include "scanner.h"
#define yylex(x) scanner->lex(x)

#line 73 "src/spl.parser.cpp"


#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> // FIXME: INFRINGES ON USER NAME SPACE.
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif


// Whether we are compiled with exception support.
#ifndef YY_EXCEPTIONS
# if defined __GNUC__ && !defined __EXCEPTIONS
#  define YY_EXCEPTIONS 0
# else
#  define YY_EXCEPTIONS 1
# endif
#endif



// Enable debugging if requested.
#if YYDEBUG

// A pseudo ostream that takes yydebug_ into account.
# define YYCDEBUG if (yydebug_) (*yycdebug_)

# define YY_SYMBOL_PRINT(Title, Symbol)         \
  do {                                          \
    if (yydebug_)                               \
    {                                           \
      *yycdebug_ << Title << ' ';               \
      yy_print_ (*yycdebug_, Symbol);           \
      *yycdebug_ << '\n';                       \
    }                                           \
  } while (false)

# define YY_REDUCE_PRINT(Rule)          \
  do {                                  \
    if (yydebug_)                       \
      yy_reduce_print_ (Rule);          \
  } while (false)

# define YY_STACK_PRINT()               \
  do {                                  \
    if (yydebug_)                       \
      yy_stack_print_ ();                \
  } while (false)

#else // !YYDEBUG

# define YYCDEBUG if (false) std::cerr
# define YY_SYMBOL_PRINT(Title, Symbol)  YY_USE (Symbol)
# define YY_REDUCE_PRINT(Rule)           static_cast<void> (0)
# define YY_STACK_PRINT()                static_cast<void> (0)

#endif // !YYDEBUG

#define yyerrok         (yyerrstatus_ = 0)
#define yyclearin       (yyla.clear ())

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYRECOVERING()  (!!yyerrstatus_)

#line 15 "spl.y"
namespace splc {
#line 147 "src/spl.parser.cpp"

  /// Build a parser object.
  Parser::Parser (Scanner* scanner_yyarg)
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr),
#else
    :
#endif
      scanner (scanner_yyarg)
  {}

  Parser::~Parser ()
  {}

  Parser::syntax_error::~syntax_error () YY_NOEXCEPT YY_NOTHROW
  {}

  /*---------.
  | symbol.  |
  `---------*/

  // basic_symbol.
  template <typename Base>
  Parser::basic_symbol<Base>::basic_symbol (const basic_symbol& that)
    : Base (that)
    , value ()
  {
    switch (this->kind ())
    {
      case symbol_kind::S_block: // block
        value.copy< BlockSt > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_expr_or: // expr_or
      case symbol_kind::S_expr_and: // expr_and
      case symbol_kind::S_expr_cmp: // expr_cmp
      case symbol_kind::S_expr_add: // expr_add
      case symbol_kind::S_expr_mul: // expr_mul
      case symbol_kind::S_expr_un: // expr_un
      case symbol_kind::S_expr_postfix: // expr_postfix
      case symbol_kind::S_primary: // primary
        value.copy< Expr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_program: // program
        value.copy< Program > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_stmt_or_def: // stmt_or_def
      case symbol_kind::S_def: // def
        value.copy< Stmt > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.copy< Type > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_FLOAT_LITERAL: // FLOAT_LITERAL
        value.copy< float > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_INTEGER_LITERAL: // INTEGER_LITERAL
        value.copy< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ID: // ID
      case symbol_kind::S_STRING_LITERAL: // STRING_LITERAL
        value.copy< string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_lvalue_list: // lvalue_list
      case symbol_kind::S_expr_list_opt: // expr_list_opt
      case symbol_kind::S_expr_list: // expr_list
        value.copy< vector<Expr> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stmts: // stmts
      case symbol_kind::S_stmts_opt: // stmts_opt
        value.copy< vector<Stmt> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_non_empty_type_list: // non_empty_type_list
        value.copy< vector<Type> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_record_list: // record_list
        value.copy< vector<tuple<string,Expr>> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_param_list_opt: // param_list_opt
      case symbol_kind::S_param_list: // param_list
      case symbol_kind::S_non_empty_param_list: // non_empty_param_list
      case symbol_kind::S_field_list: // field_list
      case symbol_kind::S_non_empty_field_list: // non_empty_field_list
        value.copy< vector<tuple<string,Type>> > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

  }




  template <typename Base>
  Parser::symbol_kind_type
  Parser::basic_symbol<Base>::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }


  template <typename Base>
  bool
  Parser::basic_symbol<Base>::empty () const YY_NOEXCEPT
  {
    return this->kind () == symbol_kind::S_YYEMPTY;
  }

  template <typename Base>
  void
  Parser::basic_symbol<Base>::move (basic_symbol& s)
  {
    super_type::move (s);
    switch (this->kind ())
    {
      case symbol_kind::S_block: // block
        value.move< BlockSt > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_expr_or: // expr_or
      case symbol_kind::S_expr_and: // expr_and
      case symbol_kind::S_expr_cmp: // expr_cmp
      case symbol_kind::S_expr_add: // expr_add
      case symbol_kind::S_expr_mul: // expr_mul
      case symbol_kind::S_expr_un: // expr_un
      case symbol_kind::S_expr_postfix: // expr_postfix
      case symbol_kind::S_primary: // primary
        value.move< Expr > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_program: // program
        value.move< Program > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_stmt_or_def: // stmt_or_def
      case symbol_kind::S_def: // def
        value.move< Stmt > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_type: // type
        value.move< Type > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_FLOAT_LITERAL: // FLOAT_LITERAL
        value.move< float > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_INTEGER_LITERAL: // INTEGER_LITERAL
        value.move< int > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_ID: // ID
      case symbol_kind::S_STRING_LITERAL: // STRING_LITERAL
        value.move< string > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_lvalue_list: // lvalue_list
      case symbol_kind::S_expr_list_opt: // expr_list_opt
      case symbol_kind::S_expr_list: // expr_list
        value.move< vector<Expr> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_stmts: // stmts
      case symbol_kind::S_stmts_opt: // stmts_opt
        value.move< vector<Stmt> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_non_empty_type_list: // non_empty_type_list
        value.move< vector<Type> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_record_list: // record_list
        value.move< vector<tuple<string,Expr>> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_param_list_opt: // param_list_opt
      case symbol_kind::S_param_list: // param_list
      case symbol_kind::S_non_empty_param_list: // non_empty_param_list
      case symbol_kind::S_field_list: // field_list
      case symbol_kind::S_non_empty_field_list: // non_empty_field_list
        value.move< vector<tuple<string,Type>> > (YY_MOVE (s.value));
        break;

      default:
        break;
    }

  }

  // by_kind.
  Parser::by_kind::by_kind () YY_NOEXCEPT
    : kind_ (symbol_kind::S_YYEMPTY)
  {}

#if 201103L <= YY_CPLUSPLUS
  Parser::by_kind::by_kind (by_kind&& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {
    that.clear ();
  }
#endif

  Parser::by_kind::by_kind (const by_kind& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {}

  Parser::by_kind::by_kind (token_kind_type t) YY_NOEXCEPT
    : kind_ (yytranslate_ (t))
  {}



  void
  Parser::by_kind::clear () YY_NOEXCEPT
  {
    kind_ = symbol_kind::S_YYEMPTY;
  }

  void
  Parser::by_kind::move (by_kind& that)
  {
    kind_ = that.kind_;
    that.clear ();
  }

  Parser::symbol_kind_type
  Parser::by_kind::kind () const YY_NOEXCEPT
  {
    return kind_;
  }


  Parser::symbol_kind_type
  Parser::by_kind::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }



  // by_state.
  Parser::by_state::by_state () YY_NOEXCEPT
    : state (empty_state)
  {}

  Parser::by_state::by_state (const by_state& that) YY_NOEXCEPT
    : state (that.state)
  {}

  void
  Parser::by_state::clear () YY_NOEXCEPT
  {
    state = empty_state;
  }

  void
  Parser::by_state::move (by_state& that)
  {
    state = that.state;
    that.clear ();
  }

  Parser::by_state::by_state (state_type s) YY_NOEXCEPT
    : state (s)
  {}

  Parser::symbol_kind_type
  Parser::by_state::kind () const YY_NOEXCEPT
  {
    if (state == empty_state)
      return symbol_kind::S_YYEMPTY;
    else
      return YY_CAST (symbol_kind_type, yystos_[+state]);
  }

  Parser::stack_symbol_type::stack_symbol_type ()
  {}

  Parser::stack_symbol_type::stack_symbol_type (YY_RVREF (stack_symbol_type) that)
    : super_type (YY_MOVE (that.state))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_block: // block
        value.YY_MOVE_OR_COPY< BlockSt > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_expr_or: // expr_or
      case symbol_kind::S_expr_and: // expr_and
      case symbol_kind::S_expr_cmp: // expr_cmp
      case symbol_kind::S_expr_add: // expr_add
      case symbol_kind::S_expr_mul: // expr_mul
      case symbol_kind::S_expr_un: // expr_un
      case symbol_kind::S_expr_postfix: // expr_postfix
      case symbol_kind::S_primary: // primary
        value.YY_MOVE_OR_COPY< Expr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_program: // program
        value.YY_MOVE_OR_COPY< Program > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_stmt_or_def: // stmt_or_def
      case symbol_kind::S_def: // def
        value.YY_MOVE_OR_COPY< Stmt > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.YY_MOVE_OR_COPY< Type > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_FLOAT_LITERAL: // FLOAT_LITERAL
        value.YY_MOVE_OR_COPY< float > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_INTEGER_LITERAL: // INTEGER_LITERAL
        value.YY_MOVE_OR_COPY< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ID: // ID
      case symbol_kind::S_STRING_LITERAL: // STRING_LITERAL
        value.YY_MOVE_OR_COPY< string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_lvalue_list: // lvalue_list
      case symbol_kind::S_expr_list_opt: // expr_list_opt
      case symbol_kind::S_expr_list: // expr_list
        value.YY_MOVE_OR_COPY< vector<Expr> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stmts: // stmts
      case symbol_kind::S_stmts_opt: // stmts_opt
        value.YY_MOVE_OR_COPY< vector<Stmt> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_non_empty_type_list: // non_empty_type_list
        value.YY_MOVE_OR_COPY< vector<Type> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_record_list: // record_list
        value.YY_MOVE_OR_COPY< vector<tuple<string,Expr>> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_param_list_opt: // param_list_opt
      case symbol_kind::S_param_list: // param_list
      case symbol_kind::S_non_empty_param_list: // non_empty_param_list
      case symbol_kind::S_field_list: // field_list
      case symbol_kind::S_non_empty_field_list: // non_empty_field_list
        value.YY_MOVE_OR_COPY< vector<tuple<string,Type>> > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

#if 201103L <= YY_CPLUSPLUS
    // that is emptied.
    that.state = empty_state;
#endif
  }

  Parser::stack_symbol_type::stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) that)
    : super_type (s)
  {
    switch (that.kind ())
    {
      case symbol_kind::S_block: // block
        value.move< BlockSt > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_expr_or: // expr_or
      case symbol_kind::S_expr_and: // expr_and
      case symbol_kind::S_expr_cmp: // expr_cmp
      case symbol_kind::S_expr_add: // expr_add
      case symbol_kind::S_expr_mul: // expr_mul
      case symbol_kind::S_expr_un: // expr_un
      case symbol_kind::S_expr_postfix: // expr_postfix
      case symbol_kind::S_primary: // primary
        value.move< Expr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_program: // program
        value.move< Program > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_stmt_or_def: // stmt_or_def
      case symbol_kind::S_def: // def
        value.move< Stmt > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.move< Type > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_FLOAT_LITERAL: // FLOAT_LITERAL
        value.move< float > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_INTEGER_LITERAL: // INTEGER_LITERAL
        value.move< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ID: // ID
      case symbol_kind::S_STRING_LITERAL: // STRING_LITERAL
        value.move< string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_lvalue_list: // lvalue_list
      case symbol_kind::S_expr_list_opt: // expr_list_opt
      case symbol_kind::S_expr_list: // expr_list
        value.move< vector<Expr> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stmts: // stmts
      case symbol_kind::S_stmts_opt: // stmts_opt
        value.move< vector<Stmt> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_non_empty_type_list: // non_empty_type_list
        value.move< vector<Type> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_record_list: // record_list
        value.move< vector<tuple<string,Expr>> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_param_list_opt: // param_list_opt
      case symbol_kind::S_param_list: // param_list
      case symbol_kind::S_non_empty_param_list: // non_empty_param_list
      case symbol_kind::S_field_list: // field_list
      case symbol_kind::S_non_empty_field_list: // non_empty_field_list
        value.move< vector<tuple<string,Type>> > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

    // that is emptied.
    that.kind_ = symbol_kind::S_YYEMPTY;
  }

#if YY_CPLUSPLUS < 201103L
  Parser::stack_symbol_type&
  Parser::stack_symbol_type::operator= (const stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_block: // block
        value.copy< BlockSt > (that.value);
        break;

      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_expr_or: // expr_or
      case symbol_kind::S_expr_and: // expr_and
      case symbol_kind::S_expr_cmp: // expr_cmp
      case symbol_kind::S_expr_add: // expr_add
      case symbol_kind::S_expr_mul: // expr_mul
      case symbol_kind::S_expr_un: // expr_un
      case symbol_kind::S_expr_postfix: // expr_postfix
      case symbol_kind::S_primary: // primary
        value.copy< Expr > (that.value);
        break;

      case symbol_kind::S_program: // program
        value.copy< Program > (that.value);
        break;

      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_stmt_or_def: // stmt_or_def
      case symbol_kind::S_def: // def
        value.copy< Stmt > (that.value);
        break;

      case symbol_kind::S_type: // type
        value.copy< Type > (that.value);
        break;

      case symbol_kind::S_FLOAT_LITERAL: // FLOAT_LITERAL
        value.copy< float > (that.value);
        break;

      case symbol_kind::S_INTEGER_LITERAL: // INTEGER_LITERAL
        value.copy< int > (that.value);
        break;

      case symbol_kind::S_ID: // ID
      case symbol_kind::S_STRING_LITERAL: // STRING_LITERAL
        value.copy< string > (that.value);
        break;

      case symbol_kind::S_lvalue_list: // lvalue_list
      case symbol_kind::S_expr_list_opt: // expr_list_opt
      case symbol_kind::S_expr_list: // expr_list
        value.copy< vector<Expr> > (that.value);
        break;

      case symbol_kind::S_stmts: // stmts
      case symbol_kind::S_stmts_opt: // stmts_opt
        value.copy< vector<Stmt> > (that.value);
        break;

      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_non_empty_type_list: // non_empty_type_list
        value.copy< vector<Type> > (that.value);
        break;

      case symbol_kind::S_record_list: // record_list
        value.copy< vector<tuple<string,Expr>> > (that.value);
        break;

      case symbol_kind::S_param_list_opt: // param_list_opt
      case symbol_kind::S_param_list: // param_list
      case symbol_kind::S_non_empty_param_list: // non_empty_param_list
      case symbol_kind::S_field_list: // field_list
      case symbol_kind::S_non_empty_field_list: // non_empty_field_list
        value.copy< vector<tuple<string,Type>> > (that.value);
        break;

      default:
        break;
    }

    return *this;
  }

  Parser::stack_symbol_type&
  Parser::stack_symbol_type::operator= (stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_block: // block
        value.move< BlockSt > (that.value);
        break;

      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_expr_or: // expr_or
      case symbol_kind::S_expr_and: // expr_and
      case symbol_kind::S_expr_cmp: // expr_cmp
      case symbol_kind::S_expr_add: // expr_add
      case symbol_kind::S_expr_mul: // expr_mul
      case symbol_kind::S_expr_un: // expr_un
      case symbol_kind::S_expr_postfix: // expr_postfix
      case symbol_kind::S_primary: // primary
        value.move< Expr > (that.value);
        break;

      case symbol_kind::S_program: // program
        value.move< Program > (that.value);
        break;

      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_stmt_or_def: // stmt_or_def
      case symbol_kind::S_def: // def
        value.move< Stmt > (that.value);
        break;

      case symbol_kind::S_type: // type
        value.move< Type > (that.value);
        break;

      case symbol_kind::S_FLOAT_LITERAL: // FLOAT_LITERAL
        value.move< float > (that.value);
        break;

      case symbol_kind::S_INTEGER_LITERAL: // INTEGER_LITERAL
        value.move< int > (that.value);
        break;

      case symbol_kind::S_ID: // ID
      case symbol_kind::S_STRING_LITERAL: // STRING_LITERAL
        value.move< string > (that.value);
        break;

      case symbol_kind::S_lvalue_list: // lvalue_list
      case symbol_kind::S_expr_list_opt: // expr_list_opt
      case symbol_kind::S_expr_list: // expr_list
        value.move< vector<Expr> > (that.value);
        break;

      case symbol_kind::S_stmts: // stmts
      case symbol_kind::S_stmts_opt: // stmts_opt
        value.move< vector<Stmt> > (that.value);
        break;

      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_non_empty_type_list: // non_empty_type_list
        value.move< vector<Type> > (that.value);
        break;

      case symbol_kind::S_record_list: // record_list
        value.move< vector<tuple<string,Expr>> > (that.value);
        break;

      case symbol_kind::S_param_list_opt: // param_list_opt
      case symbol_kind::S_param_list: // param_list
      case symbol_kind::S_non_empty_param_list: // non_empty_param_list
      case symbol_kind::S_field_list: // field_list
      case symbol_kind::S_non_empty_field_list: // non_empty_field_list
        value.move< vector<tuple<string,Type>> > (that.value);
        break;

      default:
        break;
    }

    // that is emptied.
    that.state = empty_state;
    return *this;
  }
#endif

  template <typename Base>
  void
  Parser::yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const
  {
    if (yymsg)
      YY_SYMBOL_PRINT (yymsg, yysym);
  }

#if YYDEBUG
  template <typename Base>
  void
  Parser::yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const
  {
    std::ostream& yyoutput = yyo;
    YY_USE (yyoutput);
    if (yysym.empty ())
      yyo << "empty symbol";
    else
      {
        symbol_kind_type yykind = yysym.kind ();
        yyo << (yykind < YYNTOKENS ? "token" : "nterm")
            << ' ' << yysym.name () << " (";
        YY_USE (yykind);
        yyo << ')';
      }
  }
#endif

  void
  Parser::yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym)
  {
    if (m)
      YY_SYMBOL_PRINT (m, sym);
    yystack_.push (YY_MOVE (sym));
  }

  void
  Parser::yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym)
  {
#if 201103L <= YY_CPLUSPLUS
    yypush_ (m, stack_symbol_type (s, std::move (sym)));
#else
    stack_symbol_type ss (s, sym);
    yypush_ (m, ss);
#endif
  }

  void
  Parser::yypop_ (int n) YY_NOEXCEPT
  {
    yystack_.pop (n);
  }

#if YYDEBUG
  std::ostream&
  Parser::debug_stream () const
  {
    return *yycdebug_;
  }

  void
  Parser::set_debug_stream (std::ostream& o)
  {
    yycdebug_ = &o;
  }


  Parser::debug_level_type
  Parser::debug_level () const
  {
    return yydebug_;
  }

  void
  Parser::set_debug_level (debug_level_type l)
  {
    yydebug_ = l;
  }
#endif // YYDEBUG

  Parser::state_type
  Parser::yy_lr_goto_state_ (state_type yystate, int yysym)
  {
    int yyr = yypgoto_[yysym - YYNTOKENS] + yystate;
    if (0 <= yyr && yyr <= yylast_ && yycheck_[yyr] == yystate)
      return yytable_[yyr];
    else
      return yydefgoto_[yysym - YYNTOKENS];
  }

  bool
  Parser::yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  Parser::yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yytable_ninf_;
  }

  int
  Parser::operator() ()
  {
    return parse ();
  }

  int
  Parser::parse ()
  {
    int yyn;
    /// Length of the RHS of the rule being reduced.
    int yylen = 0;

    // Error handling.
    int yynerrs_ = 0;
    int yyerrstatus_ = 0;

    /// The lookahead symbol.
    symbol_type yyla;

    /// The return value of parse ().
    int yyresult;

#if YY_EXCEPTIONS
    try
#endif // YY_EXCEPTIONS
      {
    YYCDEBUG << "Starting parse\n";


    /* Initialize the stack.  The initial state will be set in
       yynewstate, since the latter expects the semantical and the
       location values to have been already stored, initialize these
       stacks with a primary value.  */
    yystack_.clear ();
    yypush_ (YY_NULLPTR, 0, YY_MOVE (yyla));

  /*-----------------------------------------------.
  | yynewstate -- push a new symbol on the stack.  |
  `-----------------------------------------------*/
  yynewstate:
    YYCDEBUG << "Entering state " << int (yystack_[0].state) << '\n';
    YY_STACK_PRINT ();

    // Accept?
    if (yystack_[0].state == yyfinal_)
      YYACCEPT;

    goto yybackup;


  /*-----------.
  | yybackup.  |
  `-----------*/
  yybackup:
    // Try to take a decision without lookahead.
    yyn = yypact_[+yystack_[0].state];
    if (yy_pact_value_is_default_ (yyn))
      goto yydefault;

    // Read a lookahead token.
    if (yyla.empty ())
      {
        YYCDEBUG << "Reading a token\n";
#if YY_EXCEPTIONS
        try
#endif // YY_EXCEPTIONS
          {
            yyla.kind_ = yytranslate_ (yylex (&yyla.value));
          }
#if YY_EXCEPTIONS
        catch (const syntax_error& yyexc)
          {
            YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
            error (yyexc);
            goto yyerrlab1;
          }
#endif // YY_EXCEPTIONS
      }
    YY_SYMBOL_PRINT ("Next token is", yyla);

    if (yyla.kind () == symbol_kind::S_YYerror)
    {
      // The scanner already issued an error message, process directly
      // to error recovery.  But do not keep the error token as
      // lookahead, it is too special and may lead us to an endless
      // loop in error recovery. */
      yyla.kind_ = symbol_kind::S_YYUNDEF;
      goto yyerrlab1;
    }

    /* If the proper action on seeing token YYLA.TYPE is to reduce or
       to detect an error, take that action.  */
    yyn += yyla.kind ();
    if (yyn < 0 || yylast_ < yyn || yycheck_[yyn] != yyla.kind ())
      {
        goto yydefault;
      }

    // Reduce or error.
    yyn = yytable_[yyn];
    if (yyn <= 0)
      {
        if (yy_table_value_is_error_ (yyn))
          goto yyerrlab;
        yyn = -yyn;
        goto yyreduce;
      }

    // Count tokens shifted since error; after three, turn off error status.
    if (yyerrstatus_)
      --yyerrstatus_;

    // Shift the lookahead token.
    yypush_ ("Shifting", state_type (yyn), YY_MOVE (yyla));
    goto yynewstate;


  /*-----------------------------------------------------------.
  | yydefault -- do the default action for the current state.  |
  `-----------------------------------------------------------*/
  yydefault:
    yyn = yydefact_[+yystack_[0].state];
    if (yyn == 0)
      goto yyerrlab;
    goto yyreduce;


  /*-----------------------------.
  | yyreduce -- do a reduction.  |
  `-----------------------------*/
  yyreduce:
    yylen = yyr2_[yyn];
    {
      stack_symbol_type yylhs;
      yylhs.state = yy_lr_goto_state_ (yystack_[yylen].state, yyr1_[yyn]);
      /* Variants are always initialized to an empty instance of the
         correct type. The default '$$ = $1' action is NOT applied
         when using variants.  */
      switch (yyr1_[yyn])
    {
      case symbol_kind::S_block: // block
        yylhs.value.emplace< BlockSt > ();
        break;

      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_expr_or: // expr_or
      case symbol_kind::S_expr_and: // expr_and
      case symbol_kind::S_expr_cmp: // expr_cmp
      case symbol_kind::S_expr_add: // expr_add
      case symbol_kind::S_expr_mul: // expr_mul
      case symbol_kind::S_expr_un: // expr_un
      case symbol_kind::S_expr_postfix: // expr_postfix
      case symbol_kind::S_primary: // primary
        yylhs.value.emplace< Expr > ();
        break;

      case symbol_kind::S_program: // program
        yylhs.value.emplace< Program > ();
        break;

      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_stmt_or_def: // stmt_or_def
      case symbol_kind::S_def: // def
        yylhs.value.emplace< Stmt > ();
        break;

      case symbol_kind::S_type: // type
        yylhs.value.emplace< Type > ();
        break;

      case symbol_kind::S_FLOAT_LITERAL: // FLOAT_LITERAL
        yylhs.value.emplace< float > ();
        break;

      case symbol_kind::S_INTEGER_LITERAL: // INTEGER_LITERAL
        yylhs.value.emplace< int > ();
        break;

      case symbol_kind::S_ID: // ID
      case symbol_kind::S_STRING_LITERAL: // STRING_LITERAL
        yylhs.value.emplace< string > ();
        break;

      case symbol_kind::S_lvalue_list: // lvalue_list
      case symbol_kind::S_expr_list_opt: // expr_list_opt
      case symbol_kind::S_expr_list: // expr_list
        yylhs.value.emplace< vector<Expr> > ();
        break;

      case symbol_kind::S_stmts: // stmts
      case symbol_kind::S_stmts_opt: // stmts_opt
        yylhs.value.emplace< vector<Stmt> > ();
        break;

      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_non_empty_type_list: // non_empty_type_list
        yylhs.value.emplace< vector<Type> > ();
        break;

      case symbol_kind::S_record_list: // record_list
        yylhs.value.emplace< vector<tuple<string,Expr>> > ();
        break;

      case symbol_kind::S_param_list_opt: // param_list_opt
      case symbol_kind::S_param_list: // param_list
      case symbol_kind::S_non_empty_param_list: // non_empty_param_list
      case symbol_kind::S_field_list: // field_list
      case symbol_kind::S_non_empty_field_list: // non_empty_field_list
        yylhs.value.emplace< vector<tuple<string,Type>> > ();
        break;

      default:
        break;
    }



      // Perform the reduction.
      YY_REDUCE_PRINT (yyn);
#if YY_EXCEPTIONS
      try
#endif // YY_EXCEPTIONS
        {
          switch (yyn)
            {
  case 2: // program: stmts
#line 85 "spl.y"
               { yylhs.value.as < Program > () = mkProgram(mkBlockSt(yystack_[0].value.as < vector<Stmt> > ())); program = yylhs.value.as < Program > (); }
#line 1126 "src/spl.parser.cpp"
    break;

  case 3: // stmt: lvalue EQUAL expr SEMI
#line 87 "spl.y"
                                   { yylhs.value.as < Stmt > () = mkAssignSt(yystack_[3].value.as < Expr > (),yystack_[1].value.as < Expr > ()); }
#line 1132 "src/spl.parser.cpp"
    break;

  case 4: // stmt: ID LP RP SEMI
#line 90 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkCallSt(yystack_[3].value.as < string > (), vector<Expr>()); }
#line 1138 "src/spl.parser.cpp"
    break;

  case 5: // stmt: ID LP expr_list RP SEMI
#line 91 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkCallSt(yystack_[4].value.as < string > (), yystack_[2].value.as < vector<Expr> > ()); }
#line 1144 "src/spl.parser.cpp"
    break;

  case 6: // stmt: block
#line 94 "spl.y"
                                                      { yylhs.value.as < Stmt > () = yystack_[0].value.as < BlockSt > (); }
#line 1150 "src/spl.parser.cpp"
    break;

  case 7: // stmt: block SEMI
#line 95 "spl.y"
                                                      { yylhs.value.as < Stmt > () = yystack_[1].value.as < BlockSt > (); }
#line 1156 "src/spl.parser.cpp"
    break;

  case 8: // stmt: READ LP lvalue_list RP SEMI
#line 98 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkReadSt(yystack_[2].value.as < vector<Expr> > ()); }
#line 1162 "src/spl.parser.cpp"
    break;

  case 9: // stmt: PRINT LP expr_list_opt RP SEMI
#line 101 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkPrintSt(yystack_[2].value.as < vector<Expr> > ()); }
#line 1168 "src/spl.parser.cpp"
    break;

  case 10: // stmt: IF LP expr RP stmt
#line 104 "spl.y"
                                                               { yylhs.value.as < Stmt > () = mkIfSt(yystack_[2].value.as < Expr > (), yystack_[0].value.as < Stmt > (), empty_block); }
#line 1174 "src/spl.parser.cpp"
    break;

  case 11: // stmt: IF LP expr RP stmt ELSE stmt
#line 105 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkIfSt(yystack_[4].value.as < Expr > (), yystack_[2].value.as < Stmt > (), yystack_[0].value.as < Stmt > ()); }
#line 1180 "src/spl.parser.cpp"
    break;

  case 12: // stmt: FOR LP ID EQUAL expr TO expr RP stmt
#line 108 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkForSt(yystack_[6].value.as < string > (), yystack_[4].value.as < Expr > (), yystack_[2].value.as < Expr > (), mkIntConst(1), yystack_[0].value.as < Stmt > ()); }
#line 1186 "src/spl.parser.cpp"
    break;

  case 13: // stmt: FOR LP ID EQUAL expr TO expr BY expr RP stmt
#line 109 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkForSt(yystack_[8].value.as < string > (), yystack_[6].value.as < Expr > (), yystack_[4].value.as < Expr > (), yystack_[2].value.as < Expr > (), yystack_[0].value.as < Stmt > ()); }
#line 1192 "src/spl.parser.cpp"
    break;

  case 14: // stmt: WHILE LP expr RP stmt
#line 112 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkWhileSt(yystack_[2].value.as < Expr > (), yystack_[0].value.as < Stmt > ()); }
#line 1198 "src/spl.parser.cpp"
    break;

  case 15: // stmt: LOOP stmt
#line 115 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkLoopSt(yystack_[0].value.as < Stmt > ()); }
#line 1204 "src/spl.parser.cpp"
    break;

  case 16: // stmt: EXIT SEMI
#line 118 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkExitSt(); }
#line 1210 "src/spl.parser.cpp"
    break;

  case 17: // stmt: RETURN SEMI
#line 121 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkReturnSt(); }
#line 1216 "src/spl.parser.cpp"
    break;

  case 18: // stmt: RETURN expr SEMI
#line 122 "spl.y"
                                                      { yylhs.value.as < Stmt > () = mkReturnValueSt(yystack_[1].value.as < Expr > ()); }
#line 1222 "src/spl.parser.cpp"
    break;

  case 19: // lvalue_list: lvalue
#line 126 "spl.y"
                                    { yylhs.value.as < vector<Expr> > () = elem(yystack_[0].value.as < Expr > ()); }
#line 1228 "src/spl.parser.cpp"
    break;

  case 20: // lvalue_list: lvalue_list COMMA lvalue
#line 127 "spl.y"
                                    { yystack_[2].value.as < vector<Expr> > ().push_back(yystack_[0].value.as < Expr > ()); yylhs.value.as < vector<Expr> > () = yystack_[2].value.as < vector<Expr> > (); }
#line 1234 "src/spl.parser.cpp"
    break;

  case 21: // stmts: stmts stmt_or_def
#line 132 "spl.y"
                                 { yystack_[1].value.as < vector<Stmt> > ().push_back(yystack_[0].value.as < Stmt > ()); yylhs.value.as < vector<Stmt> > () = yystack_[1].value.as < vector<Stmt> > (); }
#line 1240 "src/spl.parser.cpp"
    break;

  case 22: // stmts: stmt_or_def
#line 133 "spl.y"
                                 { yylhs.value.as < vector<Stmt> > () = vector<Stmt>({yystack_[0].value.as < Stmt > ()}); }
#line 1246 "src/spl.parser.cpp"
    break;

  case 23: // stmts_opt: %empty
#line 136 "spl.y"
                                    { yylhs.value.as < vector<Stmt> > () = vector<Stmt>(); }
#line 1252 "src/spl.parser.cpp"
    break;

  case 24: // stmts_opt: stmts
#line 137 "spl.y"
                                     { yylhs.value.as < vector<Stmt> > () = yystack_[0].value.as < vector<Stmt> > (); }
#line 1258 "src/spl.parser.cpp"
    break;

  case 25: // stmt_or_def: stmt
#line 140 "spl.y"
                              { yylhs.value.as < Stmt > () = yystack_[0].value.as < Stmt > (); }
#line 1264 "src/spl.parser.cpp"
    break;

  case 26: // stmt_or_def: def
#line 141 "spl.y"
                              { yylhs.value.as < Stmt > () = yystack_[0].value.as < Stmt > (); }
#line 1270 "src/spl.parser.cpp"
    break;

  case 27: // block: LB stmts_opt RB
#line 143 "spl.y"
                        { yylhs.value.as < BlockSt > () = mkBlockSt(yystack_[1].value.as < vector<Stmt> > ()); }
#line 1276 "src/spl.parser.cpp"
    break;

  case 30: // def: VAR ID COLON type EQUAL expr SEMI
#line 150 "spl.y"
                                          { yylhs.value.as < Stmt > () = mkVarDef(yystack_[5].value.as < string > (), yystack_[3].value.as < Type > (), yystack_[1].value.as < Expr > ()); }
#line 1282 "src/spl.parser.cpp"
    break;

  case 31: // def: VAR ID COLON type SEMI
#line 151 "spl.y"
                                        { yylhs.value.as < Stmt > () = mkVarDef(yystack_[3].value.as < string > (), yystack_[1].value.as < Type > (), mkNullExp()); }
#line 1288 "src/spl.parser.cpp"
    break;

  case 32: // def: VAR ID EQUAL expr SEMI
#line 152 "spl.y"
                                        { yylhs.value.as < Stmt > () = mkVarDef(yystack_[3].value.as < string > (), mkAnyType(), yystack_[1].value.as < Expr > ()); }
#line 1294 "src/spl.parser.cpp"
    break;

  case 33: // def: TYPE ID EQUAL type SEMI
#line 153 "spl.y"
                                        { yylhs.value.as < Stmt > () = mkTypeDef(yystack_[3].value.as < string > (), yystack_[1].value.as < Type > ()); }
#line 1300 "src/spl.parser.cpp"
    break;

  case 34: // def: DEF ID LP param_list_opt RP block optional_semi
#line 157 "spl.y"
          { yylhs.value.as < Stmt > () = mkFuncDef(yystack_[5].value.as < string > (), yystack_[3].value.as < vector<tuple<string,Type>> > (), mkNoType(), yystack_[1].value.as < BlockSt > ()); }
#line 1306 "src/spl.parser.cpp"
    break;

  case 35: // def: DEF ID LP param_list_opt RP COLON type block optional_semi
#line 161 "spl.y"
          { yylhs.value.as < Stmt > () = mkFuncDef(yystack_[7].value.as < string > (), yystack_[5].value.as < vector<tuple<string,Type>> > (), yystack_[2].value.as < Type > (), yystack_[1].value.as < BlockSt > ()); }
#line 1312 "src/spl.parser.cpp"
    break;

  case 36: // def: DEF ID LP param_list_opt RP ARROW type block optional_semi
#line 165 "spl.y"
          { yylhs.value.as < Stmt > () = mkFuncDef(yystack_[7].value.as < string > (), yystack_[5].value.as < vector<tuple<string,Type>> > (), yystack_[2].value.as < Type > (), yystack_[1].value.as < BlockSt > ()); }
#line 1318 "src/spl.parser.cpp"
    break;

  case 37: // lvalue: ID
#line 169 "spl.y"
                                        { yylhs.value.as < Expr > () = mkVar(yystack_[0].value.as < string > ()); }
#line 1324 "src/spl.parser.cpp"
    break;

  case 38: // lvalue: lvalue LSB expr RSB
#line 170 "spl.y"
                                        { yylhs.value.as < Expr > () = mkArrayDeref(yystack_[3].value.as < Expr > (), yystack_[1].value.as < Expr > ()); }
#line 1330 "src/spl.parser.cpp"
    break;

  case 39: // lvalue: lvalue DOT ID
#line 171 "spl.y"
                                        { yylhs.value.as < Expr > () = mkRecordDeref(yystack_[2].value.as < Expr > (), yystack_[0].value.as < string > ()); }
#line 1336 "src/spl.parser.cpp"
    break;

  case 40: // lvalue: lvalue SHARP INTEGER_LITERAL
#line 172 "spl.y"
                                        { yylhs.value.as < Expr > () = mkTupleDeref(yystack_[2].value.as < Expr > (), yystack_[0].value.as < int > ()); }
#line 1342 "src/spl.parser.cpp"
    break;

  case 41: // expr_list_opt: %empty
#line 175 "spl.y"
                { yylhs.value.as < vector<Expr> > () = vector<Expr>(); }
#line 1348 "src/spl.parser.cpp"
    break;

  case 42: // expr_list_opt: expr_list
#line 176 "spl.y"
    { yylhs.value.as < vector<Expr> > () = yystack_[0].value.as < vector<Expr> > (); }
#line 1354 "src/spl.parser.cpp"
    break;

  case 43: // expr_list: expr
#line 180 "spl.y"
                                 { yylhs.value.as < vector<Expr> > () = vector<Expr>({yystack_[0].value.as < Expr > ()}); }
#line 1360 "src/spl.parser.cpp"
    break;

  case 44: // expr_list: expr_list COMMA expr
#line 181 "spl.y"
                                 { yystack_[2].value.as < vector<Expr> > ().push_back(yystack_[0].value.as < Expr > ()); yylhs.value.as < vector<Expr> > () = yystack_[2].value.as < vector<Expr> > (); }
#line 1366 "src/spl.parser.cpp"
    break;

  case 45: // param_list_opt: %empty
#line 184 "spl.y"
                                         { yylhs.value.as < vector<tuple<string,Type>> > () = vector<tuple<string,Type>>(); }
#line 1372 "src/spl.parser.cpp"
    break;

  case 46: // param_list_opt: param_list
#line 185 "spl.y"
                                        { yylhs.value.as < vector<tuple<string,Type>> > () = yystack_[0].value.as < vector<tuple<string,Type>> > (); }
#line 1378 "src/spl.parser.cpp"
    break;

  case 47: // param_list: non_empty_param_list
#line 188 "spl.y"
            { yylhs.value.as < vector<tuple<string,Type>> > () = yystack_[0].value.as < vector<tuple<string,Type>> > (); }
#line 1384 "src/spl.parser.cpp"
    break;

  case 48: // non_empty_param_list: ID COLON type
#line 192 "spl.y"
                                  { yylhs.value.as < vector<tuple<string,Type>> > () = vector<tuple<string,Type>>{ make_tuple(yystack_[2].value.as < string > (),yystack_[0].value.as < Type > ()) }; }
#line 1390 "src/spl.parser.cpp"
    break;

  case 49: // non_empty_param_list: non_empty_param_list COMMA ID COLON type
#line 193 "spl.y"
                                                               { yystack_[4].value.as < vector<tuple<string,Type>> > ().push_back(make_tuple(yystack_[2].value.as < string > (),yystack_[0].value.as < Type > ())); yylhs.value.as < vector<tuple<string,Type>> > () = yystack_[4].value.as < vector<tuple<string,Type>> > (); }
#line 1396 "src/spl.parser.cpp"
    break;

  case 50: // record_list: ID EQUAL expr
#line 196 "spl.y"
                           { yylhs.value.as < vector<tuple<string,Expr>> > () = vector<tuple<string, Expr>>{ make_tuple(yystack_[2].value.as < string > (),yystack_[0].value.as < Expr > ()) }; }
#line 1402 "src/spl.parser.cpp"
    break;

  case 51: // record_list: record_list COMMA ID EQUAL expr
#line 197 "spl.y"
                                             { yystack_[4].value.as < vector<tuple<string,Expr>> > ().push_back(make_tuple(yystack_[2].value.as < string > (),yystack_[0].value.as < Expr > ())); yylhs.value.as < vector<tuple<string,Expr>> > () = yystack_[4].value.as < vector<tuple<string,Expr>> > (); }
#line 1408 "src/spl.parser.cpp"
    break;

  case 52: // type: INT
#line 201 "spl.y"
              { yylhs.value.as < Type > () = mkIntType(); }
#line 1414 "src/spl.parser.cpp"
    break;

  case 53: // type: FLOAT
#line 202 "spl.y"
              { yylhs.value.as < Type > () = mkFloatType(); }
#line 1420 "src/spl.parser.cpp"
    break;

  case 54: // type: STRING
#line 203 "spl.y"
              { yylhs.value.as < Type > () = mkStringType(); }
#line 1426 "src/spl.parser.cpp"
    break;

  case 55: // type: BOOLEAN
#line 204 "spl.y"
              { yylhs.value.as < Type > () = mkBooleanType(); }
#line 1432 "src/spl.parser.cpp"
    break;

  case 56: // type: TYPE
#line 205 "spl.y"
              { yylhs.value.as < Type > () = mkAnyType(); }
#line 1438 "src/spl.parser.cpp"
    break;

  case 57: // type: ID
#line 206 "spl.y"
              {  yylhs.value.as < Type > () = mkNamedType(yystack_[0].value.as < string > ()); }
#line 1444 "src/spl.parser.cpp"
    break;

  case 58: // type: ARRAY LSB type RSB
#line 207 "spl.y"
                                   { yylhs.value.as < Type > () = mkArrayType(yystack_[1].value.as < Type > ()); }
#line 1450 "src/spl.parser.cpp"
    break;

  case 59: // type: LB field_list RB
#line 208 "spl.y"
                               { yylhs.value.as < Type > () = mkRecordType(yystack_[1].value.as < vector<tuple<string,Type>> > ()); }
#line 1456 "src/spl.parser.cpp"
    break;

  case 60: // type: LP type_list RP
#line 209 "spl.y"
                      { 
      if (yystack_[1].value.as < vector<Type> > ().size() == 0) { yylhs.value.as < Type > () = mkNoType(); } // '()' becomes NoType
      else if (yystack_[1].value.as < vector<Type> > ().size() == 1) { yylhs.value.as < Type > () = yystack_[1].value.as < vector<Type> > ()[0]; } // (int) is just IntType
      else { yylhs.value.as < Type > () = mkTupleType(yystack_[1].value.as < vector<Type> > ()); }
    }
#line 1466 "src/spl.parser.cpp"
    break;

  case 61: // type: LP type_list RP ARROW type
#line 214 "spl.y"
                                 { yylhs.value.as < Type > () = mkFunctionType(yystack_[3].value.as < vector<Type> > (), yystack_[0].value.as < Type > ()); }
#line 1472 "src/spl.parser.cpp"
    break;

  case 62: // field_list: non_empty_field_list
#line 217 "spl.y"
            { yylhs.value.as < vector<tuple<string,Type>> > () = yystack_[0].value.as < vector<tuple<string,Type>> > (); }
#line 1478 "src/spl.parser.cpp"
    break;

  case 63: // non_empty_field_list: ID COLON type
#line 221 "spl.y"
                  { yylhs.value.as < vector<tuple<string,Type>> > () = vector<tuple<string, Type>>{ make_tuple(yystack_[2].value.as < string > (), yystack_[0].value.as < Type > ()) }; }
#line 1484 "src/spl.parser.cpp"
    break;

  case 64: // non_empty_field_list: non_empty_field_list COMMA ID COLON type
#line 222 "spl.y"
                                             { yystack_[4].value.as < vector<tuple<string,Type>> > ().push_back(make_tuple(yystack_[2].value.as < string > (), yystack_[0].value.as < Type > ())); yylhs.value.as < vector<tuple<string,Type>> > () = yystack_[4].value.as < vector<tuple<string,Type>> > (); }
#line 1490 "src/spl.parser.cpp"
    break;

  case 65: // type_list: %empty
#line 226 "spl.y"
                { yylhs.value.as < vector<Type> > () = vector<Type>(); }
#line 1496 "src/spl.parser.cpp"
    break;

  case 66: // type_list: non_empty_type_list
#line 227 "spl.y"
    { yylhs.value.as < vector<Type> > () = yystack_[0].value.as < vector<Type> > (); }
#line 1502 "src/spl.parser.cpp"
    break;

  case 67: // non_empty_type_list: type
#line 231 "spl.y"
         { yylhs.value.as < vector<Type> > () = vector<Type>{yystack_[0].value.as < Type > ()}; }
#line 1508 "src/spl.parser.cpp"
    break;

  case 68: // non_empty_type_list: non_empty_type_list COMMA type
#line 232 "spl.y"
                                   { yystack_[2].value.as < vector<Type> > ().push_back(yystack_[0].value.as < Type > ()); yylhs.value.as < vector<Type> > () = yystack_[2].value.as < vector<Type> > (); }
#line 1514 "src/spl.parser.cpp"
    break;

  case 69: // expr: expr_or
#line 240 "spl.y"
              { yylhs.value.as < Expr > () = yystack_[0].value.as < Expr > (); }
#line 1520 "src/spl.parser.cpp"
    break;

  case 70: // expr_or: expr_or OR expr_and
#line 242 "spl.y"
                               { yylhs.value.as < Expr > () = mkBinOpExp("or", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1526 "src/spl.parser.cpp"
    break;

  case 71: // expr_or: expr_and
#line 243 "spl.y"
                               { yylhs.value.as < Expr > () = yystack_[0].value.as < Expr > (); }
#line 1532 "src/spl.parser.cpp"
    break;

  case 72: // expr_and: expr_and AND expr_cmp
#line 246 "spl.y"
                                { yylhs.value.as < Expr > () = mkBinOpExp("and", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1538 "src/spl.parser.cpp"
    break;

  case 73: // expr_and: expr_cmp
#line 247 "spl.y"
                                { yylhs.value.as < Expr > () = yystack_[0].value.as < Expr > (); }
#line 1544 "src/spl.parser.cpp"
    break;

  case 74: // expr_cmp: expr_add LT expr_add
#line 250 "spl.y"
                                { yylhs.value.as < Expr > () = mkBinOpExp("lt", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1550 "src/spl.parser.cpp"
    break;

  case 75: // expr_cmp: expr_add LEQ expr_add
#line 251 "spl.y"
                                { yylhs.value.as < Expr > () = mkBinOpExp("leq", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1556 "src/spl.parser.cpp"
    break;

  case 76: // expr_cmp: expr_add GT expr_add
#line 252 "spl.y"
                                { yylhs.value.as < Expr > () = mkBinOpExp("gt", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1562 "src/spl.parser.cpp"
    break;

  case 77: // expr_cmp: expr_add GEQ expr_add
#line 253 "spl.y"
                                { yylhs.value.as < Expr > () = mkBinOpExp("geq", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1568 "src/spl.parser.cpp"
    break;

  case 78: // expr_cmp: expr_add EQ expr_add
#line 254 "spl.y"
                                { yylhs.value.as < Expr > () = mkBinOpExp("eq", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1574 "src/spl.parser.cpp"
    break;

  case 79: // expr_cmp: expr_add NEQ expr_add
#line 255 "spl.y"
                                { yylhs.value.as < Expr > () = mkBinOpExp("neq", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1580 "src/spl.parser.cpp"
    break;

  case 80: // expr_cmp: expr_add
#line 256 "spl.y"
                                { yylhs.value.as < Expr > () = yystack_[0].value.as < Expr > (); }
#line 1586 "src/spl.parser.cpp"
    break;

  case 81: // expr_add: expr_add PLUS expr_mul
#line 259 "spl.y"
                                  { yylhs.value.as < Expr > () = mkBinOpExp("plus", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1592 "src/spl.parser.cpp"
    break;

  case 82: // expr_add: expr_add MINUS expr_mul
#line 260 "spl.y"
                                  { yylhs.value.as < Expr > () = mkBinOpExp("minus", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1598 "src/spl.parser.cpp"
    break;

  case 83: // expr_add: expr_mul
#line 261 "spl.y"
                                 { yylhs.value.as < Expr > () = yystack_[0].value.as < Expr > (); }
#line 1604 "src/spl.parser.cpp"
    break;

  case 84: // expr_mul: expr_mul TIMES expr_un
#line 264 "spl.y"
                                 { yylhs.value.as < Expr > () = mkBinOpExp("times", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1610 "src/spl.parser.cpp"
    break;

  case 85: // expr_mul: expr_mul DIV expr_un
#line 265 "spl.y"
                                 { yylhs.value.as < Expr > () = mkBinOpExp("div", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1616 "src/spl.parser.cpp"
    break;

  case 86: // expr_mul: expr_mul MOD expr_un
#line 266 "spl.y"
                                 { yylhs.value.as < Expr > () = mkBinOpExp("mod", yystack_[2].value.as < Expr > (), yystack_[0].value.as < Expr > ()); }
#line 1622 "src/spl.parser.cpp"
    break;

  case 87: // expr_mul: expr_un
#line 267 "spl.y"
                                { yylhs.value.as < Expr > () = yystack_[0].value.as < Expr > (); }
#line 1628 "src/spl.parser.cpp"
    break;

  case 88: // expr_un: NOT expr_un
#line 270 "spl.y"
                                { yylhs.value.as < Expr > () = mkUnOpExp("not", yystack_[0].value.as < Expr > ()); }
#line 1634 "src/spl.parser.cpp"
    break;

  case 89: // expr_un: MINUS expr_un
#line 271 "spl.y"
                                    { yylhs.value.as < Expr > () = mkUnOpExp("minus", yystack_[0].value.as < Expr > ()); }
#line 1640 "src/spl.parser.cpp"
    break;

  case 90: // expr_un: expr_postfix
#line 272 "spl.y"
                                { yylhs.value.as < Expr > () = yystack_[0].value.as < Expr > (); }
#line 1646 "src/spl.parser.cpp"
    break;

  case 91: // expr_postfix: primary
#line 276 "spl.y"
      { yylhs.value.as < Expr > () = yystack_[0].value.as < Expr > (); }
#line 1652 "src/spl.parser.cpp"
    break;

  case 92: // expr_postfix: expr_postfix DOT ID
#line 277 "spl.y"
                                    { yylhs.value.as < Expr > () = mkRecordDeref(yystack_[2].value.as < Expr > (), yystack_[0].value.as < string > ()); }
#line 1658 "src/spl.parser.cpp"
    break;

  case 93: // expr_postfix: expr_postfix SHARP INTEGER_LITERAL
#line 278 "spl.y"
                                         { yylhs.value.as < Expr > () = mkTupleDeref(yystack_[2].value.as < Expr > (), yystack_[0].value.as < int > ()); }
#line 1664 "src/spl.parser.cpp"
    break;

  case 94: // expr_postfix: expr_postfix LSB expr RSB
#line 279 "spl.y"
                                    { yylhs.value.as < Expr > () = mkArrayDeref(yystack_[3].value.as < Expr > (), yystack_[1].value.as < Expr > ()); }
#line 1670 "src/spl.parser.cpp"
    break;

  case 95: // primary: ID
#line 284 "spl.y"
                                    { yylhs.value.as < Expr > () = mkVar(yystack_[0].value.as < string > ()); }
#line 1676 "src/spl.parser.cpp"
    break;

  case 96: // primary: INTEGER_LITERAL
#line 285 "spl.y"
                                    { yylhs.value.as < Expr > () = mkIntConst(yystack_[0].value.as < int > ()); }
#line 1682 "src/spl.parser.cpp"
    break;

  case 97: // primary: FLOAT_LITERAL
#line 286 "spl.y"
                                    { yylhs.value.as < Expr > () = mkFloatConst(yystack_[0].value.as < float > ()); }
#line 1688 "src/spl.parser.cpp"
    break;

  case 98: // primary: STRING_LITERAL
#line 287 "spl.y"
                                    { 
                                        string s = yystack_[0].value.as < string > ();
                                        if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
                                            s = s.substr(1, s.size()-2);
                                        yylhs.value.as < Expr > () = mkStringConst(s); 
                                    }
#line 1699 "src/spl.parser.cpp"
    break;

  case 99: // primary: TRUE
#line 293 "spl.y"
                                    { yylhs.value.as < Expr > () = mkBooleanConst(true); }
#line 1705 "src/spl.parser.cpp"
    break;

  case 100: // primary: FALSE
#line 294 "spl.y"
                                    { yylhs.value.as < Expr > () = mkBooleanConst(false); }
#line 1711 "src/spl.parser.cpp"
    break;

  case 101: // primary: LP RP
#line 295 "spl.y"
                                    { yylhs.value.as < Expr > () = mkNullExp(); }
#line 1717 "src/spl.parser.cpp"
    break;

  case 102: // primary: LP expr_list RP
#line 296 "spl.y"
                                     { yylhs.value.as < Expr > () = mkTupleExp(yystack_[1].value.as < vector<Expr> > ()); }
#line 1723 "src/spl.parser.cpp"
    break;

  case 103: // primary: ID LP RP
#line 297 "spl.y"
                                     { yylhs.value.as < Expr > () = mkCallExp(yystack_[2].value.as < string > (), vector<Expr>()); }
#line 1729 "src/spl.parser.cpp"
    break;

  case 104: // primary: ID LP expr_list RP
#line 298 "spl.y"
                                     { yylhs.value.as < Expr > () = mkCallExp(yystack_[3].value.as < string > (), yystack_[1].value.as < vector<Expr> > ()); }
#line 1735 "src/spl.parser.cpp"
    break;

  case 105: // primary: ARRAY LP expr COMMA expr RP
#line 299 "spl.y"
                                     { yylhs.value.as < Expr > () = mkArrayGen(yystack_[3].value.as < Expr > (), yystack_[1].value.as < Expr > ()); }
#line 1741 "src/spl.parser.cpp"
    break;

  case 106: // primary: LB record_list RB
#line 300 "spl.y"
                                     { yylhs.value.as < Expr > () = mkRecordExp(yystack_[1].value.as < vector<tuple<string,Expr>> > ()); }
#line 1747 "src/spl.parser.cpp"
    break;

  case 107: // primary: LSB expr_list RSB
#line 301 "spl.y"
                                     { yylhs.value.as < Expr > () = mkArrayExp(yystack_[1].value.as < vector<Expr> > ()); }
#line 1753 "src/spl.parser.cpp"
    break;

  case 108: // primary: FUNCTION LP param_list_opt RP COLON type block
#line 302 "spl.y"
                                                        { yylhs.value.as < Expr > () = mkFunctionExp(yystack_[4].value.as < vector<tuple<string,Type>> > (),yystack_[1].value.as < Type > (),yystack_[0].value.as < BlockSt > ()); }
#line 1759 "src/spl.parser.cpp"
    break;


#line 1763 "src/spl.parser.cpp"

            default:
              break;
            }
        }
#if YY_EXCEPTIONS
      catch (const syntax_error& yyexc)
        {
          YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
          error (yyexc);
          YYERROR;
        }
#endif // YY_EXCEPTIONS
      YY_SYMBOL_PRINT ("-> $$ =", yylhs);
      yypop_ (yylen);
      yylen = 0;

      // Shift the result of the reduction.
      yypush_ (YY_NULLPTR, YY_MOVE (yylhs));
    }
    goto yynewstate;


  /*--------------------------------------.
  | yyerrlab -- here on detecting error.  |
  `--------------------------------------*/
  yyerrlab:
    // If not already recovering from an error, report this error.
    if (!yyerrstatus_)
      {
        ++yynerrs_;
        std::string msg = YY_("syntax error");
        error (YY_MOVE (msg));
      }


    if (yyerrstatus_ == 3)
      {
        /* If just tried and failed to reuse lookahead token after an
           error, discard it.  */

        // Return failure if at end of input.
        if (yyla.kind () == symbol_kind::S_YYEOF)
          YYABORT;
        else if (!yyla.empty ())
          {
            yy_destroy_ ("Error: discarding", yyla);
            yyla.clear ();
          }
      }

    // Else will try to reuse lookahead token after shifting the error token.
    goto yyerrlab1;


  /*---------------------------------------------------.
  | yyerrorlab -- error raised explicitly by YYERROR.  |
  `---------------------------------------------------*/
  yyerrorlab:
    /* Pacify compilers when the user code never invokes YYERROR and
       the label yyerrorlab therefore never appears in user code.  */
    if (false)
      YYERROR;

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYERROR.  */
    yypop_ (yylen);
    yylen = 0;
    YY_STACK_PRINT ();
    goto yyerrlab1;


  /*-------------------------------------------------------------.
  | yyerrlab1 -- common code for both syntax error and YYERROR.  |
  `-------------------------------------------------------------*/
  yyerrlab1:
    yyerrstatus_ = 3;   // Each real token shifted decrements this.
    // Pop stack until we find a state that shifts the error token.
    for (;;)
      {
        yyn = yypact_[+yystack_[0].state];
        if (!yy_pact_value_is_default_ (yyn))
          {
            yyn += symbol_kind::S_YYerror;
            if (0 <= yyn && yyn <= yylast_
                && yycheck_[yyn] == symbol_kind::S_YYerror)
              {
                yyn = yytable_[yyn];
                if (0 < yyn)
                  break;
              }
          }

        // Pop the current state because it cannot handle the error token.
        if (yystack_.size () == 1)
          YYABORT;

        yy_destroy_ ("Error: popping", yystack_[0]);
        yypop_ ();
        YY_STACK_PRINT ();
      }
    {
      stack_symbol_type error_token;


      // Shift the error token.
      error_token.state = state_type (yyn);
      yypush_ ("Shifting", YY_MOVE (error_token));
    }
    goto yynewstate;


  /*-------------------------------------.
  | yyacceptlab -- YYACCEPT comes here.  |
  `-------------------------------------*/
  yyacceptlab:
    yyresult = 0;
    goto yyreturn;


  /*-----------------------------------.
  | yyabortlab -- YYABORT comes here.  |
  `-----------------------------------*/
  yyabortlab:
    yyresult = 1;
    goto yyreturn;


  /*-----------------------------------------------------.
  | yyreturn -- parsing is finished, return the result.  |
  `-----------------------------------------------------*/
  yyreturn:
    if (!yyla.empty ())
      yy_destroy_ ("Cleanup: discarding lookahead", yyla);

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYABORT or YYACCEPT.  */
    yypop_ (yylen);
    YY_STACK_PRINT ();
    while (1 < yystack_.size ())
      {
        yy_destroy_ ("Cleanup: popping", yystack_[0]);
        yypop_ ();
      }

    return yyresult;
  }
#if YY_EXCEPTIONS
    catch (...)
      {
        YYCDEBUG << "Exception caught: cleaning lookahead and stack\n";
        // Do not try to display the values of the reclaimed symbols,
        // as their printers might throw an exception.
        if (!yyla.empty ())
          yy_destroy_ (YY_NULLPTR, yyla);

        while (1 < yystack_.size ())
          {
            yy_destroy_ (YY_NULLPTR, yystack_[0]);
            yypop_ ();
          }
        throw;
      }
#endif // YY_EXCEPTIONS
  }

  void
  Parser::error (const syntax_error& yyexc)
  {
    error (yyexc.what ());
  }

#if YYDEBUG || 0
  const char *
  Parser::symbol_name (symbol_kind_type yysymbol)
  {
    return yytname_[yysymbol];
  }
#endif // #if YYDEBUG || 0









  const short Parser::yypact_ninf_ = -155;

  const signed char Parser::yytable_ninf_ = -1;

  const short
  Parser::yypact_[] =
  {
     239,   -41,   -18,    16,    26,   272,    27,    42,     5,    38,
      39,    48,   239,    53,   100,  -155,   239,  -155,    61,  -155,
       0,    60,  -155,    54,   224,  -155,   224,    63,    71,  -155,
      76,   224,  -155,   224,  -155,    93,    74,   224,    78,  -155,
    -155,  -155,    96,   117,   141,  -155,    97,     7,  -155,    35,
    -155,   135,    -4,   224,   239,   101,   150,  -155,  -155,  -155,
     224,   106,    98,   224,    99,   153,   120,   121,   126,  -155,
    -155,   -14,    37,   224,    99,  -155,  -155,  -155,   -12,   154,
     -22,   -32,   187,  -155,   224,   224,   224,   224,   224,   224,
     224,   224,   224,   224,   224,   224,   224,   116,   119,   224,
      73,   224,    73,   127,  -155,   132,    -9,   134,  -155,  -155,
     125,   138,   133,  -155,   136,   224,   272,   142,   224,    63,
     143,   144,   139,  -155,   224,   140,  -155,  -155,  -155,     9,
     141,  -155,     7,     7,    10,    10,    10,    10,    10,    10,
    -155,  -155,  -155,  -155,  -155,   137,   145,  -155,  -155,  -155,
    -155,  -155,    73,   148,  -155,   167,   168,    -2,   272,  -155,
     169,  -155,  -155,    73,   -26,   158,   159,   180,  -155,  -155,
      37,  -155,   224,   172,  -155,   203,  -155,  -155,    73,  -155,
     170,   173,   175,   171,   179,  -155,  -155,   224,  -155,  -155,
    -155,  -155,    73,    73,   177,   184,   224,   272,   178,    73,
     224,   176,   188,    73,    73,  -155,   185,   190,   181,   181,
    -155,  -155,    73,     1,  -155,  -155,   181,  -155,  -155,    73,
    -155,  -155,   186,  -155,   177,   177,  -155,   224,   272,  -155,
    -155,    73,  -155,  -155,   198,  -155,  -155,   272,  -155
  };

  const signed char
  Parser::yydefact_[] =
  {
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    23,    37,     0,    25,     2,    22,     6,    26,
       0,     0,    16,     0,     0,    15,    41,     0,     0,   100,
       0,     0,    99,     0,    17,     0,     0,     0,    95,    98,
      96,    97,     0,    69,    71,    73,    80,    83,    87,    90,
      91,     0,     0,     0,    24,     0,     0,     1,    21,     7,
       0,     0,     0,     0,    45,     0,     0,     0,    42,    43,
      37,     0,    19,     0,    45,    88,    89,   101,     0,     0,
       0,     0,     0,    18,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    27,     0,     0,     0,    40,    39,
       0,     0,     0,    46,    47,     0,     0,     0,     0,     0,
       0,     0,     0,   102,     0,     0,   106,   107,   103,     0,
      70,    72,    81,    82,    74,    75,    76,    77,    78,    79,
      85,    86,    84,    93,    92,     0,     0,    55,    53,    52,
      54,    56,    65,     0,    57,     0,     0,     0,     0,     4,
       0,     3,    38,     0,     0,     0,     0,    10,     9,    44,
      20,     8,     0,     0,    50,     0,   104,    94,     0,    67,
       0,    66,     0,     0,    62,    33,    32,     0,    31,    14,
       5,    48,     0,     0,    28,     0,     0,     0,     0,     0,
       0,     0,    60,     0,     0,    59,     0,     0,     0,     0,
      29,    34,     0,     0,    11,   105,     0,    51,    58,     0,
      68,    63,     0,    30,    28,    28,    49,     0,     0,   108,
      61,     0,    35,    36,     0,    12,    64,     0,    13
  };

  const short
  Parser::yypgoto_[] =
  {
    -155,  -155,    -5,  -155,   235,  -155,   -11,  -140,  -154,  -155,
     -23,  -155,    -7,   174,  -155,  -155,  -155,   -89,  -155,  -155,
    -155,  -155,    -6,  -155,   165,   191,    67,    -3,   -30,  -155,
    -155
  };

  const unsigned char
  Parser::yydefgoto_[] =
  {
       0,    14,    15,    71,    16,    55,    17,    18,   211,    19,
      20,    67,    68,   112,   113,   114,    80,   155,   183,   184,
     180,   181,    69,    43,    44,    45,    46,    47,    48,    49,
      50
  };

  const unsigned char
  Parser::yytable_[] =
  {
      25,    75,    42,    76,    72,    58,   101,   227,   187,    28,
      60,   118,    21,   157,   192,    94,   193,    29,    66,   127,
      30,   125,    12,    22,   194,    31,    95,   126,    78,   119,
      81,   118,    32,   120,   118,   123,   102,    33,   160,   188,
      96,    86,    87,    58,    61,    62,    34,   103,   228,   106,
      63,    35,   118,    36,   107,    37,   176,   110,    38,    39,
      40,    41,    23,   179,   140,   141,   142,   121,   224,   225,
     232,   233,    24,    26,   191,   129,   229,   146,   147,    97,
      98,    61,    62,   132,   133,    99,   148,    63,    27,   201,
     149,    51,    52,   145,    53,   156,   170,    28,   150,    56,
      57,   151,    59,   208,   209,    29,    64,    65,    30,   166,
     216,   167,   169,    31,   220,   221,    70,    73,   174,   152,
      32,   153,    74,   226,    82,    33,   154,    79,    86,    87,
     230,    88,    89,    90,    91,    92,    93,    83,    84,    35,
      77,    36,   236,    37,    85,   100,    38,    39,    40,    41,
     104,   109,   111,   189,    28,   134,   135,   136,   137,   138,
     139,   108,    29,   115,   124,    30,   198,   116,   117,   118,
      31,   143,   144,   159,   158,   161,   162,    32,   163,   165,
     164,   207,    33,   168,   171,   196,   173,   172,   177,   197,
     213,    28,   214,   175,   217,   178,    35,   105,    36,    29,
      37,   182,    30,    38,    39,    40,    41,    31,   185,   186,
     190,   195,   199,   200,    32,   204,   203,   202,   210,    33,
     205,   234,   206,   235,   212,   215,   231,   218,    28,    12,
     219,   223,   238,    35,   128,    36,    29,    37,   222,    30,
      38,    39,    40,    41,    31,   237,     1,    54,   122,   130,
       2,    32,     0,     3,     0,     4,    33,     5,     0,     0,
       0,     6,     7,     8,     0,     0,     0,     9,    10,    11,
      35,     0,    36,     0,    37,     0,   131,    38,    39,    40,
      41,     0,     0,     2,     0,     0,     3,    12,     4,     0,
       5,     0,    13,     0,     6,     7,     8,     0,     0,     0,
       0,     0,    11,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      12,     0,     0,     0,     0,    13
  };

  const short
  Parser::yycheck_[] =
  {
       5,    31,     8,    33,    27,    16,    10,     6,    10,     4,
      10,    43,    53,   102,    40,     8,    42,    12,    24,    51,
      15,    43,    48,    41,   164,    20,    19,    49,    35,    43,
      37,    43,    27,    47,    43,    47,    40,    32,    47,    41,
      33,    31,    32,    54,    44,    45,    41,    53,    47,    56,
      50,    46,    43,    48,    60,    50,    47,    63,    53,    54,
      55,    56,    46,   152,    94,    95,    96,    73,   208,   209,
     224,   225,    46,    46,   163,    82,   216,     4,     5,    44,
      45,    44,    45,    86,    87,    50,    13,    50,    46,   178,
      17,    53,    53,    99,    46,   101,   119,     4,    25,    46,
       0,    28,    41,   192,   193,    12,    46,    53,    15,   115,
     199,   116,   118,    20,   203,   204,    53,    46,   124,    46,
      27,    48,    46,   212,    46,    32,    53,    53,    31,    32,
     219,    34,    35,    36,    37,    38,    39,    41,    21,    46,
      47,    48,   231,    50,     3,    10,    53,    54,    55,    56,
      49,    53,    53,   158,     4,    88,    89,    90,    91,    92,
      93,    55,    12,    10,    10,    15,   172,    47,    47,    43,
      20,    55,    53,    41,    47,    41,    51,    27,    40,    43,
      47,   187,    32,    41,    41,    26,    47,    43,    51,     9,
     196,     4,   197,    53,   200,    50,    46,    47,    48,    12,
      50,    53,    15,    53,    54,    55,    56,    20,    41,    41,
      41,    53,    40,    10,    27,    40,    43,    47,    41,    32,
      49,   227,    43,   228,    40,    47,    40,    51,     4,    48,
      42,    41,   237,    46,    47,    48,    12,    50,    53,    15,
      53,    54,    55,    56,    20,    47,     7,    12,    74,    84,
      11,    27,    -1,    14,    -1,    16,    32,    18,    -1,    -1,
      -1,    22,    23,    24,    -1,    -1,    -1,    28,    29,    30,
      46,    -1,    48,    -1,    50,    -1,    85,    53,    54,    55,
      56,    -1,    -1,    11,    -1,    -1,    14,    48,    16,    -1,
      18,    -1,    53,    -1,    22,    23,    24,    -1,    -1,    -1,
      -1,    -1,    30,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      48,    -1,    -1,    -1,    -1,    53
  };

  const signed char
  Parser::yystos_[] =
  {
       0,     7,    11,    14,    16,    18,    22,    23,    24,    28,
      29,    30,    48,    53,    59,    60,    62,    64,    65,    67,
      68,    53,    41,    46,    46,    60,    46,    46,     4,    12,
      15,    20,    27,    32,    41,    46,    48,    50,    53,    54,
      55,    56,    80,    81,    82,    83,    84,    85,    86,    87,
      88,    53,    53,    46,    62,    63,    46,     0,    64,    41,
      10,    44,    45,    50,    46,    53,    80,    69,    70,    80,
      53,    61,    68,    46,    46,    86,    86,    47,    70,    53,
      74,    70,    46,    41,    21,     3,    31,    32,    34,    35,
      36,    37,    38,    39,     8,    19,    33,    44,    45,    50,
      10,    10,    40,    80,    49,    47,    70,    80,    55,    53,
      80,    53,    71,    72,    73,    10,    47,    47,    43,    43,
      47,    80,    71,    47,    10,    43,    49,    51,    47,    70,
      82,    83,    85,    85,    84,    84,    84,    84,    84,    84,
      86,    86,    86,    55,    53,    80,     4,     5,    13,    17,
      25,    28,    46,    48,    53,    75,    80,    75,    47,    41,
      47,    41,    51,    40,    47,    43,    80,    60,    41,    80,
      68,    41,    43,    47,    80,    53,    47,    51,    50,    75,
      78,    79,    53,    76,    77,    41,    41,    10,    41,    60,
      41,    75,    40,    42,    65,    53,    26,     9,    80,    40,
      10,    75,    47,    43,    40,    49,    43,    80,    75,    75,
      41,    66,    40,    80,    60,    47,    75,    80,    51,    42,
      75,    75,    53,    41,    65,    65,    75,     6,    47,    65,
      75,    40,    66,    66,    80,    60,    75,    47,    60
  };

  const signed char
  Parser::yyr1_[] =
  {
       0,    58,    59,    60,    60,    60,    60,    60,    60,    60,
      60,    60,    60,    60,    60,    60,    60,    60,    60,    61,
      61,    62,    62,    63,    63,    64,    64,    65,    66,    66,
      67,    67,    67,    67,    67,    67,    67,    68,    68,    68,
      68,    69,    69,    70,    70,    71,    71,    72,    73,    73,
      74,    74,    75,    75,    75,    75,    75,    75,    75,    75,
      75,    75,    76,    77,    77,    78,    78,    79,    79,    80,
      81,    81,    82,    82,    83,    83,    83,    83,    83,    83,
      83,    84,    84,    84,    85,    85,    85,    85,    86,    86,
      86,    87,    87,    87,    87,    88,    88,    88,    88,    88,
      88,    88,    88,    88,    88,    88,    88,    88,    88
  };

  const signed char
  Parser::yyr2_[] =
  {
       0,     2,     1,     4,     4,     5,     1,     2,     5,     5,
       5,     7,     9,    11,     5,     2,     2,     2,     3,     1,
       3,     2,     1,     0,     1,     1,     1,     3,     0,     1,
       7,     5,     5,     5,     7,     9,     9,     1,     4,     3,
       3,     0,     1,     1,     3,     0,     1,     1,     3,     5,
       3,     5,     1,     1,     1,     1,     1,     1,     4,     3,
       3,     5,     1,     3,     5,     0,     1,     1,     3,     1,
       3,     1,     3,     1,     3,     3,     3,     3,     3,     3,
       1,     3,     3,     1,     3,     3,     3,     1,     2,     2,
       1,     1,     3,     3,     4,     1,     1,     1,     1,     1,
       1,     2,     3,     3,     4,     6,     3,     3,     7
  };


#if YYDEBUG
  // YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
  // First, the terminals, then, starting at \a YYNTOKENS, nonterminals.
  const char*
  const Parser::yytname_[] =
  {
  "\"end of file\"", "error", "\"invalid token\"", "AND", "ARRAY",
  "BOOLEAN", "BY", "DEF", "DIV", "ELSE", "EQUAL", "EXIT", "FALSE", "FLOAT",
  "FOR", "FUNCTION", "IF", "INT", "LOOP", "MOD", "NOT", "OR", "PRINT",
  "READ", "RETURN", "STRING", "TO", "TRUE", "TYPE", "VAR", "WHILE", "PLUS",
  "MINUS", "TIMES", "LT", "LEQ", "GT", "GEQ", "EQ", "NEQ", "COLON", "SEMI",
  "ARROW", "COMMA", "SHARP", "DOT", "LP", "RP", "LB", "RB", "LSB", "RSB",
  "UMINUS", "ID", "STRING_LITERAL", "INTEGER_LITERAL", "FLOAT_LITERAL",
  "IFX", "$accept", "program", "stmt", "lvalue_list", "stmts", "stmts_opt",
  "stmt_or_def", "block", "optional_semi", "def", "lvalue",
  "expr_list_opt", "expr_list", "param_list_opt", "param_list",
  "non_empty_param_list", "record_list", "type", "field_list",
  "non_empty_field_list", "type_list", "non_empty_type_list", "expr",
  "expr_or", "expr_and", "expr_cmp", "expr_add", "expr_mul", "expr_un",
  "expr_postfix", "primary", YY_NULLPTR
  };
#endif


#if YYDEBUG
  const short
  Parser::yyrline_[] =
  {
       0,    85,    85,    87,    90,    91,    94,    95,    98,   101,
     104,   105,   108,   109,   112,   115,   118,   121,   122,   126,
     127,   132,   133,   136,   137,   140,   141,   143,   145,   147,
     150,   151,   152,   153,   156,   160,   164,   169,   170,   171,
     172,   175,   176,   180,   181,   184,   185,   188,   192,   193,
     196,   197,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   214,   217,   221,   222,   226,   227,   231,   232,   240,
     242,   243,   246,   247,   250,   251,   252,   253,   254,   255,
     256,   259,   260,   261,   264,   265,   266,   267,   270,   271,
     272,   276,   277,   278,   279,   284,   285,   286,   287,   293,
     294,   295,   296,   297,   298,   299,   300,   301,   302
  };

  void
  Parser::yy_stack_print_ () const
  {
    *yycdebug_ << "Stack now";
    for (stack_type::const_iterator
           i = yystack_.begin (),
           i_end = yystack_.end ();
         i != i_end; ++i)
      *yycdebug_ << ' ' << int (i->state);
    *yycdebug_ << '\n';
  }

  void
  Parser::yy_reduce_print_ (int yyrule) const
  {
    int yylno = yyrline_[yyrule];
    int yynrhs = yyr2_[yyrule];
    // Print the symbols being reduced, and their result.
    *yycdebug_ << "Reducing stack by rule " << yyrule - 1
               << " (line " << yylno << "):\n";
    // The symbols being reduced.
    for (int yyi = 0; yyi < yynrhs; yyi++)
      YY_SYMBOL_PRINT ("   $" << yyi + 1 << " =",
                       yystack_[(yynrhs) - (yyi + 1)]);
  }
#endif // YYDEBUG

  Parser::symbol_kind_type
  Parser::yytranslate_ (int t) YY_NOEXCEPT
  {
    // YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to
    // TOKEN-NUM as returned by yylex.
    static
    const signed char
    translate_table[] =
    {
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57
    };
    // Last valid token kind.
    const int code_max = 312;

    if (t <= 0)
      return symbol_kind::S_YYEOF;
    else if (t <= code_max)
      return static_cast <symbol_kind_type> (translate_table[t]);
    else
      return symbol_kind::S_YYUNDEF;
  }

#line 15 "spl.y"
} // splc
#line 2293 "src/spl.parser.cpp"

#line 308 "spl.y"


/* Error reporting: keep your existing implementation ; aka dont delete*/
void splc::Parser::error ( const string &msg ) {
  throw runtime_error(msg+" ("+to_string(line_number)+":"
       +to_string(position)+") at token '"+scanner->YYText()+"'");
}
