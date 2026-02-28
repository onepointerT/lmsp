// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include <string_view>

#include "anytype.hpp"
#include "language_definition.hpp"
#include "lua.hpp"

namespace lmsp {

typedef std::string_view CodeSemantics;


template< const std::string* LangName >
class SemanticCheck {
public:
    template< const enum LanguageFunctionality LF >
    class Adapter {
    public:
        const enum LanguageFunctionality langFunctionality() const { return LF; }
    };

protected:
    AnyTypeMap plugins;


public:
    template< const enum LanguageFunctionality LF >
    void add_plugin( Adapter< LF >* plugin ) {
        this->plugins.emplace( plugin->name, *new AnyType( *plugin ) );
    }

    template< const enum LanguageFunctionality LF >
    Adapter< LF >& getFunctionality( const enum LanguageFunctionality functionality ) const {
        for ( typename AnyTypeMap::iterator it = this->plugins.begin()
            ; it != this->plugins.end(); ++it
        ) {
            Adapter< LF >& adapt = this->plugins->get( it->first );
            if ( adapt->langFunctionality() == functionality ) return adapt;
        }
        return *new Adapter< Unknown >();
    }


    SemanticCheck( AnyTypeMap* plug_ins = nullptr );

    virtual bool check_semantics( const CodeSemantics csem ) = 0;
    virtual bool only_valid_elements( const CodeSemantics csem ) = 0;
};


} // namespace lmsp
