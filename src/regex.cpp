// Copyright (C) 2026 The OnePointer Authors.
//

#include "regex.hpp"


namespace lmsp {

RegexLMSP::RegexLMSP( const std::string regex, const RegexType rtype = PosixRegex )
    :   std::regex( regex, rtype == PosixRegex ? std::regex_constants::basic
                                : ( rtype == StlRegex ? std::regex_constants::extended
                                    : ( rtype == EcmaRegex ? std::regex_constants::ECMAScript
                                        : ( rtype == Cacao ? std::regex_constants::extended
                                            : ( rtype == CacaoRegex ? std::regex_constants::ECMAScript
                                                : std::regex_constants::extended ) ) ) )
                )
    ,   str( regex )
    ,   type( rtype )
{}


RegexLMSP::Match::Match( const std::string matching_str )
    :   std::string_view( matching_str )
{}


RegexLMSP::Match::Result& fit_in( const std::string regex1, const std::string regex2, std::regex_constants::syntax_option_type regex_type ) {
    std::regex regex( regex1, std::regex_constants::ECMAScript | std::regex::multiline );
    std::match_results* regex_results = new std::match_results();
    std::regex_match( regex2, *regex_results, regex, regex_type );
    return *regex_results;
}


bool RegexLMSP::Match::matches( const std::string str ) const {
    Result& result = fit_in( *this, str );
    return ! result.empty() && result.ready();
}

RegexLMSP::Match& RegexLMSP::Match::regex( const std::string str ) const {
    Result& result = fit_in( *this, str );
    return *new Match( result.str() );
}

std::string RegexLMSP::Match::str() const {
    return *this;
}


const Match& RegexLMSP::match( const std::string str ) {
    return *new Match( RegexLMSP::Match::fit_in( *this, str, this->type ).str() );
}



} // namespace lmsp
