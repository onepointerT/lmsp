// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include "language.hpp"


namespace lmsp {
namespace lang {


inline const std::string langName_Lisp = "Lisp";


class LispDefinition
    :   public LanguageDefinition< LanguageFunctionality::Grammar, LanguageType::Grammar, &langName_Lisp >
{
public:
    LispDefinition();
};


class LispParser
    :   Parser< &langName_Lisp, LispDefinition, LispParser >
{

};

class Lisp final
    :   public Language< &langName_Lisp, lmsp::LanguageFunctionality::Grammar, lmsp::LanguageType::Grammar >
{
protected:

public:
    Lisp();

    virtual bool valid( const CodeSyntax cs ); // From SyntaxCheck

    /** From Semantics Check */
    virtual bool check_semantics( const CodeSemantics csem );
    virtual bool only_valid_elements( const CodeSemantics csem );

    /** From LanguageDefinition */
    virtual static bool check( const CodeView code_snippet ) const;

    virtual static bool is_interpretable( const CodeView code_snippet ) const;

    template< const enum LanguageFunctionality LF = Grammar >
    virtual static CodeView sanitize( const CodeView code_snippet
                                , template< const char* N > const LanguageDefinition<LF, N>& grammar_or_similar
    ) const;

    template< const enum LanguageFunctionality LF = Grammar, const enum LanguageFunctionality TF = Language >
    virtual static CodeView lexer( const CodeView code_snippet
                                , template< const char* N1 > const LanguageDefinition<LF, Grammar, N1>& grammar_or_similar
                                , template< const char* N2 > const LanguageDefinition<TF, Presemble, N2>& targeting_functionality
    ) const;
    
    typedef enum {
        InSetType,
        InSetSyntax,
        SemanticStructure       
    } RefactoringType;

    virtual static bool is_definitionlist_complete( const enun RefactoringType rft, const DefinitionList lang_definitions ) const;

    virtual static CodeView set_in( const CodeList code_list, const DefinitionList lang_definitions, const enum RefactoringType rft );

    virtual static const CodeList translate( const CodeList code_list, const DefinitionList lang_definitions, const enum RefactoringType rft );
};

constexpr Lisp& lisp = *new Lisp();

} // namespace lang
} // namespace lmsp
