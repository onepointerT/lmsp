// Copyright (C) 2026 The OnePointer Authors.
//

#pragma once

#include <list>
#include <set>
#include <string>
#include <string_view>

#include "cacao_parse.hpp"

#include "language_definition.hpp"
#include "parser.hpp"
#include "regex.hpp"
#include "tree_lmsp.hpp"

namespace lmsp {

typedef std::string_view CodeText;

typedef enum {
    Tokens,
    LispBraces,
    Functions
} SyntaxType;


template< const std::string* LangName >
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

        typedef std::list< CodeText* > ElementList;

        const ElementList& find_elements( const CodeText ct ) {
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

    class SyntaxElement final
        :   public Delimiter
        ,   public std::deque< Atomic >
    {
    public:
        typedef typename TreeLMSP::Node< Atomic > Node;
        typedef typename TreeLMSP::Edge< Atomic > Edge;

        Node* parent;
        SyntaxElement* previous;
        SyntaxElement* next;
        Node& start;
        
        Atomic element;
        std::string name;

        SyntaxElement( const std::string delimiter_lhs, const std::string delimiter_rhs
                     , const Atomic content, const std::string elem_name, const Node* parent = nullptr
                     , SyntaxElement* previous = nullptr, SyntaxElement* next = nullptr )
            :   Delimiter( delimiter_lhs, delimiter_rhs )
            ,   std::deque< Atomic >()
            ,   parent( parent )
            ,   previous( previous )
            ,   next( next )
            ,   start( *new Node(content) )
            ,   element( content )
            ,   name( elem_name )
        {}

        virtual static const RegexLMSP::Match makeStrTemplate() {
            std::string* tmpl = new std::string();
        }

        template< const std::string* LangName, class LanguageDefinition >
        class Parser
            :   public lmsp::Parser< LangName, LanguageDefinition, SyntaxElement::Parser< LangName, LanguageDefinition > >
            ,   public cacao::Parse
        {
        protected:
            friend class lmsp::Parser< LangName, LanguageDefinition, SyntaxElement::Parser< LangName, LanguageDefinition > >;


        public:
            using typename ParserType;
            using typename ParserType::Code;
            using typename ParserType::CodeAssembly;
            using typename ParserType::CodeTokenList;

            virtual static const CodeAssembly tokenize( const CodeText ct, const SyntaxElementType& se ) {
                CodeTokenList* delimiters = new CodeTokenList();
                CodeTokenList* elements = new CodeTokenList();

                std::pair< unsigned int, unsigned int > delim_pos{ ct.size(), ct.size() };
                for ( unsigned int cpos = 0; cpos < ct.size(); cpos++ ) {
                    std::string_view delim_l = ct.substr( cpos, se.first.length() );
                    if ( delim_l.length() > 0 && delim_l.compare(se.first) == 0 ) {
                        delimiters->emplace( delim_l );
                        delim_pos.first = cpos;
                    }
                    std::string_view delim_r = ct.substr( cpos, se.second.length() );
                    if ( delim_r.length() > 0 && delim_r.compare(se.second) == 0 ) {
                        delimiter->emplace( delim_r );
                        delim_pos.second = cpos;
                    }
                }

                for ( unsigned int allowed_token = 0; allowed_token < se.allows_elements.size(); allowed_token++ ) {
                    Atomic& aelem = se.allows_elements.at( allowed_token );
                    for ( unsigned int cpos = 0; cpos < ct.size(); ct++ ) {
                        if ( cpos == delim_pos.first || cpos == delim_pos.second
                          || ( cpos < delim_pos.first + se.first.size() && cpos > delim_pos.first )
                          || ( cpos < delim_pos.second + se.second.size() && cpos > delim_pos.second )
                        ) continue;

                        std::string_view elem = ct.substr( cpos, aelem.length() );
                        elements->emplace( elem );
                    }
                }

                return { *delimiters, *elements };
            }
        };

        virtual bool test( const CodeText ct ) {
            if ( ! this->valid( ct ) ) return false;


        }
    };

    typedef typename TreeLMSP::Diagraph< SyntaxElements::Delimiter > SyntaxDiagraph;

    // Forward declaration
    class StructuredSyntax;

    class DependencyGraph final
    {
    public:
        using SyntaxDiagraph::NodeType::EdgeType;
        using SyntaxDiagraph::NodeType::NodeType;
        using SyntaxDiagraph::NodeType::NodeContentType;
        typedef TreeLMSP::NodingRoutes< NodeContentType, NodeType, EdgeType > NodingRoute;
        typedef typename NodingRoute::Way Way;
        typedef std::pair< unsigned int, Way* > WayPair;

        // Forward declaration
        class ElementTree;

        class Node final
            :   public SyntaxDiagraph::NodeType
        {
        public:            
            static std::pair< std::vector< WayPair >*, bool > distance( const Node& starting_node, const Node& targeting_node ) {
                std::vector< typename NodingRoute::Way >* ways
                        = NodingRoute::findAllWaysFromTo( targeting_node, starting_node );
                
                if ( ways == nullptr || ways->size() == 0 ) return { 0, false };

                std::vector< unsigned int >* distances = new std::vector< unsigned int >();
                for ( unsigned int w = 0; w < ways->size(); w++ ) {
                    typename NodingRoute::Way& way = ways->at(w);
                    distances->emplace_back( { way.size(), &way } );
                }

                return { distances, true };
            }

            static const WayPair* distance_shortest( const Node& starting_node, const Node& targeting_node ) {
                std::pair< std::vector< WayPair >*, bool > distances = Node::distance( starting_node, targeting_node );

                if ( ! distances.second ) return { nullptr, 0 };

                std::pair< unsigned int, unsigned int > shortest = { 0, 0 }; // { index, way_length }
                for ( unsigned int d = 0; d < distances.first->size(); d++ ) {
                    std::vector< WayPair >* way = distances.first;
                    if ( shortest.second == 0 ) {
                        shortest.second = way->size();
                        shortest.first = d;
                    } else if ( shortest.second > way->size() ) {
                        shortest.first = d;
                        shortest.second = way->size();
                    }
                }

                return { &(distances.first->at( shortest.first )), shortest.second };
            }

        public:

            Node( NodeContentType& content, NodeType* node_parent = nullptr )
                :   SyntaxDiagraph::NodeType( content, node_parent )
                ,   incoming()
            {}
            Node( const NodeType& node_original )
                :   SyntaxDiagraph::NodeType( node_original.content, node_original.parent )

            {}

            bool add_edge_incoming( typename EdgeType& edge ) {
                for ( unsigned int i = 0; i < this->incoming.size(); i++ ) {
                    if ( *(this->incoming[i]) == edge ) return false;
                }
                this->incoming.push_back( edge );
                return true;
            }

            bool add_dependency( const NodeType& node, bool pre_dependent = true ) {
                if ( pre_dependent ) {
                    typename EdgeType* edge = new EdgeType( node, *this );
                    this->add_edge_incoming( *edge );
                    node.add_edge_to( *this );
                } else {
                    typename EdgeType* edge = new EdgeType( *this, node );
                    node.add_edge_incoming( *this );
                    this->add_edge_to( node );
                }
                return true;
            }

            template< class DependencyType = StructuredSyntax >
            int is_dependency( const NodeType::NodeContentType& content, const ElementTree<DependencyType>* etree = nullptr ) {
                // TODO
            }
        };

        class StructuredSyntax
            :   public SyntaxElement
        {
        public:
            class Analyzer
                :   public std::list< SyntaxElement >
                ,   public Delimiter
                ,   public Atomic
                ,   protected cacao::Parse
            {
            public:
                const CodeText code;

                virtual bool parse_delimiters( const SyntaxElement& syntax ) {
                    for ( unsigned int cpos = 0; cpos < ct.size(); cpos++ ) {
                        std::string_view delim_l = ct.substr( cpos, se.first.length() );
                        if ( delim_l.length() > 0 && delim_l.compare(se.first) == 0 ) {
                            this->first = delim_l;
                        }
                        std::string_view delim_r = ct.substr( cpos, se.second.length() );
                        if ( delim_r.length() > 0 && delim_r.compare(se.second) == 0 ) {
                            this->second = delim_r;
                        }
                    }
                    return this->first.length() > 0 || this->second.length() > 0;
                }

                virtual bool parse_elements( const SyntaxElement& syntax ) {
                    for ( unsigned int allowed_token = 0; allowed_token < syntax.allows_elements.size(); allowed_token++ ) {
                        Atomic& aelem = syntax.allows_elements.at( allowed_token );
                        for ( unsigned int cpos = 0; cpos < ct.size(); ct++ ) {
                            if ( cpos == delim_pos.first || cpos == delim_pos.second
                            || ( cpos < delim_pos.first + se.first.size() && cpos > delim_pos.first )
                            || ( cpos < delim_pos.second + se.second.size() && cpos > delim_pos.second )
                            ) continue;

                            std::string_view elem = ct.substr( cpos, aelem.length() );
                            this->emplace( elem );
                        }
                    }
                    return this->size() > 0;
                }

                Analyzer( const CodeText code_portion, const SyntaxElement* syntax )
                    :   std::list< SyntaxElement >()
                    ,   Delimiter( "", "" )
                    ,   Atomic( "" )
                {
                    if ( syntax != nullptr ) {
                        this->parse_delimiters( syntax );
                        this->parse_elements( syntax );
                    }
                }

                template< class EType = typename DependencyGraph::Node >
                virtual Analyzer( const CodeText code_portion, ElementTree<EType>& etree );

                template<>
                virtual Analyzer( const CodeText code_portion, ElementTree<EType>& etree )
                    :   std::list< SyntaxElement >()
                    ,   Delimiter()
                    ,   Atomic()
                {
                    ElementTree<typename DependencyGraph::Node> code_structured_matching();

                    // TODO:
                }


            };

            Analyzer* analyze;

            StructuredSyntax( const std::string delimiter_lhs, const std::string delimiter_rhs
                            , const Atomic content
                            , SyntaxElement* previous = nullptr, SyntaxElement* next = nullptr
            )   :   SyntaxElement( delimiter_lhs, delimiter_rhs, content, this, previous, next )
                ,   analyze( nullptr )
            {}

            virtual static Analyzer& parseline( const CodeText ct );

            bool control_syntax() const;
        };

        

        template< class NodeContentType >
        class ElementTree final
            :   DependencyGraph::NodeType
        {
        public:
            typedef typename DependencyGraph::NodeType NodeType;

            template< const std::string* language = LangName >
            static SyntaxElement& make_syntax_element(
                                        const CodeText code_portion
                                      , const StructuredSyntax<language> ssyntax
            );

            template<>
            static SyntaxElement& make_syntax_element(
                                        const CodeText code_portion
                                      , const StructuredSyntax<Language> ssyntax
            ) {
                SyntaxElement* se = new SyntaxElement( "", "", "", Language->c_str() );

                if ( ! ssyntax.test( code_portion ) ) return *se;

                


                cacao::Parse& parse = *new cacao::Parse(  code_portion )

                return *se;
            }

            static NodeType& make_tree( const SyntaxElement& syntax ) {
                
            }

        public:

            ElementTree( const CodeText code_portion, SyntaxElement& syntax);
            ElementTree( const SyntaxElement& syntax );
            ElementTree( const NodeType& root_node );


        };

        class SyntaxIntrospection {};
    };


protected:
    std::list< SyntaxElements::Atomic > m_elements;
    std::list< SyntaxElements::Delimiter > m_delimiters;


    virtual void init() = 0;
public:
    const enum SyntaxType syntax_type;

    const std::list< SyntaxElements::Atomic > elements() const { return this->m_elements; }
    const std::list< SyntaxElements::Delimiter > delimiters() const { return this->m_delimiters; }
    const std::string langName() const { return LangName; }


    virtual SyntaxElements( const enum SyntaxType st )
        :   m_elements()
        ,   m_delimiters()
        ,   syntax_type( st )
    {
        this->init();
    }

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
