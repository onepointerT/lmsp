// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include <string_view>

#include "anytype.hpp"

namespace lmsp {

typedef std::string_view CodeSyntax;

template< const std::string* LangName >
class SyntaxCheck {
public:
    class Syntax {

    };

protected:
    AnyTypeMap plugins;


public:
    SyntaxCheck();

    virtual bool valid( const CodeSyntax cs ) = 0;
};


} // namespace lmsp
