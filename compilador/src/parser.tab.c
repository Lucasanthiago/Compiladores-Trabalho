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
#line 11 "src/parser.y"

#include "parser.h"
#include "diagnostico.h"
#include "scanner.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Token current_token;
static Token previous_token;
static int has_previous;
static AstNode *parse_tree;

static int yylex(void);
static void yyerror(const char *message);

#line 89 "src/parser.tab.c"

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

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ELSE = 3,                       /* "else"  */
  YYSYMBOL_IF = 4,                         /* "if"  */
  YYSYMBOL_INT = 5,                        /* "int"  */
  YYSYMBOL_RETURN = 6,                     /* "return"  */
  YYSYMBOL_VOID = 7,                       /* "void"  */
  YYSYMBOL_WHILE = 8,                      /* "while"  */
  YYSYMBOL_LE = 9,                         /* "<="  */
  YYSYMBOL_GE = 10,                        /* ">="  */
  YYSYMBOL_EQ = 11,                        /* "=="  */
  YYSYMBOL_NE = 12,                        /* "!="  */
  YYSYMBOL_PLUS = 13,                      /* "+"  */
  YYSYMBOL_MINUS = 14,                     /* "-"  */
  YYSYMBOL_TIMES = 15,                     /* "*"  */
  YYSYMBOL_OVER = 16,                      /* "/"  */
  YYSYMBOL_LT = 17,                        /* "<"  */
  YYSYMBOL_GT = 18,                        /* ">"  */
  YYSYMBOL_ASSIGN = 19,                    /* "="  */
  YYSYMBOL_SEMI = 20,                      /* ";"  */
  YYSYMBOL_COMMA = 21,                     /* ","  */
  YYSYMBOL_LPAREN = 22,                    /* "("  */
  YYSYMBOL_RPAREN = 23,                    /* ")"  */
  YYSYMBOL_LBRACKET = 24,                  /* "["  */
  YYSYMBOL_RBRACKET = 25,                  /* "]"  */
  YYSYMBOL_LBRACE = 26,                    /* "{"  */
  YYSYMBOL_RBRACE = 27,                    /* "}"  */
  YYSYMBOL_ID = 28,                        /* "identificador"  */
  YYSYMBOL_NUM = 29,                       /* "número"  */
  YYSYMBOL_IF_WITHOUT_ELSE = 30,           /* IF_WITHOUT_ELSE  */
  YYSYMBOL_YYACCEPT = 31,                  /* $accept  */
  YYSYMBOL_program = 32,                   /* program  */
  YYSYMBOL_declaration_list = 33,          /* declaration_list  */
  YYSYMBOL_declaration = 34,               /* declaration  */
  YYSYMBOL_var_declaration = 35,           /* var_declaration  */
  YYSYMBOL_type_specifier = 36,            /* type_specifier  */
  YYSYMBOL_fun_declaration = 37,           /* fun_declaration  */
  YYSYMBOL_params = 38,                    /* params  */
  YYSYMBOL_param_list = 39,                /* param_list  */
  YYSYMBOL_param = 40,                     /* param  */
  YYSYMBOL_compound_stmt = 41,             /* compound_stmt  */
  YYSYMBOL_local_declarations = 42,        /* local_declarations  */
  YYSYMBOL_statement_list = 43,            /* statement_list  */
  YYSYMBOL_statement = 44,                 /* statement  */
  YYSYMBOL_expression_stmt = 45,           /* expression_stmt  */
  YYSYMBOL_selection_stmt = 46,            /* selection_stmt  */
  YYSYMBOL_iteration_stmt = 47,            /* iteration_stmt  */
  YYSYMBOL_return_stmt = 48,               /* return_stmt  */
  YYSYMBOL_expression = 49,                /* expression  */
  YYSYMBOL_var = 50,                       /* var  */
  YYSYMBOL_simple_expression = 51,         /* simple_expression  */
  YYSYMBOL_relop = 52,                     /* relop  */
  YYSYMBOL_additive_expression = 53,       /* additive_expression  */
  YYSYMBOL_addop = 54,                     /* addop  */
  YYSYMBOL_term = 55,                      /* term  */
  YYSYMBOL_mulop = 56,                     /* mulop  */
  YYSYMBOL_factor = 57,                    /* factor  */
  YYSYMBOL_call = 58,                      /* call  */
  YYSYMBOL_args = 59,                      /* args  */
  YYSYMBOL_arg_list = 60                   /* arg_list  */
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

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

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
# define YYCOPY_NEEDED 1
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  9
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   98

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  31
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  30
/* YYNRULES -- Number of rules.  */
#define YYNRULES  63
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  102

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   285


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
      25,    26,    27,    28,    29,    30
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    66,    66,    70,    71,    76,    77,    81,    83,    88,
      89,    93,    98,    99,   103,   104,   109,   110,   115,   120,
     121,   126,   127,   132,   133,   134,   135,   136,   140,   141,
     145,   147,   152,   157,   158,   163,   164,   168,   169,   174,
     176,   180,   181,   182,   183,   184,   185,   189,   191,   195,
     196,   200,   202,   206,   207,   211,   213,   214,   215,   219,
     223,   224,   228,   229
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  static const char *const yy_sname[] =
  {
  "end of file", "error", "invalid token", "else", "if", "int", "return",
  "void", "while", "<=", ">=", "==", "!=", "+", "-", "*", "/", "<", ">",
  "=", ";", ",", "(", ")", "[", "]", "{", "}", "identificador", "número",
  "IF_WITHOUT_ELSE", "$accept", "program", "declaration_list",
  "declaration", "var_declaration", "type_specifier", "fun_declaration",
  "params", "param_list", "param", "compound_stmt", "local_declarations",
  "statement_list", "statement", "expression_stmt", "selection_stmt",
  "iteration_stmt", "return_stmt", "expression", "var",
  "simple_expression", "relop", "additive_expression", "addop", "term",
  "mulop", "factor", "call", "args", "arg_list", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-92)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-14)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
       0,   -92,   -92,     6,     0,   -92,   -92,    -7,   -92,   -92,
     -92,    18,   -92,    25,    -5,     8,    21,    47,    43,   -92,
      46,    48,    49,     0,    53,    52,   -92,   -92,   -92,   -92,
     -92,     0,   -92,    50,     7,    30,    54,   -12,    57,   -92,
     -10,   -92,    41,   -92,   -92,   -92,   -92,   -92,   -92,   -92,
      60,    62,   -92,    34,    51,   -92,   -92,   -10,   -92,    63,
     -10,    59,   -10,   -10,   -92,   -10,   -92,   -92,   -92,   -92,
     -92,   -92,   -92,   -92,   -10,   -10,   -92,   -92,   -10,    61,
     -92,    64,   -92,   -92,    65,    68,    66,   -92,   -92,    55,
      51,   -92,    33,    33,   -92,   -10,   -92,    71,   -92,   -92,
      33,   -92
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     9,    10,     0,     2,     3,     5,     0,     6,     1,
       4,     0,     7,     0,     0,    10,     0,     0,    12,    14,
       0,    16,     0,     0,     0,     0,    19,    11,    15,     8,
      17,    21,    20,     0,     0,     0,     0,     0,     0,    29,
       0,    18,    37,    58,    24,    22,    23,    25,    26,    27,
       0,    56,    36,    40,    48,    52,    57,     0,    33,     0,
       0,     0,    60,     0,    28,     0,    41,    44,    45,    46,
      49,    50,    42,    43,     0,     0,    53,    54,     0,     0,
      34,     0,    55,    62,     0,    61,     0,    35,    56,    39,
      47,    51,     0,     0,    59,     0,    38,    30,    32,    63,
       0,    31
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -92,   -92,   -92,    81,    67,    -9,   -92,   -92,   -92,    69,
      72,   -92,   -92,   -91,   -92,   -92,   -92,   -92,   -37,   -18,
     -92,   -92,    12,   -92,    15,   -92,    17,   -92,   -92,   -92
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     3,     4,     5,     6,     7,     8,    17,    18,    19,
      44,    31,    34,    45,    46,    47,    48,    49,    50,    51,
      52,    74,    53,    75,    54,    78,    55,    56,    84,    85
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      59,    97,    98,    61,    16,     1,     9,     2,    58,   101,
      40,    36,    40,    37,    16,    38,    42,    43,    42,    43,
      79,    11,    33,    81,    20,    83,    86,    39,    87,    40,
       1,   -13,    15,    26,    41,    42,    43,    36,    12,    37,
      13,    38,    14,    66,    67,    68,    69,    70,    71,    21,
      12,    72,    73,    39,    14,    40,    88,    88,    99,    26,
      88,    42,    43,    62,    23,    63,    76,    77,    70,    71,
      22,    24,    25,    29,   100,    26,    57,    30,    35,    60,
      64,    65,    82,    80,    92,    10,    89,    93,    94,    95,
      90,    96,    28,     0,    27,    91,     0,     0,    32
};

