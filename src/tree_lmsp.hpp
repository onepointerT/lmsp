// Copyright (C) The OnePointer Authors.
//

#pragma once

#include <map>
#include <stack>
#include <vector>

class TreeLMSP {
public:
    template< class NodeContentT >
    class Edge;

    template< typename T >
    using Stack = std::stack< T, std::vector< T > >;

    template< class NodeContentT >
    class Node {
    public:
        typedef Node< NodeContentT > NodeType;
        typedef Edge< NodeContentT > EdgeType;
        typedef NodeContentT NodeContentType;

        NodeContentT& content;
        std::vector< EdgeT* > outgoing;
        std::vector< EdgeT* > incoming;

        NodeType* parent;
        mutable bool is_last;

        Node( NodeContentT& content, NodeType* node_parent = nullptr )
            :   content( content )
            ,   outgoing()
            ,   parent( node_parent )
            ,   is_last( true )
        {}

        bool add_edge( EdgeType& edge ) {
            for ( unsigned int s = 0; s < this->outgoing.size(); s++ ) {
                if ( this->outgoing[s] == edge ) return false;
            }
            this->outgoing.push_back( edge );
            edge.node_targeting.incoming.push_back( &edge );
            this->is_last = false;
            return true;
        }

        bool add_edge_to( NodeType& node ) {
            EdgeType* edge = new EdgeType( *this, node );
            return this->add_edge( edge );
        }
    };

    template< class NodeContentT >
    class Edge {
    public:
        Node< NodeContentT >& node_starting;
        Node< NodeContentT >& node_targeting;

        Edge( Node< NodeContentT >& starting_node
            , Node< NodeContentT >& targeting_node
        )   :   node_starting( starting_node )
            ,   node_targeting( targeting_node )
        {}
    };

    template< class NodeContentT
            , class NodeT = TreeLMSP::Node< NodeContentT >
            , class EdgeT = TreeLMSP::Node< NodeContentT >
    >
    class Noding {
    public:
        typedef NodeT NodeType;
        typedef EdgeT EdgeType;
        typedef std::pair< NodeType*, EdgeType* > NodingPair;
        typedef std::stack< NodingPair* > NodingStack;
        typedef std::stack< Node* > NodeStack;
        
        std::vector< NodingPair > gloassary;

        static std::vector< NodingPair >& build_glossary( const NodeType& starting_node ) {
            std::vector< NodingPair >* vec = new std::vector< NodingPair >();

            NodeType& node = starting_node;
            if ( node.is_last ) {
                vec->emplace( { &node, nullptr } );
                return *vec;
            }

            for ( unsigned int e = 0; e < node.outgoing.size(); e++ ) {
                EdgeType& edge = &node.outgoing[e];
                vec->emplace_back( { &node, &edge } );

                if ( edge.node_targeting.is_last )
                    vec->emplace_back( { &edge.node_targeting, nullptr } );
                    continue;
                else {
                    std::vector< NodingPair >& vec_additional
                                    = Noding::build_glossary( edge->node_targeting );
                    
                    if ( vec_additional.size() > 0 )
                        vec->insert( vec->cend(), vec_additional.begin(), vec_additional.end() );
                }
            }

            return *vec;
        }

        virtual Noding()
            :   gloassary()
        {}
        virtual Noding( const NodeType& starting_node )
            :   gloassary( Noding::build_glossary( starting_node ) )
        {}
        virtual ~Noding() {}

        std::pair< bool, NodeStack > search( const NodeContentT& nc ) const {
            NodeStack* stck = new NodeStack();

            for ( unsigned int s = 0; s < this->gloassry.size(); s++ ) {
                if ( this->gloassry[s].first->content == nc )
                    stck->push( this->gloassry[s] );
            }
            
            return { stck->size() > 0, *stck };
        }

        std::pair< bool, NodingStack > searchTargeting( const NodeContentT& nc ) const {
            NodingStack* stck = new NodingStack();

            for ( unsigned int s = 0; s < this->gloassry.size(); s++ ) {
                NodeType* node = this->gloassry[s].second;
                for ( unsigned int o = 0; o < node.outgoing.size(); o++ ) {
                    EdgeType* edge = node.outgoing[o];
                    if ( edge->node_targeting.content == nc )
                        stck->push( { node, edge } );
                }
            }

            return { stck->size() > 0, *stck };
        }

