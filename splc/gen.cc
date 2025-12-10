/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "gen/gen.y"

/*
 * Copyright © 2024 Leonidas Fegaras, University of Texas at Arlington
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <vector>
#include <tuple>
#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <memory>

using namespace std;

template< typename T >
vector<T>* elem ( T x ) {
  auto a { new vector<T>({ x }) };
  return a;
}

vector<string> cxx_externals { "Environment" };

class gtype {
public:
  string* name;
  vector<gtype*>* params;
  bool isRef;

  string toString ( bool byref = false ) const {
    string s { *name };
    if (params && params->size() > 0) {
      s += "<";
      int i = 0;
      for ( auto t: *params ) {
        if (i > 0) s += ",";
        s += (t == nullptr) ? "null" : (t->toString());
        i++;
      }
      s += ">";
    }
    for ( auto c: cxx_externals )
      if (*name == c)
	return s+"*";
    if (!byref)
      return s;
    else return "const "+s+"&";
  }

  string meta () const { return toString(); }
};

string new_var () {
  static int new_var_count = 0;
  return "x$"+to_string(new_var_count++);
}

tuple<string,string> make_meta ( string v, gtype tp ) {
  if (*tp.name == "int")
    return tuple<string,string>("new (GC) NInt("+v+")","");
  else if (*tp.name == "string")
    return tuple<string,string>("new (GC) NString("+v+")","");
  else if (*tp.name == "float")
    return tuple<string,string>("new (GC) NFloat("+v+")","");
  else if (*tp.name == "bool")
    return tuple<string,string>("new (GC) NBool("+v+")","");
  else if (tp.params == nullptr || tp.params->size() == 0)
    return tuple<string,string>("("+v+"==nullptr)?nullptr:("+v+"->meta())","");
  else if (tp.params != nullptr && tp.params->size() > 0) {
    if (*tp.name == "list")
      return tuple<string,string>("new (GC) NId(\"[...]\")","");  // to avoid recursive env
    else if (*tp.name == "vector" || *tp.name == "list") {
      string nv { new_var() };
      string vs { new_var() };
      auto t { make_meta(nv,*(*tp.params)[0]) };
      string gs { "   vector<Node*>* "+vs+" = new (GC) vector<Node*>();\n" };
      gs += "   for ( auto "+nv+": "+v+" ) {\n";
      gs += get<1>(t)+"      "+vs+"->push_back("+get<0>(t)+");\n   }\n";
      return tuple<string,string>("new (GC) NVec("+vs+")",gs);
    } else if (*tp.name == "tuple") {
      string gs { "" };
      string e { "{ " };
      int i = 0;
      for ( auto ptp: *tp.params ) {
        if (i > 0) e += ", ";
        auto t { make_meta("get<"+to_string(i)+">("+v+")",*ptp) };
        e += get<0>(t);
        gs += get<1>(t);
        i++;
      }
      e += " }";
      return tuple<string,string>("new (GC) NTuple(new (GC) vector<Node*>("+e+"))",gs);
    } else return tuple<string,string>("new (GC) NId(\""+*tp.name+"\")","");
  } else return tuple<string,string>("error","");
}

tuple<string,string> make_equal ( const string &v, const string &w, const gtype &tp ) {
  if (*tp.name == "int" || *tp.name == "string" || *tp.name == "float" || *tp.name == "bool")
    return tuple<string,string>(v+" == "+w,"");
  else if (tp.params == nullptr || tp.params->size() == 0)
    return tuple<string,string>("*"+v+" == *"+w,"");
  else if (*tp.name == "vector") {
    auto t { make_equal(""+v+"[i]",""+w+"[i]",*(*tp.params)[0]) };
    string gs { "   if ("+v+".size() != "+w+".size()) return false;\n" };
    gs += "   for ( int i = 0; i < "+v+".size(); i++ )\n";
    gs += "      if (!("+get<0>(t)+")) return false;\n";
    return tuple<string,string>("true",gs);
  } else if (*tp.name == "list") {
    auto t { make_equal("get<0>(zipped)","get<1>(zipped)",*(*tp.params)[0]) };
    string gs = "   if ("+v+".size() != "+w+".size()) return false;\n";
    gs += "   for ( auto&& zipped: zip("+v+","+w+") )\n";
    gs += "      if (!("+get<0>(t)+")) return false;\n";
    return tuple<string,string>("true",gs);
  } else if (*tp.name == "tuple") {
    string gs { "" };
    string e { "" };
    int i = 0;
    for ( auto ptp: *tp.params ) {
      if (i > 0) e += " && ";
      auto t = make_equal("get<"+to_string(i)+">("+v+")",
                          "get<"+to_string(i)+">("+w+")",*ptp);
      e += get<0>(t);
      gs += get<1>(t);
      i++;
    }
    return tuple<string,string>(e,gs);
  } else return tuple<string,string>("true","");
}

template<typename ... Args>
const char* sf ( const string& format, Args ... args ) {
  int size_s = snprintf( nullptr, 0, format.c_str(), args ... ) + 1;
  if (size_s <= 0)
    throw runtime_error( "Error during formatting." );
  auto size = static_cast<size_t>(size_s);
  char* buf { new char[size] };
  snprintf( buf, size, format.c_str(), args ... );
  return buf;
}

static vector<tuple<string,vector<tuple<string*,gtype*>*>*,vector<string>*>> abstract_classes;
static vector<tuple<string,string,vector<tuple<string*,gtype*>*>*>> sub_classes;

static int line_number = 1;

int yylex ();

void yyerror ( const string &error ) {
  cerr << error << endl;
}

ofstream hout;
ofstream sout;

char* include_file;


#line 241 "gen.cc"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif


/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    ID = 258,                      /* ID  */
    class_token = 259              /* class_token  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 171 "gen/gen.y"

  vector<gtype*>*                 Targs;
  vector<tuple<string*,gtype*>*>* Tattrs;
  gtype*                          Ttp;
  string*                         Tstring;

#line 299 "gen.cc"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);



/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ID = 3,                         /* ID  */
  YYSYMBOL_class_token = 4,                /* class_token  */
  YYSYMBOL_5_ = 5,                         /* ';'  */
  YYSYMBOL_6_ = 6,                         /* ':'  */
  YYSYMBOL_7_ = 7,                         /* '('  */
  YYSYMBOL_8_ = 8,                         /* ')'  */
  YYSYMBOL_9_ = 9,                         /* ','  */
  YYSYMBOL_10_ = 10,                       /* '<'  */
  YYSYMBOL_11_ = 11,                       /* '>'  */
  YYSYMBOL_12_ = 12,                       /* '*'  */
  YYSYMBOL_YYACCEPT = 13,                  /* $accept  */
  YYSYMBOL_prog = 14,                      /* prog  */
  YYSYMBOL_15_1 = 15,                      /* $@1  */
  YYSYMBOL_classes = 16,                   /* classes  */
  YYSYMBOL_cdef = 17,                      /* cdef  */
  YYSYMBOL_attrs = 18,                     /* attrs  */
  YYSYMBOL_atrs = 19,                      /* atrs  */
  YYSYMBOL_args = 20,                      /* args  */
  YYSYMBOL_tp = 21                         /* tp  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   26

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  13
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  9
/* YYNRULES -- Number of rules.  */
#define YYNRULES  16
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  33

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   259


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       7,     8,    12,     2,     9,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     6,     5,
      10,     2,    11,     2,     2,     2,     2,     2,     2,     2,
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
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   189,   189,   189,   315,   317,   321,   355,   366,   367,
     370,   371,   374,   375,   378,   379,   380
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "ID", "class_token",
  "';'", "':'", "'('", "')'", "','", "'<'", "'>'", "'*'", "$accept",
  "prog", "$@1", "classes", "cdef", "attrs", "atrs", "args", "tp", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-20)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -20,     6,    -3,   -20,     8,    -3,     9,     2,    10,   -20,
      13,    14,   -20,    11,    12,    15,    16,     0,    14,    14,
     -20,    14,   -20,   -20,    18,    -4,     7,     1,   -20,    14,
     -20,   -20,     7
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       2,     0,     0,     1,     0,     3,     0,     0,     0,     4,
       0,     8,     5,     0,    14,     0,     9,     0,     8,     0,
       7,     0,    10,    16,     0,     0,    12,     0,     6,     0,
      15,    11,    13
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -20,   -20,   -20,   -20,    19,     3,   -20,   -20,   -19
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     2,     5,     6,    15,    16,    25,    17
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      26,     4,    27,    22,    31,    29,     3,    30,    10,    11,
      32,     7,    23,    23,     9,    12,    13,    14,    18,    23,
       0,    24,    19,    20,     8,    21,    28
};