static const yytype_int8 yycheck[] =
{
      37,    92,    93,    40,    13,     5,     0,     7,    20,   100,
      22,     4,    22,     6,    23,     8,    28,    29,    28,    29,
      57,    28,    31,    60,    29,    62,    63,    20,    65,    22,
       5,    23,     7,    26,    27,    28,    29,     4,    20,     6,
      22,     8,    24,     9,    10,    11,    12,    13,    14,    28,
      20,    17,    18,    20,    24,    22,    74,    75,    95,    26,
      78,    28,    29,    22,    21,    24,    15,    16,    13,    14,
      23,    25,    24,    20,     3,    26,    22,    25,    28,    22,
      20,    19,    23,    20,    23,     4,    74,    23,    23,    21,
      75,    25,    23,    -1,    22,    78,    -1,    -1,    31
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     5,     7,    32,    33,    34,    35,    36,    37,     0,
      34,    28,    20,    22,    24,     7,    36,    38,    39,    40,
      29,    28,    23,    21,    25,    24,    26,    41,    40,    20,
      25,    42,    35,    36,    43,    28,     4,     6,     8,    20,
      22,    27,    28,    29,    41,    44,    45,    46,    47,    48,
      49,    50,    51,    53,    55,    57,    58,    22,    20,    49,
      22,    49,    22,    24,    20,    19,     9,    10,    11,    12,
      13,    14,    17,    18,    52,    54,    15,    16,    56,    49,
      20,    49,    23,    49,    59,    60,    49,    49,    50,    53,
      55,    57,    23,    23,    23,    21,    25,    44,    44,    49,
       3,    44
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    31,    32,    33,    33,    34,    34,    35,    35,    36,
      36,    37,    38,    38,    39,    39,    40,    40,    41,    42,
      42,    43,    43,    44,    44,    44,    44,    44,    45,    45,
      46,    46,    47,    48,    48,    49,    49,    50,    50,    51,
      51,    52,    52,    52,    52,    52,    52,    53,    53,    54,
      54,    55,    55,    56,    56,    57,    57,    57,    57,    58,
      59,    59,    60,    60
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     3,     6,     1,
       1,     6,     1,     1,     1,     3,     2,     4,     4,     0,
       2,     0,     2,     1,     1,     1,     1,     1,     2,     1,
       5,     7,     5,     2,     3,     3,     1,     1,     4,     3,
       1,     1,     1,     1,     1,     1,     1,     3,     1,     1,
       1,     3,     1,     1,     1,     3,     1,     1,     1,     4,
       0,     1,     1,     3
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
        YY_LAC_DISCARD ("YYBACKUP");                              \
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

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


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


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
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


/* Given a state stack such that *YYBOTTOM is its bottom, such that
   *YYTOP is either its top or is YYTOP_EMPTY to indicate an empty
   stack, and such that *YYCAPACITY is the maximum number of elements it
   can hold without a reallocation, make sure there is enough room to
   store YYADD more elements.  If not, allocate a new stack using
   YYSTACK_ALLOC, copy the existing elements, and adjust *YYBOTTOM,
   *YYTOP, and *YYCAPACITY to reflect the new capacity and memory
   location.  If *YYBOTTOM != YYBOTTOM_NO_FREE, then free the old stack
   using YYSTACK_FREE.  Return 0 if successful or if no reallocation is
   required.  Return YYENOMEM if memory is exhausted.  */
static int
yy_lac_stack_realloc (YYPTRDIFF_T *yycapacity, YYPTRDIFF_T yyadd,
#if YYDEBUG
                      char const *yydebug_prefix,
                      char const *yydebug_suffix,
#endif
                      yy_state_t **yybottom,
                      yy_state_t *yybottom_no_free,
                      yy_state_t **yytop, yy_state_t *yytop_empty)
{
  YYPTRDIFF_T yysize_old =
    *yytop == yytop_empty ? 0 : *yytop - *yybottom + 1;
  YYPTRDIFF_T yysize_new = yysize_old + yyadd;
  if (*yycapacity < yysize_new)
    {
      YYPTRDIFF_T yyalloc = 2 * yysize_new;
      yy_state_t *yybottom_new;
      /* Use YYMAXDEPTH for maximum stack size given that the stack
         should never need to grow larger than the main state stack
         needs to grow without LAC.  */
      if (YYMAXDEPTH < yysize_new)
        {
          YYDPRINTF ((stderr, "%smax size exceeded%s", yydebug_prefix,
                      yydebug_suffix));
          return YYENOMEM;
        }
      if (YYMAXDEPTH < yyalloc)
        yyalloc = YYMAXDEPTH;
      yybottom_new =
        YY_CAST (yy_state_t *,
                 YYSTACK_ALLOC (YY_CAST (YYSIZE_T,
                                         yyalloc * YYSIZEOF (*yybottom_new))));
      if (!yybottom_new)
        {
          YYDPRINTF ((stderr, "%srealloc failed%s", yydebug_prefix,
                      yydebug_suffix));
          return YYENOMEM;
        }
      if (*yytop != yytop_empty)
        {
          YYCOPY (yybottom_new, *yybottom, yysize_old);
          *yytop = yybottom_new + (yysize_old - 1);
        }
      if (*yybottom != yybottom_no_free)
        YYSTACK_FREE (*yybottom);
      *yybottom = yybottom_new;
      *yycapacity = yyalloc;
    }
  return 0;
}

/* Establish the initial context for the current lookahead if no initial
   context is currently established.

   We define a context as a snapshot of the parser stacks.  We define
   the initial context for a lookahead as the context in which the
   parser initially examines that lookahead in order to select a
   syntactic action.  Thus, if the lookahead eventually proves
   syntactically unacceptable (possibly in a later context reached via a
   series of reductions), the initial context can be used to determine
   the exact set of tokens that would be syntactically acceptable in the
   lookahead's place.  Moreover, it is the context after which any
   further semantic actions would be erroneous because they would be
   determined by a syntactically unacceptable token.

   YY_LAC_ESTABLISH should be invoked when a reduction is about to be
   performed in an inconsistent state (which, for the purposes of LAC,
   includes consistent states that don't know they're consistent because
   their default reductions have been disabled).  Iff there is a
   lookahead token, it should also be invoked before reporting a syntax
   error.  This latter case is for the sake of the debugging output.

   For parse.lac=full, the implementation of YY_LAC_ESTABLISH is as
   follows.  If no initial context is currently established for the
   current lookahead, then check if that lookahead can eventually be
   shifted if syntactic actions continue from the current context.
   Report a syntax error if it cannot.  */
#define YY_LAC_ESTABLISH                                                \
do {                                                                    \
  if (!yy_lac_established)                                              \
    {                                                                   \
      YYDPRINTF ((stderr,                                               \
                  "LAC: initial context established for %s\n",          \
                  yysymbol_name (yytoken)));                            \
      yy_lac_established = 1;                                           \
      switch (yy_lac (yyesa, &yyes, &yyes_capacity, yyssp, yytoken))    \
        {                                                               \
        case YYENOMEM:                                                  \
          YYNOMEM;                                                      \
        case 1:                                                         \
          goto yyerrlab;                                                \
        }                                                               \
    }                                                                   \
} while (0)

/* Discard any previous initial lookahead context because of Event,
   which may be a lookahead change or an invalidation of the currently
   established initial context for the current lookahead.

   The most common example of a lookahead change is a shift.  An example
   of both cases is syntax error recovery.  That is, a syntax error
   occurs when the lookahead is syntactically erroneous for the
   currently established initial context, so error recovery manipulates
   the parser stacks to try to find a new initial context in which the
   current lookahead is syntactically acceptable.  If it fails to find
   such a context, it discards the lookahead.  */
#if YYDEBUG
# define YY_LAC_DISCARD(Event)                                           \
do {                                                                     \
  if (yy_lac_established)                                                \
    {                                                                    \
      YYDPRINTF ((stderr, "LAC: initial context discarded due to "       \
                  Event "\n"));                                          \
      yy_lac_established = 0;                                            \
    }                                                                    \
} while (0)
#else
# define YY_LAC_DISCARD(Event) yy_lac_established = 0
#endif

/* Given the stack whose top is *YYSSP, return 0 iff YYTOKEN can
   eventually (after perhaps some reductions) be shifted, return 1 if
   not, or return YYENOMEM if memory is exhausted.  As preconditions and
   postconditions: *YYES_CAPACITY is the allocated size of the array to
   which *YYES points, and either *YYES = YYESA or *YYES points to an
   array allocated with YYSTACK_ALLOC.  yy_lac may overwrite the
   contents of either array, alter *YYES and *YYES_CAPACITY, and free
   any old *YYES other than YYESA.  */
static int
yy_lac (yy_state_t *yyesa, yy_state_t **yyes,
        YYPTRDIFF_T *yyes_capacity, yy_state_t *yyssp, yysymbol_kind_t yytoken)
{
  yy_state_t *yyes_prev = yyssp;
  yy_state_t *yyesp = yyes_prev;
  /* Reduce until we encounter a shift and thereby accept the token.  */
  YYDPRINTF ((stderr, "LAC: checking lookahead %s:", yysymbol_name (yytoken)));
  if (yytoken == YYSYMBOL_YYUNDEF)
    {
      YYDPRINTF ((stderr, " Always Err\n"));
      return 1;
    }
  while (1)
    {
      int yyrule = yypact[+*yyesp];
      if (yypact_value_is_default (yyrule)
          || (yyrule += yytoken) < 0 || YYLAST < yyrule
          || yycheck[yyrule] != yytoken)
        {
          /* Use the default action.  */
          yyrule = yydefact[+*yyesp];
          if (yyrule == 0)
            {
              YYDPRINTF ((stderr, " Err\n"));
              return 1;
            }
        }
      else
        {
          /* Use the action from yytable.  */
          yyrule = yytable[yyrule];
          if (yytable_value_is_error (yyrule))
            {
              YYDPRINTF ((stderr, " Err\n"));
              return 1;
            }
          if (0 < yyrule)
            {
              YYDPRINTF ((stderr, " S%d\n", yyrule));
              return 0;
            }
          yyrule = -yyrule;
        }
      /* By now we know we have to simulate a reduce.  */
      YYDPRINTF ((stderr, " R%d", yyrule - 1));
      {
        /* Pop the corresponding number of values from the stack.  */
        YYPTRDIFF_T yylen = yyr2[yyrule];
        /* First pop from the LAC stack as many tokens as possible.  */
        if (yyesp != yyes_prev)
          {
            YYPTRDIFF_T yysize = yyesp - *yyes + 1;
            if (yylen < yysize)
              {
                yyesp -= yylen;
                yylen = 0;
              }
            else
              {
                yyesp = yyes_prev;
                yylen -= yysize;
              }
          }
        /* Only afterwards look at the main stack.  */
        if (yylen)
          yyesp = yyes_prev -= yylen;
      }
      /* Push the resulting state of the reduction.  */
      {
        yy_state_fast_t yystate;
        {
          const int yylhs = yyr1[yyrule] - YYNTOKENS;
          const int yyi = yypgoto[yylhs] + *yyesp;
          yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyesp
                     ? yytable[yyi]
                     : yydefgoto[yylhs]);
        }
        if (yyesp == yyes_prev)
          {
            yyesp = *yyes;
            YY_IGNORE_USELESS_CAST_BEGIN
            *yyesp = YY_CAST (yy_state_t, yystate);
            YY_IGNORE_USELESS_CAST_END
          }
        else
          {
            if (yy_lac_stack_realloc (yyes_capacity, 1,
#if YYDEBUG
                                      " (", ")",
#endif
                                      yyes, yyesa, &yyesp, yyes_prev))
              {
                YYDPRINTF ((stderr, "\n"));
                return YYENOMEM;
              }
            YY_IGNORE_USELESS_CAST_BEGIN
            *++yyesp = YY_CAST (yy_state_t, yystate);
            YY_IGNORE_USELESS_CAST_END
          }
        YYDPRINTF ((stderr, " G%d", yystate));
      }
    }
}