        std::pair< bool, NodeStack > searchEndNodes() const {
            NodeStack stck = new NodeStack();

            for ( unsigned int n = 0; n < this->gloassary->size(); n++ ) {
                NodeType* node = this->gloassary[n].first;
                if ( node->is_last ) stck->emplace( *node );
            }

            return { stck->size() > 0, *stck }
        }
    };

    template< class NodeContentT
            , class NodeT = TreeLMSP::Node< NodeContentT >
            , class EdgeT = TreeLMSP::Node< NodeContentT >
    >
    class NodingRoutes
        :   public Noding< NodeContentT, NodeT, EdgeT >
    {
    public:
        static std::vector< NodingPair >* findWayTo( const NodeT& starting_node, const NodeT& targeting_node ) {
            NodeT& node = targeting_node;
            std::vector< NodingPair >* vec = new std::vector< NodingPair >();

            while ( ! node.is_last && node != starting_node ) {
                for ( unsigned int prn = 0; prn < node.incoming.size(); prn++ ) {
                    EdgeT* edge = node.incoming[prn];

                    std::vector< NodingPair >* vec_additional
                        = NodingRoutes::findWayTo( starting_node, edge.node_starting );
                    if ( vec_additional == nullptr ) continue;
                    else vec->insert( vec->cbegin(), vec_additional->begin(), vec_additional->end() );
                }
                if ( starting_node == targeting_node ) return vec;
                else break;
            }

            if ( targeting_node == starting_node ) {
                NodeT& this_node = targeting_node;
                for ( unsigned int o = 0; o < node.outgoing.size(); o++ ) {
                    EdgeT* edge = node.outgoing[o];
                    if ( edge.node_targeting == this_node ) {
                        vec->emplace_back( { &this_node, edge } );
                        vec->emplace_back( { &this_node, nullptr } );
                        return vec;
                    }
                }
            }

            return nullptr;
        }

        typedef std::pair< std::vector< NodingPair >*, unsigned int > way_t;

        static std::deque< way_t >* findAllWaysTo( const NodeT& targeting_node ) {
            
             // Nodes are sorted like [node_targeting, node_starting]
            std::deque< way_t >* ways = new std::deque< way_t >();

            for ( unsigned int o_next = 0; o_next < targeting_node.outgoing.size(); o_next++ ) {
                EdgeT* edge_out = targeting_node.outgoing[o_next];
                NodeT& nnext = edge_out->node_targeting;
                for ( unsigned int i_prev = 0; i_prev < targeting_node.incoming.size(); i_prev++ ) {
                    EdgeT* edge_in = targeting_node.incoming[i_prev];
                    NodeT& nprev = edge_in->node_starting;
                    std::vector< NodingPair >* route = NodingRoutes::findWayTo( nprev, nnext );
                    if ( route != nullptr && nprev == nnext ) {
                        route->insert( route->begin(), { nnext, edge_out } );
                        route->emplace_back( { nprev, edge_in } );
                        ways->emplace_front( { route, route->size() } );
                        continue;
                    } else if ( route != nullptr && nprev.incoming.size() == 0 ) {
                        route->emplace_back( { nprev, edge_in } );
                        ways->emplace_front( { route, route->size() } );
                        continue;
                    } else if ( route != nullptr && nprev.incoming.size() != 0 ) {
                        std::vector< NodingPair >* route_prev = NodingRoutes::findAllWaysTo( nprev );
                        route->insert( route->end(), route_prev->begin(), route_prev->end() );
                        ways->emplace_front( { route, route->size() } );
                        break;
                    } else if ( nprev.incoming.size() == 0 ) {
                        ways->emplace_front( { route, route->size() } );
                        continue;
                    } else continue;
                }
            }

            return ways;
        }

        class Way
            :   public std::vector< NodingPair >
        {
        public:
            Way( const std::vector< NodingPair >* way_to );
        };

        std::multimap< unsigned int, Way > ways;

        static std::vector< Way >* findAllWaysFromTo( const NodeT& targeting_node, const NodeT& starting_node ) {
            std::deque< way_t >* ways = NodingRoutes::findAllWaysTo( targeting_node );

            std::vector< Way >* ways_result = new std::vector< Way >();
            while ( ways->size() > 0 ) {
                way_t& way_pair = ways->front();

                for ( unsigned int w = 0; w < way_pair.first->size(); w++ ) {
                    std::vector< NodingPair >* way = way_pair.first;
                    
                    bool found = false;
                    for ( unsigned int n = 0; n < way->size(); n++ ) {
                        NodeType* node = ((*way)[n]).first;
                        if ( *node == starting_node ) {
                            std::vector< NodingPair >* way_result = new std::vector< NodingPair >();
                            for ( unsigned int nw = n; nw >= 0; nw-- ) { // Nodes are sorted like [node_targeting, node_starting]
                                way_result->push_back( (*way)[nw] );
                            }

                            // TODO: Assertion (*way_result)[0] == targeting_node && (*way_result)[way_result->size()-1] == starting_node

                            ways_result->emplace( *new Way(way_result) );
                            found = true;
                            break;
                        } else continue;
                    }

                    if ( found ) break;
                }

                ways->pop_front();
            }

            return ways_result;
        }

        virtual NodingRoutes( const NodeT* starting_node = nullptr, std::deque< way_t >* w = nullptr )
            :   Noding( *starting_node )
            ,   ways()
        {
            if ( w != nullptr ) {
                while ( ! w->empty() ) {
                    way_t way_pair = w->front();
                    
                    this->ways->emplace( { way_pair.second, *new Way( way_pair.first ) } );
                    
                    w->pop_front();
                } 
            }
        }

        explicit virtual NodingRoutes( std::vector< NodingPair >* wv, const NodeT* starting_node = nullptr )
            :   Noding( *starting_node )
            ,   ways()
        {
            if ( starting_node != nullptr ) this->gloassary = Noding::build_glossary( *starting_node );
            if ( wv != nullptr ) this->ways.emplace( { wv->size(), *new Way( wv ) } );
        }

        explicit virtual NodingRoutes( const NodeT& starting_node )
            :   Noding( starting_node )
            ,   ways()
        {
            std::deque< way_t > ways_to_endnode = std::deque< way_t >();

            NodeStack end_nodes = this->searchEndNodes().second;
            while ( end_nodes.size() != 0 ) {
                NodeT*& node = end_nodes.top();

                std::deque< way_t > routes_to_node = this->findAllWaysTo( *node );
                if ( routes_to_node.size() > 0 ) {
                    while ( routes_to_node.size() != 0 ) {
                        const way_t& way = routes_to_node.front();

                        this->ways.emplace( { way.second, *new Way(way.first) } );

                        routes_to_node.pop_front();
                    }
                }

                end_nodes.pop();
            }
        }

        virtual ~NodingRoutes();

    };

