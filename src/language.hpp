// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include "language_definition.hpp"
#include "parser.hpp"
#include "semantic_check.hpp"
#include "syntax_check.hpp"
#include "syntax_elements.hpp"

namespace lmsp {
namespace lang {


template< const std::string* LangName
        , const enum LanguageFunctionality LMF
        , const enum LanguageType LMT
>
class Language
    :   public LanguageDefinition< LMF, LMT, LangName >
    ,   public Parser< LangName, LMF, Language< LangName, LMF, LMT > >
    ,   public SemanticCheck< LangName >
    ,   public SyntaxCheck< LangName >
    ,   public SyntaxElements< LangName >
{};


} // namespace lang
} // namespace lmsp