/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yy_state_t *yyesa;
  yy_state_t **yyes;
  YYPTRDIFF_T *yyes_capacity;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;

  int yyx;
  for (yyx = 0; yyx < YYNTOKENS; ++yyx)
    {
      yysymbol_kind_t yysym = YY_CAST (yysymbol_kind_t, yyx);
      if (yysym != YYSYMBOL_YYerror && yysym != YYSYMBOL_YYUNDEF)
        switch (yy_lac (yyctx->yyesa, yyctx->yyes, yyctx->yyes_capacity, yyctx->yyssp, yysym))
          {
          case YYENOMEM:
            return YYENOMEM;
          case 1:
            continue;
          default:
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = yysym;
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




/* The kind of the lookahead of this context.  */
static yysymbol_kind_t
yypcontext_token (const yypcontext_t *yyctx) YY_ATTRIBUTE_UNUSED;

static yysymbol_kind_t
yypcontext_token (const yypcontext_t *yyctx)
{
  return yyctx->yytoken;
}

/* The location of the lookahead of this context.  */
static YYLTYPE *
yypcontext_location (const yypcontext_t *yyctx) YY_ATTRIBUTE_UNUSED;

static YYLTYPE *
yypcontext_location (const yypcontext_t *yyctx)
{
  return yyctx->yylloc;
}

/* User defined function to report a syntax error.  */
static int
yyreport_syntax_error (const yypcontext_t *yyctx);

/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_ELSE: /* "else"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1324 "src/parser.tab.c"
        break;

    case YYSYMBOL_IF: /* "if"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1330 "src/parser.tab.c"
        break;

    case YYSYMBOL_INT: /* "int"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1336 "src/parser.tab.c"
        break;

    case YYSYMBOL_RETURN: /* "return"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1342 "src/parser.tab.c"
        break;

    case YYSYMBOL_VOID: /* "void"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1348 "src/parser.tab.c"
        break;

    case YYSYMBOL_WHILE: /* "while"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1354 "src/parser.tab.c"
        break;

    case YYSYMBOL_LE: /* "<="  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1360 "src/parser.tab.c"
        break;

    case YYSYMBOL_GE: /* ">="  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1366 "src/parser.tab.c"
        break;

    case YYSYMBOL_EQ: /* "=="  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1372 "src/parser.tab.c"
        break;

    case YYSYMBOL_NE: /* "!="  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1378 "src/parser.tab.c"
        break;

    case YYSYMBOL_PLUS: /* "+"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1384 "src/parser.tab.c"
        break;

    case YYSYMBOL_MINUS: /* "-"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1390 "src/parser.tab.c"
        break;

    case YYSYMBOL_TIMES: /* "*"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1396 "src/parser.tab.c"
        break;

    case YYSYMBOL_OVER: /* "/"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1402 "src/parser.tab.c"
        break;

    case YYSYMBOL_LT: /* "<"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1408 "src/parser.tab.c"
        break;

    case YYSYMBOL_GT: /* ">"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1414 "src/parser.tab.c"
        break;

    case YYSYMBOL_ASSIGN: /* "="  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1420 "src/parser.tab.c"
        break;

    case YYSYMBOL_SEMI: /* ";"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1426 "src/parser.tab.c"
        break;

    case YYSYMBOL_COMMA: /* ","  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1432 "src/parser.tab.c"
        break;

    case YYSYMBOL_LPAREN: /* "("  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1438 "src/parser.tab.c"
        break;

    case YYSYMBOL_RPAREN: /* ")"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1444 "src/parser.tab.c"
        break;

    case YYSYMBOL_LBRACKET: /* "["  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1450 "src/parser.tab.c"
        break;

    case YYSYMBOL_RBRACKET: /* "]"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1456 "src/parser.tab.c"
        break;

    case YYSYMBOL_LBRACE: /* "{"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1462 "src/parser.tab.c"
        break;

    case YYSYMBOL_RBRACE: /* "}"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1468 "src/parser.tab.c"
        break;

    case YYSYMBOL_ID: /* "identificador"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1474 "src/parser.tab.c"
        break;

    case YYSYMBOL_NUM: /* "número"  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1480 "src/parser.tab.c"
        break;

    case YYSYMBOL_program: /* program  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1486 "src/parser.tab.c"
        break;

    case YYSYMBOL_declaration_list: /* declaration_list  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1492 "src/parser.tab.c"
        break;

    case YYSYMBOL_declaration: /* declaration  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1498 "src/parser.tab.c"
        break;

    case YYSYMBOL_var_declaration: /* var_declaration  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1504 "src/parser.tab.c"
        break;

    case YYSYMBOL_type_specifier: /* type_specifier  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1510 "src/parser.tab.c"
        break;

    case YYSYMBOL_fun_declaration: /* fun_declaration  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1516 "src/parser.tab.c"
        break;

    case YYSYMBOL_params: /* params  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1522 "src/parser.tab.c"
        break;

    case YYSYMBOL_param_list: /* param_list  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1528 "src/parser.tab.c"
        break;

    case YYSYMBOL_param: /* param  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1534 "src/parser.tab.c"
        break;

    case YYSYMBOL_compound_stmt: /* compound_stmt  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1540 "src/parser.tab.c"
        break;

    case YYSYMBOL_local_declarations: /* local_declarations  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1546 "src/parser.tab.c"
        break;

    case YYSYMBOL_statement_list: /* statement_list  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1552 "src/parser.tab.c"
        break;

    case YYSYMBOL_statement: /* statement  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1558 "src/parser.tab.c"
        break;

    case YYSYMBOL_expression_stmt: /* expression_stmt  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1564 "src/parser.tab.c"
        break;

    case YYSYMBOL_selection_stmt: /* selection_stmt  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1570 "src/parser.tab.c"
        break;

    case YYSYMBOL_iteration_stmt: /* iteration_stmt  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1576 "src/parser.tab.c"
        break;

    case YYSYMBOL_return_stmt: /* return_stmt  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1582 "src/parser.tab.c"
        break;

    case YYSYMBOL_expression: /* expression  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1588 "src/parser.tab.c"
        break;

    case YYSYMBOL_var: /* var  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1594 "src/parser.tab.c"
        break;

    case YYSYMBOL_simple_expression: /* simple_expression  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1600 "src/parser.tab.c"
        break;

    case YYSYMBOL_relop: /* relop  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1606 "src/parser.tab.c"
        break;

    case YYSYMBOL_additive_expression: /* additive_expression  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1612 "src/parser.tab.c"
        break;

    case YYSYMBOL_addop: /* addop  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1618 "src/parser.tab.c"
        break;

    case YYSYMBOL_term: /* term  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1624 "src/parser.tab.c"
        break;

    case YYSYMBOL_mulop: /* mulop  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1630 "src/parser.tab.c"
        break;

    case YYSYMBOL_factor: /* factor  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1636 "src/parser.tab.c"
        break;

    case YYSYMBOL_call: /* call  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1642 "src/parser.tab.c"
        break;

    case YYSYMBOL_args: /* args  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1648 "src/parser.tab.c"
        break;

    case YYSYMBOL_arg_list: /* arg_list  */
#line 56 "src/parser.y"
            { ast_free(((*yyvaluep).node)); }
#line 1654 "src/parser.tab.c"
        break;

      default:
        break;
    }
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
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

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

    yy_state_t yyesa[20];
    yy_state_t *yyes = yyesa;
    YYPTRDIFF_T yyes_capacity = 20 < YYMAXDEPTH ? 20 : YYMAXDEPTH;

  /* Whether LAC context is established.  A Boolean.  */
  int yy_lac_established = 0;
  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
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
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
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
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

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
      yyerror_range[1] = yylloc;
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
    {
      YY_LAC_ESTABLISH;
      goto yydefault;
    }
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      YY_LAC_ESTABLISH;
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
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  YY_LAC_DISCARD ("shift");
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

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  {
    int yychar_backup = yychar;
    switch (yyn)
      {
  case 2: /* program: declaration_list  */
#line 66 "src/parser.y"
                     { parse_tree = ast_new("program", 1, (yyvsp[0].node)); (yyval.node) = NULL; }
#line 1962 "src/parser.tab.c"
    break;

  case 3: /* declaration_list: declaration  */
#line 70 "src/parser.y"
                { (yyval.node) = ast_new("declaration_list", 1, (yyvsp[0].node)); }
#line 1968 "src/parser.tab.c"
    break;

  case 4: /* declaration_list: declaration_list declaration  */
#line 72 "src/parser.y"
      { (yyval.node) = ast_new("declaration_list", 2, (yyvsp[-1].node), (yyvsp[0].node)); }
#line 1974 "src/parser.tab.c"
    break;

  case 5: /* declaration: var_declaration  */
#line 76 "src/parser.y"
                    { (yyval.node) = ast_new("declaration", 1, (yyvsp[0].node)); }
#line 1980 "src/parser.tab.c"
    break;

  case 6: /* declaration: fun_declaration  */
#line 77 "src/parser.y"
                    { (yyval.node) = ast_new("declaration", 1, (yyvsp[0].node)); }
#line 1986 "src/parser.tab.c"
    break;

  case 7: /* var_declaration: type_specifier "identificador" ";"  */
#line 82 "src/parser.y"
      { (yyval.node) = ast_new("var_declaration", 3, (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 1992 "src/parser.tab.c"
    break;

  case 8: /* var_declaration: type_specifier "identificador" "[" "número" "]" ";"  */
#line 84 "src/parser.y"
      { (yyval.node) = ast_new("var_declaration", 6, (yyvsp[-5].node), (yyvsp[-4].node), (yyvsp[-3].node), (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 1998 "src/parser.tab.c"
    break;

  case 9: /* type_specifier: "int"  */
#line 88 "src/parser.y"
        { (yyval.node) = ast_new("type_specifier", 1, (yyvsp[0].node)); }
#line 2004 "src/parser.tab.c"
    break;

  case 10: /* type_specifier: "void"  */
#line 89 "src/parser.y"
         { (yyval.node) = ast_new("type_specifier", 1, (yyvsp[0].node)); }
#line 2010 "src/parser.tab.c"
    break;

  case 11: /* fun_declaration: type_specifier "identificador" "(" params ")" compound_stmt  */
#line 94 "src/parser.y"
      { (yyval.node) = ast_new("fun_declaration", 6, (yyvsp[-5].node), (yyvsp[-4].node), (yyvsp[-3].node), (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2016 "src/parser.tab.c"
    break;

  case 12: /* params: param_list  */
#line 98 "src/parser.y"
               { (yyval.node) = ast_new("params", 1, (yyvsp[0].node)); }
#line 2022 "src/parser.tab.c"
    break;

  case 13: /* params: "void"  */
#line 99 "src/parser.y"
         { (yyval.node) = ast_new("params", 1, (yyvsp[0].node)); }
#line 2028 "src/parser.tab.c"
    break;

  case 14: /* param_list: param  */
#line 103 "src/parser.y"
          { (yyval.node) = ast_new("param_list", 1, (yyvsp[0].node)); }
#line 2034 "src/parser.tab.c"
    break;

  case 15: /* param_list: param_list "," param  */
#line 105 "src/parser.y"
      { (yyval.node) = ast_new("param_list", 3, (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2040 "src/parser.tab.c"
    break;

  case 16: /* param: type_specifier "identificador"  */
#line 109 "src/parser.y"
                      { (yyval.node) = ast_new("param", 2, (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2046 "src/parser.tab.c"
    break;

  case 17: /* param: type_specifier "identificador" "[" "]"  */
#line 111 "src/parser.y"
      { (yyval.node) = ast_new("param", 4, (yyvsp[-3].node), (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2052 "src/parser.tab.c"
    break;

  case 18: /* compound_stmt: "{" local_declarations statement_list "}"  */
#line 116 "src/parser.y"
      { (yyval.node) = ast_new("compound_stmt", 4, (yyvsp[-3].node), (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2058 "src/parser.tab.c"
    break;

  case 19: /* local_declarations: %empty  */
#line 120 "src/parser.y"
           { (yyval.node) = ast_new("local_declarations", 1, ast_empty()); }
#line 2064 "src/parser.tab.c"
    break;

  case 20: /* local_declarations: local_declarations var_declaration  */
#line 122 "src/parser.y"
      { (yyval.node) = ast_new("local_declarations", 2, (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2070 "src/parser.tab.c"
    break;

  case 21: /* statement_list: %empty  */
#line 126 "src/parser.y"
           { (yyval.node) = ast_new("statement_list", 1, ast_empty()); }
#line 2076 "src/parser.tab.c"
    break;

  case 22: /* statement_list: statement_list statement  */
#line 128 "src/parser.y"
      { (yyval.node) = ast_new("statement_list", 2, (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2082 "src/parser.tab.c"
    break;

  case 23: /* statement: expression_stmt  */
#line 132 "src/parser.y"
                    { (yyval.node) = ast_new("statement", 1, (yyvsp[0].node)); }
#line 2088 "src/parser.tab.c"
    break;

  case 24: /* statement: compound_stmt  */
#line 133 "src/parser.y"
                  { (yyval.node) = ast_new("statement", 1, (yyvsp[0].node)); }
#line 2094 "src/parser.tab.c"
    break;

  case 25: /* statement: selection_stmt  */
#line 134 "src/parser.y"
                   { (yyval.node) = ast_new("statement", 1, (yyvsp[0].node)); }
#line 2100 "src/parser.tab.c"
    break;

  case 26: /* statement: iteration_stmt  */
#line 135 "src/parser.y"
                   { (yyval.node) = ast_new("statement", 1, (yyvsp[0].node)); }
#line 2106 "src/parser.tab.c"
    break;

  case 27: /* statement: return_stmt  */
#line 136 "src/parser.y"
                { (yyval.node) = ast_new("statement", 1, (yyvsp[0].node)); }
#line 2112 "src/parser.tab.c"
    break;

  case 28: /* expression_stmt: expression ";"  */
#line 140 "src/parser.y"
                    { (yyval.node) = ast_new("expression_stmt", 2, (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2118 "src/parser.tab.c"
    break;

  case 29: /* expression_stmt: ";"  */
#line 141 "src/parser.y"
         { (yyval.node) = ast_new("expression_stmt", 1, (yyvsp[0].node)); }
#line 2124 "src/parser.tab.c"
    break;

  case 30: /* selection_stmt: "if" "(" expression ")" statement  */
#line 146 "src/parser.y"
      { (yyval.node) = ast_new("selection_stmt", 5, (yyvsp[-4].node), (yyvsp[-3].node), (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2130 "src/parser.tab.c"
    break;

  case 31: /* selection_stmt: "if" "(" expression ")" statement "else" statement  */
#line 148 "src/parser.y"
      { (yyval.node) = ast_new("selection_stmt", 7, (yyvsp[-6].node), (yyvsp[-5].node), (yyvsp[-4].node), (yyvsp[-3].node), (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2136 "src/parser.tab.c"
    break;

  case 32: /* iteration_stmt: "while" "(" expression ")" statement  */
#line 153 "src/parser.y"
      { (yyval.node) = ast_new("iteration_stmt", 5, (yyvsp[-4].node), (yyvsp[-3].node), (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2142 "src/parser.tab.c"
    break;

  case 33: /* return_stmt: "return" ";"  */
#line 157 "src/parser.y"
                { (yyval.node) = ast_new("return_stmt", 2, (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2148 "src/parser.tab.c"
    break;

  case 34: /* return_stmt: "return" expression ";"  */
#line 159 "src/parser.y"
      { (yyval.node) = ast_new("return_stmt", 3, (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2154 "src/parser.tab.c"
    break;

  case 35: /* expression: var "=" expression  */
#line 163 "src/parser.y"
                          { (yyval.node) = ast_new("expression", 3, (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2160 "src/parser.tab.c"
    break;

  case 36: /* expression: simple_expression  */
#line 164 "src/parser.y"
                      { (yyval.node) = ast_new("expression", 1, (yyvsp[0].node)); }
#line 2166 "src/parser.tab.c"
    break;

  case 37: /* var: "identificador"  */
#line 168 "src/parser.y"
       { (yyval.node) = ast_new("var", 1, (yyvsp[0].node)); }
#line 2172 "src/parser.tab.c"
    break;

  case 38: /* var: "identificador" "[" expression "]"  */
#line 170 "src/parser.y"
      { (yyval.node) = ast_new("var", 4, (yyvsp[-3].node), (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2178 "src/parser.tab.c"
    break;

  case 39: /* simple_expression: additive_expression relop additive_expression  */
#line 175 "src/parser.y"
      { (yyval.node) = ast_new("simple_expression", 3, (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2184 "src/parser.tab.c"
    break;

  case 40: /* simple_expression: additive_expression  */
#line 176 "src/parser.y"
                        { (yyval.node) = ast_new("simple_expression", 1, (yyvsp[0].node)); }
#line 2190 "src/parser.tab.c"
    break;

  case 41: /* relop: "<="  */
#line 180 "src/parser.y"
       { (yyval.node) = ast_new("relop", 1, (yyvsp[0].node)); }
#line 2196 "src/parser.tab.c"
    break;

  case 42: /* relop: "<"  */
#line 181 "src/parser.y"
       { (yyval.node) = ast_new("relop", 1, (yyvsp[0].node)); }
#line 2202 "src/parser.tab.c"
    break;

  case 43: /* relop: ">"  */
#line 182 "src/parser.y"
       { (yyval.node) = ast_new("relop", 1, (yyvsp[0].node)); }
#line 2208 "src/parser.tab.c"
    break;

  case 44: /* relop: ">="  */
#line 183 "src/parser.y"
       { (yyval.node) = ast_new("relop", 1, (yyvsp[0].node)); }
#line 2214 "src/parser.tab.c"
    break;

  case 45: /* relop: "=="  */
#line 184 "src/parser.y"
       { (yyval.node) = ast_new("relop", 1, (yyvsp[0].node)); }
#line 2220 "src/parser.tab.c"
    break;

  case 46: /* relop: "!="  */
#line 185 "src/parser.y"
       { (yyval.node) = ast_new("relop", 1, (yyvsp[0].node)); }
#line 2226 "src/parser.tab.c"
    break;

  case 47: /* additive_expression: additive_expression addop term  */
#line 190 "src/parser.y"
      { (yyval.node) = ast_new("additive_expression", 3, (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2232 "src/parser.tab.c"
    break;

  case 48: /* additive_expression: term  */
#line 191 "src/parser.y"
         { (yyval.node) = ast_new("additive_expression", 1, (yyvsp[0].node)); }
#line 2238 "src/parser.tab.c"
    break;

  case 49: /* addop: "+"  */
#line 195 "src/parser.y"
         { (yyval.node) = ast_new("addop", 1, (yyvsp[0].node)); }
#line 2244 "src/parser.tab.c"
    break;

  case 50: /* addop: "-"  */
#line 196 "src/parser.y"
          { (yyval.node) = ast_new("addop", 1, (yyvsp[0].node)); }
#line 2250 "src/parser.tab.c"
    break;

  case 51: /* term: term mulop factor  */
#line 201 "src/parser.y"
      { (yyval.node) = ast_new("term", 3, (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2256 "src/parser.tab.c"
    break;

  case 52: /* term: factor  */
#line 202 "src/parser.y"
           { (yyval.node) = ast_new("term", 1, (yyvsp[0].node)); }
#line 2262 "src/parser.tab.c"
    break;

  case 53: /* mulop: "*"  */
#line 206 "src/parser.y"
          { (yyval.node) = ast_new("mulop", 1, (yyvsp[0].node)); }
#line 2268 "src/parser.tab.c"
    break;

  case 54: /* mulop: "/"  */
#line 207 "src/parser.y"
         { (yyval.node) = ast_new("mulop", 1, (yyvsp[0].node)); }
#line 2274 "src/parser.tab.c"
    break;

  case 55: /* factor: "(" expression ")"  */
#line 212 "src/parser.y"
      { (yyval.node) = ast_new("factor", 3, (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2280 "src/parser.tab.c"
    break;

  case 56: /* factor: var  */
#line 213 "src/parser.y"
        { (yyval.node) = ast_new("factor", 1, (yyvsp[0].node)); }
#line 2286 "src/parser.tab.c"
    break;

  case 57: /* factor: call  */
#line 214 "src/parser.y"
         { (yyval.node) = ast_new("factor", 1, (yyvsp[0].node)); }
#line 2292 "src/parser.tab.c"
    break;

  case 58: /* factor: "número"  */
#line 215 "src/parser.y"
        { (yyval.node) = ast_new("factor", 1, (yyvsp[0].node)); }
#line 2298 "src/parser.tab.c"
    break;

  case 59: /* call: "identificador" "(" args ")"  */
#line 219 "src/parser.y"
                          { (yyval.node) = ast_new("call", 4, (yyvsp[-3].node), (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2304 "src/parser.tab.c"
    break;

  case 60: /* args: %empty  */
#line 223 "src/parser.y"
           { (yyval.node) = ast_new("args", 1, ast_empty()); }
#line 2310 "src/parser.tab.c"
    break;

  case 61: /* args: arg_list  */
#line 224 "src/parser.y"
             { (yyval.node) = ast_new("args", 1, (yyvsp[0].node)); }
#line 2316 "src/parser.tab.c"
    break;

  case 62: /* arg_list: expression  */
#line 228 "src/parser.y"
               { (yyval.node) = ast_new("arg_list", 1, (yyvsp[0].node)); }
#line 2322 "src/parser.tab.c"
    break;

  case 63: /* arg_list: arg_list "," expression  */
#line 230 "src/parser.y"
      { (yyval.node) = ast_new("arg_list", 3, (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); }
#line 2328 "src/parser.tab.c"
    break;


#line 2332 "src/parser.tab.c"

        default: break;
      }
    if (yychar_backup != yychar)
      YY_LAC_DISCARD ("yychar change");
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
  *++yylsp = yyloc;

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
      {
        yypcontext_t yyctx
          = {yyssp, yyesa, &yyes, &yyes_capacity, yytoken, &yylloc};
        if (yychar != YYEMPTY)
          YY_LAC_ESTABLISH;
        if (yyreport_syntax_error (&yyctx) == 2)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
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
                      yytoken, &yylval, &yylloc);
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

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  /* If the stack popping above didn't lose the initial context for the
     current lookahead token, the shift below will for sure.  */
  YY_LAC_DISCARD ("error recovery");

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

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
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yyes != yyesa)
    YYSTACK_FREE (yyes);

  return yyresult;
}

#line 233 "src/parser.y"


static int yylex(void) {
    TokenKind kind;
    int token;

    if (current_token.lexeme) {
        previous_token = current_token;
        has_previous = 1;
    }
    for (;;) {
        kind = lexer_next_token(&current_token);

        yylloc.first_line = current_token.line;
        yylloc.last_line = current_token.line;
        yylloc.first_column = current_token.column;
        yylloc.last_column = current_token.column +
                             (current_token.length ? (int)current_token.length - 1 : 0);

        /* Erros lexicos ja foram reportados na passagem anterior. */
        if (kind == TOKEN_ERROR)
            continue;
        break;
    }

    switch (kind) {
    case TOKEN_EOF: return 0;
    case TOKEN_ELSE: token = ELSE; break;
    case TOKEN_IF: token = IF; break;
    case TOKEN_INT: token = INT; break;
    case TOKEN_RETURN: token = RETURN; break;
    case TOKEN_VOID: token = VOID; break;
    case TOKEN_WHILE: token = WHILE; break;
    case TOKEN_LE: token = LE; break;
    case TOKEN_GE: token = GE; break;
    case TOKEN_EQ: token = EQ; break;
    case TOKEN_NE: token = NE; break;
    case TOKEN_PLUS: token = PLUS; break;
    case TOKEN_MINUS: token = MINUS; break;
    case TOKEN_TIMES: token = TIMES; break;
    case TOKEN_OVER: token = OVER; break;
    case TOKEN_LT: token = LT; break;
    case TOKEN_GT: token = GT; break;
    case TOKEN_ASSIGN: token = ASSIGN; break;
    case TOKEN_SEMI: token = SEMI; break;
    case TOKEN_COMMA: token = COMMA; break;
    case TOKEN_LPAREN: token = LPAREN; break;
    case TOKEN_RPAREN: token = RPAREN; break;
    case TOKEN_LBRACKET: token = LBRACKET; break;
    case TOKEN_RBRACKET: token = RBRACKET; break;
    case TOKEN_LBRACE: token = LBRACE; break;
    case TOKEN_RBRACE: token = RBRACE; break;
    case TOKEN_ID: token = ID; break;
    case TOKEN_NUM: token = NUM; break;
    default: return YYUNDEF;
    }

    yylval.node = ast_token(token_kind_name(kind), current_token.lexeme,
                            current_token.length, current_token.line,
                            current_token.column);
    return token;
}

/* Nome de um simbolo terminal para as mensagens: 'x', identificador... */
static void descrever_simbolo(yysymbol_kind_t simbolo, char *buffer,
                              size_t tamanho) {
    const char *nome;
    size_t n;

    switch (simbolo) {
    case YYSYMBOL_YYEOF: snprintf(buffer, tamanho, "fim do arquivo"); return;
    case YYSYMBOL_ID: snprintf(buffer, tamanho, "identificador"); return;
    case YYSYMBOL_NUM: snprintf(buffer, tamanho, "número"); return;
    default: break;
    }
    nome = yysymbol_name(simbolo);
    n = strlen(nome);
    if (n >= 2 && nome[0] == '"' && nome[n - 1] == '"')
        snprintf(buffer, tamanho, "'%.*s'", (int)(n - 2), nome + 1);
    else
        snprintf(buffer, tamanho, "'%s'", nome);
}

/* Descricao do token encontrado, com o lexema quando ajuda. */
static void descrever_encontrado(yysymbol_kind_t simbolo, char *buffer,
                                 size_t tamanho) {
    if (simbolo == YYSYMBOL_ID)
        snprintf(buffer, tamanho, "o identificador '%.*s'",
                 (int)current_token.length, current_token.lexeme);
    else if (simbolo == YYSYMBOL_NUM)
        snprintf(buffer, tamanho, "o número %.*s",
                 (int)current_token.length, current_token.lexeme);
    else if (simbolo == YYSYMBOL_YYEOF)
        snprintf(buffer, tamanho, "o fim do arquivo");
    else {
        char nome[64];
        descrever_simbolo(simbolo, nome, sizeof(nome));
        snprintf(buffer, tamanho, "%s", nome);
    }
}

static int yyreport_syntax_error(const yypcontext_t *ctx) {
    yysymbol_kind_t encontrado = yypcontext_token(ctx);
    const YYLTYPE *loc = yypcontext_location(ctx);
    int total = yypcontext_expected_tokens(ctx, NULL, 0);
    yysymbol_kind_t *esperados = NULL;
    char texto_encontrado[128];
    char lista[512] = "";
    int espera_ponto_virgula = 0, espera_fecha_parenteses = 0;
    int espera_fecha_colchete = 0, espera_declaracao = 0;
    int anterior_fecha_comando;
    int i;

    if (total > 0) {
        esperados = malloc(sizeof(*esperados) * (size_t)total);
        if (!esperados)
            return YYENOMEM;
        total = yypcontext_expected_tokens(ctx, esperados, total);
    }
    for (i = 0; i < total; i++) {
        char nome[64];
        size_t usado = strlen(lista);
        if (esperados[i] == YYSYMBOL_SEMI)
            espera_ponto_virgula = 1;
        if (esperados[i] == YYSYMBOL_RPAREN)
            espera_fecha_parenteses = 1;
        if (esperados[i] == YYSYMBOL_RBRACKET)
            espera_fecha_colchete = 1;
        if (esperados[i] == YYSYMBOL_INT)
            espera_declaracao = 1;
        descrever_simbolo(esperados[i], nome, sizeof(nome));
        snprintf(lista + usado, sizeof(lista) - usado, "%s%s",
                 i == 0 ? "" : (i == total - 1 ? " ou " : ", "), nome);
    }
    descrever_encontrado(encontrado, texto_encontrado,
                         sizeof(texto_encontrado));
    anterior_fecha_comando = has_previous &&
                             (previous_token.kind == TOKEN_SEMI ||
                              previous_token.kind == TOKEN_LBRACE ||
                              previous_token.kind == TOKEN_RBRACE);

    if (espera_ponto_virgula && has_previous && !anterior_fecha_comando &&
        (encontrado == YYSYMBOL_YYEOF ||
         loc->first_line > previous_token.line ||
         encontrado == YYSYMBOL_ELSE || encontrado == YYSYMBOL_RBRACE ||
         encontrado == YYSYMBOL_ID || encontrado == YYSYMBOL_NUM ||
         encontrado == YYSYMBOL_IF || encontrado == YYSYMBOL_WHILE ||
         encontrado == YYSYMBOL_RETURN || encontrado == YYSYMBOL_INT ||
         encontrado == YYSYMBOL_VOID)) {
        /* ';' esquecido: o erro so aparece no token seguinte, entao
         * apontamos para o fim do token anterior. */
        diag_erro(FASE_SINTATICA, previous_token.line,
                  previous_token.column + (int)previous_token.length, 1,
                  "falta ';' depois de '%.*s'", (int)previous_token.length,
                  previous_token.lexeme);
    } else if ((encontrado == YYSYMBOL_INT || encontrado == YYSYMBOL_VOID) &&
               !espera_declaracao && anterior_fecha_comando) {
        diag_erro(FASE_SINTATICA, loc->first_line, loc->first_column,
                  loc->last_column - loc->first_column + 1,
                  "declaração fora do lugar: no C-Minus as variáveis "
                  "locais devem ser declaradas no início do bloco, antes "
                  "dos comandos");
    } else if (total > 0 && total <= 6) {
        diag_erro(FASE_SINTATICA, loc->first_line, loc->first_column,
                  loc->last_column - loc->first_column + 1,
                  "esperava %s, mas encontrou %s", lista, texto_encontrado);
    } else if (espera_fecha_parenteses || espera_fecha_colchete) {
        diag_erro(FASE_SINTATICA, loc->first_line, loc->first_column,
                  loc->last_column - loc->first_column + 1,
                  "esperava '%c' para fechar a expressão, mas encontrou %s",
                  espera_fecha_parenteses ? ')' : ']', texto_encontrado);
    } else {
        diag_erro(FASE_SINTATICA, loc->first_line, loc->first_column,
                  loc->last_column - loc->first_column + 1,
                  "%s não era esperado aqui", texto_encontrado);
    }
    free(esperados);
    return 0;
}

static void yyerror(const char *message) {
    diag_erro(FASE_SINTATICA, yylloc.first_line, yylloc.first_column, 1,
              "%s", message);
}

AstNode *analisar_sintaxe(void) {
    parse_tree = NULL;
    has_previous = 0;
    memset(&current_token, 0, sizeof(current_token));
    lexer_rewind();
    if (yyparse() != 0) {
        ast_free(parse_tree);
        return NULL;
    }
    return parse_tree;
}
