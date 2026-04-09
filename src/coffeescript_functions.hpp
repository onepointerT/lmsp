// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include "language.hpp"
#include "language_definition.hpp"
#include "syntax_elements.hpp"

namespace lmsp {

inline std::string coffeeScriptFunctions = "coffeeScriptFunctions";

template<>
class SyntaxElements< &coffeescriptFunctions >
    :   public SyntaxElements< &coffeeScriptFunctions >
{
protected:
    virtual void init() {
        *this << Delimiter( Atomic("("), Atomic(")") );
        *this << 
    }
public:
    
};

class CoffeeScriptFunctions
    :   public lang::Language< &coffeeScriptFunctions
                             , LanguageFunctionality::FunctionalSemantics
                             , LanguageType::Definition
        >
{
protected:


public:

};


} // namespace lmsp
