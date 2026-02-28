// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include <list>
#include <string>
#include <utility>

#include "syntax_elements.hpp"


namespace lmsp {

typedef enum {
    ConnectingLanguages,
    Definition,
    Assertion,
    StructuredDefinition,
    TypeDefinition,
    Grammar,
    Presemble,
    Adaptic
} LanguageType;

typedef enum {
    CompilerLang,
    Functional,
    Types,
    FunctionalSemantics,
    Grammar,
    Sequential,
    Definitional,
    StructuredFunctionality,
    Typesetting,
    Other,
    Language,
    Unknown
} LanguageFunctionality;

template< const enum LanguageFunctionality LMF, const enum LanguageType LMT, const std::string* LangName >
class LanguageDefinition {
protected:
    friend class LanguageDefinition< LMF, LMT, LangName >;

    std::list< enum LanguageType > langTypes; // All language types
    std::list< enum LanguageFunctionality > langFunctionality; // All language functionalities
    SyntaxElements< LangName > se; // The language's syntax elements
public:
    const enum LanguageType lt; // The language's main type
    const enum LanguageFunction lf; // The languages's main functionality

    LanguageDefinition( const enum LanguageType lt, const enum LanguageFunctionality lf );

    std::string langName() const  { return *LangName; }
    const SyntaxElements< LangName > syntaxElements() const { return this->se; }

    typedef std::string CodeView;
    typedef std::pair< CodeView, enum LanguageType > PartialCode;
    typedef std::list< PartialCode > CodeList;

    virtual static bool check( const CodeView code_snippet ) const = 0;

    virtual static bool is_interpretable( const CodeView code_snippet ) const = 0;

    template< const enum LanguageFunctionality LF = Grammar >
    virtual static CodeView sanitize( const CodeView code_snippet
                                , template< const char* N > const LanguageDefinition<LF, N>& grammar_or_similar
    ) const = 0;

    template< const enum LanguageFunctionality LF = Grammar, const enum LanguageFunctionality TF = Language >
    virtual static CodeView lexer( const CodeView code_snippet
                                , template< const char* N1 > const LanguageDefinition<LF, Grammar, N1>& grammar_or_similar
                                , template< const char* N2 > const LanguageDefinition<TF, Presemble, N2>& targeting_functionality
    ) const = 0;


    template< const enum LanguageType = Presemble >
    using DefinitionList = std::list< template< const char* N, const enum LanguageFunctionality MF > 
                                        LanguageDefinition< MF, Presemble, N >
                                    >;
    
    virtual enum RefactoringType = 0;
    virtual static bool is_definitionlist_complete( const enun RefactoringType rft, const DefinitionList lang_definitions ) const = 0;

    virtual static CodeView set_in( const CodeList code_list, const DefinitionList lang_definitions, const enum RefactoringType rft ) = 0;

    virtual static const CodeList translate( const CodeList code_list, const DefinitionList lang_definitions, const enum RefactoringType rft ) = 0;
};


} // namespace lmsp
