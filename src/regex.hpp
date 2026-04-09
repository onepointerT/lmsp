// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include <regex>
#include <string>
#include <string_view>

namespace lmsp {

typedef enum {
    StlRegex,
    EcmaRegex,
    PosixRegex,
    Cacao,
    CacaoRegex
} RegexType;


class RegexLMSP
    :   public std::regex
{
public:
    const std::string_view str;
    const RegexType type;

    RegexLMSP( const std::string regex, const RegexType rtype = PosixRegex );

    class Match
        :   public std::string_view
    {
    public:
        Match( const std::string matching_str );

        typedef std::match_results<std::basic_string<char>::iterator> Result;

        static Result& fit_in( const std::string regex1, const std::string regex2
                        , std::regex_constants::syntax_option_type regex_type = std::regex_constants::ECMAScript
        );

        bool matches( const std::string str ) const;
        Match& regex( const std::string str ) const;
        std::string str() const;
    };

    const Match& match( const std::string str );
};


} // namespace lmsp
