/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_HOME_BOBBY_DARLING_BUILD_CROSS_SRC_EXTERNAL_BOOTSTRAP_CMDS_PARSER_H_INCLUDED
# define YY_YY_HOME_BOBBY_DARLING_BUILD_CROSS_SRC_EXTERNAL_BOOTSTRAP_CMDS_PARSER_H_INCLUDED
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
    sySkip = 258,                  /* sySkip  */
    syRoutine = 259,               /* syRoutine  */
    sySimpleRoutine = 260,         /* sySimpleRoutine  */
    sySubsystem = 261,             /* sySubsystem  */
    syKernelUser = 262,            /* syKernelUser  */
    syKernelServer = 263,          /* syKernelServer  */
    syMsgOption = 264,             /* syMsgOption  */
    syUseSpecialReplyPort = 265,   /* syUseSpecialReplyPort  */
    syConsumeOnSendError = 266,    /* syConsumeOnSendError  */
    syMsgSeqno = 267,              /* syMsgSeqno  */
    syWaitTime = 268,              /* syWaitTime  */
    sySendTime = 269,              /* sySendTime  */
    syNoWaitTime = 270,            /* syNoWaitTime  */
    syNoSendTime = 271,            /* syNoSendTime  */
    syErrorProc = 272,             /* syErrorProc  */
    syServerPrefix = 273,          /* syServerPrefix  */
    syUserPrefix = 274,            /* syUserPrefix  */
    syServerDemux = 275,           /* syServerDemux  */
    syRCSId = 276,                 /* syRCSId  */
    syImport = 277,                /* syImport  */
    syUImport = 278,               /* syUImport  */
    sySImport = 279,               /* sySImport  */
    syIImport = 280,               /* syIImport  */
    syDImport = 281,               /* syDImport  */
    syIn = 282,                    /* syIn  */
    syOut = 283,                   /* syOut  */
    syInOut = 284,                 /* syInOut  */
    syUserImpl = 285,              /* syUserImpl  */
    syServerImpl = 286,            /* syServerImpl  */
    syRequestPort = 287,           /* syRequestPort  */
    syReplyPort = 288,             /* syReplyPort  */
    sySReplyPort = 289,            /* sySReplyPort  */
    syUReplyPort = 290,            /* syUReplyPort  */
    syType = 291,                  /* syType  */
    syArray = 292,                 /* syArray  */
    syStruct = 293,                /* syStruct  */
    syOf = 294,                    /* syOf  */
    syInTran = 295,                /* syInTran  */
    syOutTran = 296,               /* syOutTran  */
    syDestructor = 297,            /* syDestructor  */
    syCType = 298,                 /* syCType  */
    syCUserType = 299,             /* syCUserType  */
    syUserTypeLimit = 300,         /* syUserTypeLimit  */
    syOnStackLimit = 301,          /* syOnStackLimit  */
    syCServerType = 302,           /* syCServerType  */
    syPointerTo = 303,             /* syPointerTo  */
    syPointerToIfNot = 304,        /* syPointerToIfNot  */
    syValueOf = 305,               /* syValueOf  */
    syCString = 306,               /* syCString  */
    sySecToken = 307,              /* sySecToken  */
    syUserSecToken = 308,          /* syUserSecToken  */
    syServerSecToken = 309,        /* syServerSecToken  */
    syAuditToken = 310,            /* syAuditToken  */
    syUserAuditToken = 311,        /* syUserAuditToken  */
    syServerAuditToken = 312,      /* syServerAuditToken  */
    syServerContextToken = 313,    /* syServerContextToken  */
    syColon = 314,                 /* syColon  */
    sySemi = 315,                  /* sySemi  */
    syComma = 316,                 /* syComma  */
    syPlus = 317,                  /* syPlus  */
    syMinus = 318,                 /* syMinus  */
    syStar = 319,                  /* syStar  */
    syDiv = 320,                   /* syDiv  */
    syLParen = 321,                /* syLParen  */
    syRParen = 322,                /* syRParen  */
    syEqual = 323,                 /* syEqual  */
    syCaret = 324,                 /* syCaret  */
    syTilde = 325,                 /* syTilde  */
    syLAngle = 326,                /* syLAngle  */
    syRAngle = 327,                /* syRAngle  */
    syLBrack = 328,                /* syLBrack  */
    syRBrack = 329,                /* syRBrack  */
    syBar = 330,                   /* syBar  */
    syError = 331,                 /* syError  */
    syNumber = 332,                /* syNumber  */
    sySymbolicType = 333,          /* sySymbolicType  */
    syIdentifier = 334,            /* syIdentifier  */
    syString = 335,                /* syString  */
    syQString = 336,               /* syQString  */
    syFileName = 337,              /* syFileName  */
    syIPCFlag = 338                /* syIPCFlag  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 176 "migcom.tproj/parser.y"

    u_int number;
    identifier_t identifier;
    string_t string;
    statement_kind_t statement_kind;
    ipc_type_t *type;
    struct
    {
      u_int innumber;		/* msgt_name value, when sending */
      string_t instr;
      u_int outnumber;	/* msgt_name value, when receiving */
      string_t outstr;
      u_int size;		/* 0 means there is no default size */
    } symtype;
    routine_t *routine;
    arg_kind_t direction;
    argument_t *argument;
    ipc_flags_t flag;

#line 167 "/home/bobby/darling/build-cross/src/external/bootstrap_cmds/parser.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_HOME_BOBBY_DARLING_BUILD_CROSS_SRC_EXTERNAL_BOOTSTRAP_CMDS_PARSER_H_INCLUDED  */
