// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include <list>
#include <set>
#include <string>
#include <string_view>

#include "language_definition.hpp"

namespace lmsp {

typedef std::string_view CodeText;

typedef enum {
    Tokens,
    LispBraces
} SyntaxType;


template< const char* LangName >
class SyntaxElements {
public:
    class Atomic
        :   public std::string_view
    {
    public:
        Atomic( const std::string element )
            :   std::string_view( element )
        {}
    };

    class Delimiter
        :   public std::pair< SyntaxElements::Atomic, SyntaxElements::Atomic >
    {
    public:
        std::set< SyntaxElements::Atomic > allows_elememts;

        Delimiter( const std::string lhs, const std::string rhs )
            :   std::pair< SyntaxElements::Atomic, SyntaxElements::Atomic >{ lhs, rhs }
            ,   allows_elements()
        {}
        Delimiter( const SyntaxElements::Atomic lhs, const SyntaxElements::Atomic rhs )
            :   std::pair< SyntaxElements::Atomic, SyntaxElements::Atomic >{ lhs, rhs }
            ,   allows_elements()
        {}
        Delimiter( const std::pair< SyntaxElements::Atomic, SyntaxElements::Atomic > delimiter )
            :   std::pair< SyntaxElements::Atomic, SyntaxElements::Atomic >( delimiter )
            ,   allows_elements()
        {}

        Delimiter& operator<<( const SyntaxElements::Atomic atomic_element_allowed ) {
            this->allows_elememts.emplace( atomic_element_allowed );
            return *this;
        }

        const std::list< CodeText* >& find_elements( const CodeText ct ) {
            std::list< CodeText* >* lct = std::list< CodeText >();

            size_t pos_next = ct.find_first_of( this->first );
            while ( pos_next != ct.npos ) {
                size_t pos_closing = ct.find_first_of( this->second, pos_next );
                if ( pos_closing == ct.npos ) {
                    pos_next = ct.find_first_of( this->first, pos_next+1 );
                } else {
                    const CodeText* nct = new CodeText( ct.substr( pos_next, pos_closing-pos_next ) );
                    lct->emplace_back( nct );
                    pos_next = ct.find_first_of( this->first, pos_closing+1 );
                }
            }

            return *lct;
        }

        virtual std::string enclosed_element( const CodeText ct ) const {
            size_t pos_opening = ct.find_first_of( this->first, 0 );
            size_t pos_closing = ct.find_first_of( this->second, 1 );
            if ( pos_opening == ct.npos || pos_closing == ct.npos ) return "";
            
            return ct.substr(pos_opening, pos_closing-pos_opening);
        }

        virtual bool valid( const CodeText ct ) const {
            std::list< CodeText* >& lct = this->find_elements( ct );

            for ( CodeText* ct : lct ) {
                bool in_allowed_elements = false;
                std::string enclosed = this->enclosed_element( *ct );
                if ( enclosed.length() == 0 ) {
                    continue;
                }
                for ( SyntaxElements::Atomic sea : this->allows_elememts ) {
                    if ( sea.compare(enclosed) == 0 ) in_allowed_elements = true;
                }
                if ( ! in_allowed_elements ) return false;
                else if ( in_allowed_elements && ! this->valid(enclosed) ) return false;
                else continue;
            }
            return true;
        }
    };

protected:
    std::list< SyntaxElements::Atomic > m_elements;
    std::list< SyntaxElements::Delimiter > m_delimiters;


public:
    const enum SyntaxType syntax_type;

    const std::list< SyntaxElements::Atomic > elements() const { return this->m_elements; }
    const std::list< SyntaxElements::Delimiter > delimiters() const { return this->m_delimiters; }
    const std::string langName() const { return LangName; }

    SyntaxElements( const enum SyntaxType st )
        :   m_elements()
        ,   m_delimiters()
        ,   syntax_type( st )
    {}

    SyntaxElements& operator<<( const Atomic atomic_element ) {
        this->m_elements.emplace_back( atomic_element );
        return *this;
    }
    SyntaxElements& operator<<( const Delimiter delimiter ) {
        this->m_delimiters.emplace_back( delimiter );
        return *this;
    }
    SyntaxElements& operator<<( const std::pair<Atomic, Atomic> delimiter ) {
        this->m_delimiters.emplace_back( *new Delimiter(delimiter) );
        return *this;
    }

    virtual void init() = 0;
};


} // namespace lmsp