    template< class NodeContentT
            , class NodeT = TreeLMSP::Node< NodeContentT >
            , class EdgeT = TreeLMSP::Node< NodeContentT >
    >
    class Tree {
    public:
        typedef NodeT NodeType;
        typedef EdgeT EdgeType;

        NodeType& root;

        Tree( NodeType* node_root = nullptr )
            :   root( *node_root )
        {}
    };


    template< class NodeContentT
            , class NodeT = TreeLMSP::Node< NodeContentT >
            , class EdgeT = TreeLMSP::Node< NodeContentT >
    >
    class Diagraph
        :   public TreeLMSP::Tree< NodeContentT, NodeT, EdgeT >
    {
    public:
        NodeType& start;
        NodeType& current;

        Diagraph( NodeType& node_start )
            :   TreeLMSP::Tree< NodeContentT, NodeT, EdgeT >( &node_start )
            ,   start( node_start )
            ,   current( start )
        {}

        bool next( const EdgeType& edge ) {
            if ( this->current.is_last ) return false;
            this->current = edge.node_targeting;
        }
        bool next( const unsigned int outgoing_index ) {
            if ( outgoing_index >= this->current.outgoing.size() ) return false;
            EdgeType* edge = &this->current.outgoing.at( outgoing_index );
            return this->next( edge );
        }
    };
};