// tree_rebalance.h -- how the ubi.com library balances a tree after an insertion

#ifndef CAMPAIGN_UBI_TREE_REBALANCE_H
#define CAMPAIGN_UBI_TREE_REBALANCE_H

#include "../lib/stlport/stlport_tree.h"

namespace _STL {
    // FAKEMATCH: the original is _Rb_global::_Rotate_right itself. The program expands it at one
    // place of _Rb_tree::_M_insert where the compiler calls it.
    __forceinline void __cdecl RotateRight(
        _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root )
    {
        _Rb_tree_node_base* Child = Node->_M_left;

        Node->_M_left = Child->_M_right;
        if ( Child->_M_right != 0 ) {
            Child->_M_right->_M_parent = Node;
        }
        Child->_M_parent = Node->_M_parent;
        if ( Node == Root ) {
            Root = Child;
        } else if ( Node == Node->_M_parent->_M_right ) {
            Node->_M_parent->_M_right = Child;
        } else {
            Node->_M_parent->_M_left = Child;
        }
        Child->_M_right = Node;
        Node->_M_parent = Child;
    }

    // FAKEMATCH: the original is the header's _Rb_global::_Rebalance; only the call of RotateRight
    // differs.
    template <>
    inline void __cdecl _Rb_global<bool>::_Rebalance(
        _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root )
    {
        Node->_M_color = _S_rb_tree_red;
        while ( Node != Root && Node->_M_parent->_M_color == _S_rb_tree_red ) {
            if ( Node->_M_parent == Node->_M_parent->_M_parent->_M_left ) {
                _Rb_tree_node_base* Uncle = Node->_M_parent->_M_parent->_M_right;

                if ( Uncle && Uncle->_M_color == _S_rb_tree_red ) {
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Uncle->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    Node = Node->_M_parent->_M_parent;
                } else {
                    if ( Node == Node->_M_parent->_M_right ) {
                        Node = Node->_M_parent;
                        _Rotate_left( Node, Root );
                    }
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    RotateRight( Node->_M_parent->_M_parent, Root );
                }
            } else {
                _Rb_tree_node_base* Uncle = Node->_M_parent->_M_parent->_M_left;

                if ( Uncle && Uncle->_M_color == _S_rb_tree_red ) {
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Uncle->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    Node = Node->_M_parent->_M_parent;
                } else {
                    if ( Node == Node->_M_parent->_M_left ) {
                        Node = Node->_M_parent;
                        _Rotate_right( Node, Root );
                    }
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    _Rotate_left( Node->_M_parent->_M_parent, Root );
                }
            }
        }
        Root->_M_color = _S_rb_tree_black;
    }
}

#endif
