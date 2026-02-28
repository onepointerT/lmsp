// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include <list>
#include <map>
#include <string>
#include <utility>

namespace lmsp {

// Forward declaration
template< const char* LangName, class LanguageDefinition, class DerivedClass >
class Parser { typedef std::string Code; };

// Forward declaration
template< const char* LangName, class LanguageDefinition, class DerivedClass >
class Lexer { 
    typedef std::pair< Parser::Code, Parser::Code > CodeLexed;
    typedef CodeLexed CodeTypesetting;
};

template< const std::string* LangName, class LanguageDefinition, class DerivedClass >
class Parser {
protected:
    friend class Parser< LangName, LanguageDefinition, DerivedClass >;

    DerivedClass& specialized;

    typedef Parser< typename LangName, LanguageDefinition, DerivedClass > ParserType;
    typedef DerivedClass ParserSelfClass;

public:
    const LanguageDefinition& lang;

    typedef std::string Code;
    typedef unsigned int CodeLine;
    typedef unsigned short CodePos;
    typedef std::pair< CodeLine, CodePos > CodePosition;
    typedef std::pair< Code, CodePosition > CodePositional;
    typedef std::string CodeToken;
    typedef std::list< CodeToken > CodeTokenList;
    typedef std::pair< Code, CodeTokenList > CodeAssembly;
    typedef std::pair< CodeTokenList, CodeTokenList > CodeAssemblyIntrospection;
    typedef std::pair< Code, CodeAssemblyIntrospection > CodeIntrospection;
    typedef std::map< CodeLine, CodeAssemblyIntrospection > CodeAnalysis;
    typedef std::list< CodeIntrospection > IntrospectionList;

    Parser( DerivedClass& specialized_deriving_cls );

    virtual static const CodeAssembly tokenize( const Code code ) = 0;
    virtual static const CodeAnalysis analyze( const CodeAssembly code_assembly ) = 0; 
    virtual static const CodeAnalysis analyze( const CodePositional code ) = 0;

    virtual static bool validateCode( const CodeAnalysis ca ) = 0;
    virtual static bool validate( const Lexer::CodeLexed& codeset ) {
        return validateCode( analyze( tokenize( codeset ) ) );
    }
};

} // namespace lmsp