// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include <any>
#include <map>
#include <string>
#include <typeindex>
#include <typeinfo>
#include <type_traits>

namespace lmsp {


class AnyType
    :   public std::any
{
public:
    const std::type_info type;

    template< class T >
    AnyType( T& cls )
        :   std::any( std::make_any(cls) )
        ,   type( typeid(cls) )
    {}

    template< class T >
    T& get() const {
        return std::any_cast< decltype(std::declval<std::type_index(this->type)>()) >( this );
    }
};


class AnyTypeMap
    :   public std::map< const std::string, AnyType* >
{
protected:


public:
    AnyTypeMap();
};

} // namespace lmsp