static const yytype_int8 yycheck[] =
{
      19,     4,    21,     3,     3,     9,     0,    11,     6,     7,
      29,     3,    12,    12,     5,     5,     3,     3,     7,    12,
      -1,    18,    10,     8,     5,     9,     8
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    14,    15,     0,     4,    16,    17,     3,    17,     5,
       6,     7,     5,     3,     3,    18,    19,    21,     7,    10,
       8,     9,     3,    12,    18,    20,    21,    21,     8,     9,
      11,     3,    21
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    13,    15,    14,    16,    16,    17,    17,    18,    18,
      19,    19,    20,    20,    21,    21,    21
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     2,     2,     3,     7,     5,     0,     1,
       2,     4,     1,     3,     1,     4,     2
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 189 "gen/gen.y"
      { hout << "#include \"Node.h\"\n\n";
        string defname;
	for ( char c: string(include_file) )
	  defname += (c == '.' || c == '/') ? '_' : c;
        hout << "#ifndef " << defname << "_incl\n#define "
	     << defname << "_incl 1\n";
        sout << "#include \"" << include_file << "\"\n\n"; }
#line 1308 "gen.cc"
    break;

  case 3: /* prog: $@1 classes  */
#line 197 "gen/gen.y"
      { for ( auto x: abstract_classes ) {
          hout << "class " << get<0>(x) << "_;\n";
	  hout << "typedef " << get<0>(x) << "_* " << get<0>(x) << ";\n";
          for ( auto c: *get<2>(x) ) {
            hout << "class " << c << "_;\n";
	    hout << "typedef " << c << "_* " << c << ";\n";
	  }
        }
        hout << endl;
        for ( auto x: abstract_classes ) {
          hout << "class " << get<0>(x) << "_ { public:\n";
          for ( auto attr: *get<1>(x) )
            hout << get<1>(*attr)->toString() << " " << *get<0>(*attr) << ";\n";
          if (get<2>(x)->empty()) {
            hout << "Node* meta () const;\n";
            hout << "bool operator== ( const " << get<0>(x) << "_ &that ) const;\n";
          } else {
            hout << "virtual Node* meta () const = 0;\n";
            hout << "virtual bool operator== ( const " << get<0>(x) << "_ &that ) const = 0;\n";
          }
          hout << "string toString () const { return meta()->toString(); }\n";
          hout << "string pretty ( const string &prefix = \"\" ) const { return meta()->pretty(prefix); }\n";
          for ( auto c: *get<2>(x) ) {
            hout << c << " to" << c << " () const;\n";
            hout << "inline bool is" << c << " () const { return to" << c << "() != nullptr; };\n";
          }
          hout << "};\n\n";
        }
        hout << *(yyvsp[0].Tstring);
        for ( auto x: abstract_classes ) {
          if (get<2>(x)->empty()) {
            sout << get<0>(x) << " mk" << get<0>(x) << "( ";
            hout << get<0>(x) << " mk" << get<0>(x) << "( ";
            int i = 0;
            for ( auto attr: *get<1>(x) )
              if (*get<0>(*attr) != "line_number" && *get<0>(*attr) != "position") {
                if (i > 0) { sout << ", "; hout << ", "; }
                auto tpn { get<1>(*attr)->toString(true) };
                sout << tpn << " " << *get<0>(*attr);
                hout << tpn << " " << *get<0>(*attr);
                i++;
              }
            sout << " ) {\n   " << get<0>(x) << " o = new (GC) " << get<0>(x) << "_();\n";
            hout << " );\n";
            for ( auto attr: *get<1>(x) )
              sout << sf("   o->%s = %s;\n",get<0>(*attr)->c_str(),get<0>(*attr)->c_str());
            sout << "   return o;\n};\n";
            sout << "Node* " << get<0>(x) << "_::meta () const {\n";
            if (get<1>(x)->size() > 0) {
              string gs = "";
              string e = "{ ";
              int i = 0;
              for ( auto attr: *get<1>(x) ) {
                if (i > 0) e += ", ";
                auto t = make_meta(*get<0>(*attr),*get<1>(*attr));
                e += get<0>(t);
                gs += get<1>(t);
                i++;
              }
              e += " }";
              sout << gs << "   return new (GC) NCall(\"" << get<0>(x)
                   << "\",new (GC) vector<Node*>("+e+"));\n};\n\n";
            } else sout << "return new (GC) NId(\"" << get<0>(x) << "\");\n};\n";
            sout << "bool " << get<0>(x) << "_::operator== ( const " << get<0>(x) << "_ &that ) const  {\n";
            string e = "   return ";
            if (get<1>(x)->size() > 0) {
              string gs = "";
              int i = 0;
              for ( auto attr: *get<1>(x) )
                if (*get<0>(*attr) != "line_number" && *get<0>(*attr) != "position") {
                  if (i > 0) e += " && ";
                  auto t = make_equal(*get<0>(*attr),"that."+*get<0>(*attr),*get<1>(*attr));
                  e += get<0>(t);
                  gs += get<1>(t);
                  i++;
                }
              sout << gs << e << ";\n};\n";
            }
          }
        }
        for ( auto x: sub_classes ) {
          sout << sf("Node* %s""_::meta () const {\n",get<0>(x).c_str());
          if (get<2>(x)->size() > 0) {
            string gs = "";
            string e = "{ ";
            int i = 0;
            for ( auto attr:  *get<2>(x) ) {
              if (i > 0) e += ", ";
              auto t = make_meta(*get<0>(*attr),*get<1>(*attr));
              e += get<0>(t);
              gs += get<1>(t);
              i++;
            }
            e += " }";
            sout << gs << "   return new (GC) NCall(\"" << get<0>(x)
                 << "\",new (GC) vector<Node*>("+e+"));\n};\n";
          } else sout << "return new (GC) NId(\"" << get<0>(x) << "\");\n};\n\n";
          sout << "bool " << get<0>(x) << "_::operator== ( const " << get<1>(x) << "_ &that ) const {\n";
          if (get<2>(x)->size() > 0) {
            string gs = "";
            sout << "   if (that.is" << get<0>(x) << "()) {\n";
            sout << "      auto that_ = that.to" << get<0>(x) << "();\n";
            string e = "      return ";
            int i = 0;
            for ( auto attr: *get<2>(x) ) {
              if (i > 0) e += " && ";
              auto t = make_equal(*get<0>(*attr),"that_->"+*get<0>(*attr),*get<1>(*attr));
              e += get<0>(t);
              gs += get<1>(t);
              i++;
            }
            sout << gs << e << ";\n   } else return false;\n};\n";
          } else sout << "   return that.is" << get<0>(x) << "();\n}\n";
        }
	hout << "#endif\n";
      }
#line 1429 "gen.cc"
    break;

  case 4: /* classes: cdef ';'  */
#line 316 "gen/gen.y"
         { (yyval.Tstring) = (yyvsp[-1].Tstring); }
#line 1435 "gen.cc"
    break;

  case 5: /* classes: classes cdef ';'  */
#line 318 "gen/gen.y"
         { (yyval.Tstring) = new string(*(yyvsp[-2].Tstring)+*(yyvsp[-1].Tstring)); }
#line 1441 "gen.cc"
    break;

  case 6: /* cdef: class_token ID ':' ID '(' attrs ')'  */
#line 322 "gen/gen.y"
      { ostringstream out;
        for ( auto x: abstract_classes )
          if (get<0>(x) == *(yyvsp[-3].Tstring))
            get<2>(x)->push_back(*(yyvsp[-5].Tstring));
        out << sf("class %s""_: public %s""_ { public:\n",
                  (yyvsp[-5].Tstring)->c_str(),(yyvsp[-3].Tstring)->c_str());
        for ( auto attr: *(yyvsp[-1].Tattrs) )
          out << sf("%s %s;\n",get<1>(*attr)->toString().c_str(),get<0>(*attr)->c_str());
        out << "Node* meta () const;\n";
        out << "bool operator== ( const " << *(yyvsp[-3].Tstring) << "_ &that ) const;\n};\n";
        out << *(yyvsp[-5].Tstring) << " mk" << *(yyvsp[-5].Tstring) << " ( ";
        sout << *(yyvsp[-5].Tstring) << " mk" << *(yyvsp[-5].Tstring) << " ( ";
        int i = 0;
        for ( auto attr: *(yyvsp[-1].Tattrs) ) {
          if (i > 0) { out << ", "; sout << ", "; }
	  auto tpn { get<1>(*attr)->toString(true) };
          out << tpn << " " << *get<0>(*attr);
          sout << tpn << " " << *get<0>(*attr);
          i++;
        }
        sout << sf(" ) {\n   %s o = new (GC) %s""_();\n",(yyvsp[-5].Tstring)->c_str(),(yyvsp[-5].Tstring)->c_str());
        out << " );\n";
        sout << "   o->line_number = line_number;\n";
        sout << "   o->position = position;\n";
        for ( auto attr: *(yyvsp[-1].Tattrs) )
          sout << sf("   o->%s = %s;\n",get<0>(*attr)->c_str(),get<0>(*attr)->c_str());
        sout << "   return o;\n};\n\n";
        out << sf("inline %s %s""_::to%s () const { return dynamic_cast<%s""_*>((%s)this); }\n\n",
                  (yyvsp[-5].Tstring)->c_str(),(yyvsp[-3].Tstring)->c_str(),(yyvsp[-5].Tstring)->c_str(),(yyvsp[-5].Tstring)->c_str(),(yyvsp[-3].Tstring)->c_str());
        sub_classes.push_back(tuple<string,string,vector<tuple<string*,gtype*>*>*>
                              (*(yyvsp[-5].Tstring),*(yyvsp[-3].Tstring),(yyvsp[-1].Tattrs)));
        (yyval.Tstring) = new string(out.str());
      }
#line 1479 "gen.cc"
    break;

  case 7: /* cdef: class_token ID '(' attrs ')'  */
#line 356 "gen/gen.y"
      { auto gint = new gtype(); gint->name = new string("int");
        gint->params = nullptr; gint->isRef = false;
        (yyvsp[-1].Tattrs)->push_back(new tuple<string*,gtype*>(new string("line_number"),gint));
        (yyvsp[-1].Tattrs)->push_back(new tuple<string*,gtype*>(new string("position"),gint));
        abstract_classes.push_back(tuple<string,vector<tuple<string*,gtype*>*>*,
                           vector<string>*>(*(yyvsp[-3].Tstring),(yyvsp[-1].Tattrs),new vector<string>));
        (yyval.Tstring) = new string("");
      }
#line 1492 "gen.cc"
    break;

  case 8: /* attrs: %empty  */
#line 366 "gen/gen.y"
            { (yyval.Tattrs) = new vector<tuple<string*,gtype*>*>(); }
#line 1498 "gen.cc"
    break;

  case 9: /* attrs: atrs  */
#line 367 "gen/gen.y"
            { (yyval.Tattrs) = (yyvsp[0].Tattrs); }
#line 1504 "gen.cc"
    break;

  case 10: /* atrs: tp ID  */
#line 370 "gen/gen.y"
                     { (yyval.Tattrs) = elem(new tuple<string*,gtype*>((yyvsp[0].Tstring),(yyvsp[-1].Ttp))); }
#line 1510 "gen.cc"
    break;

  case 11: /* atrs: atrs ',' tp ID  */
#line 371 "gen/gen.y"
                     { (yyval.Tattrs) = (yyvsp[-3].Tattrs); (yyval.Tattrs)->push_back(new tuple<string*,gtype*>((yyvsp[0].Tstring),(yyvsp[-1].Ttp))); }
#line 1516 "gen.cc"
    break;

  case 12: /* args: tp  */
#line 374 "gen/gen.y"
                  { (yyval.Targs) = elem((yyvsp[0].Ttp)); }
#line 1522 "gen.cc"
    break;

  case 13: /* args: args ',' tp  */
#line 375 "gen/gen.y"
                  { (yyval.Targs) = (yyvsp[-2].Targs); (yyval.Targs)->push_back((yyvsp[0].Ttp)); }
#line 1528 "gen.cc"
    break;

  case 14: /* tp: ID  */
#line 378 "gen/gen.y"
                    { (yyval.Ttp) = new gtype(); (yyval.Ttp)->name = (yyvsp[0].Tstring); (yyval.Ttp)->params = nullptr; (yyval.Ttp)->isRef = false; }
#line 1534 "gen.cc"
    break;

  case 15: /* tp: ID '<' args '>'  */
#line 379 "gen/gen.y"
                    { (yyval.Ttp) = new gtype(); (yyval.Ttp)->name = (yyvsp[-3].Tstring); (yyval.Ttp)->params = (yyvsp[-1].Targs); (yyval.Ttp)->isRef = false; }
#line 1540 "gen.cc"
    break;

  case 16: /* tp: tp '*'  */
#line 380 "gen/gen.y"
                    { (yyval.Ttp) = (yyvsp[-1].Ttp); (yyval.Ttp)->isRef = true; }
#line 1546 "gen.cc"
    break;


#line 1550 "gen.cc"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 383 "gen/gen.y"


int yylex () {
  int c = getchar();
  while (c == ' ' || c == '\t' || c == '\n')
    c = getchar();
  if (c == '/') {
    int c2 = getchar();
    if (c2 == '*') {
      while (c != '*' || c2 !='/') {
        c = c2;
        c2 = getchar();
      }
      return yylex();
    } else ungetc(c2,stdin);
  }
  if (isalpha(c)) {
    string s;
    do {
      s += c;
      c = getchar();
    } while (isalnum(c) || c == '_');
    ungetc(c,stdin);
    if (s == "class")
      return class_token;
    yylval.Tstring = new string(s);
    return ID;
  }
  else if (c == EOF)
    return YYEOF;
  else
    return c;
}

int main ( int argc, char* argv[] ) {
  sout.open(argv[1]);
  hout.open(argv[2]);
  include_file = argv[3];
  yyparse();
  sout.close();
  hout.close();
  return 0;
}
