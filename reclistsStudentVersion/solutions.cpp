#include "reclists.hpp"
#include "solutions.hpp"

// As you implement functions in this file, you should add the
// function-prototype to the solutions.hpp.
//


int numNodesAtTheTopLevel(list p) {
    // p is one of
    //    a null list
    //    an atom
    //    a recursive list

    // The function returns the number of nodes at the top-level
    // of p.

    if( is_null(p) )
        return 0;
    if( is_atom(p) )
        return 1;
    return 1 + numNodesAtTheTopLevel(cdr(p));
}



list append(list p, list q) {
    if (is_null(p))
        return q;

    return cons(car(p), append(cdr(p), q));
}



list reverse(list p) {
    if (is_null(p))
        return p;

    return append(cons(car(p), null()), reverse(cdr(p)));
}



// pre: p is not an atom
// post: return true if the list is all atoms, otherwise return false
bool is_lat(list p) {
    if (is_null(p))
        return false;

    if (is_atom(car(p))) {
        if (is_null(cdr(p)))
            return true;
        else
            return is_lat(cdr(p));
    }

    return false;
}



// pre: p is an atom, q is not an atom
// post: returns true if p is in q, otherwise return false
bool member(list p, list q) {
    if (is_null(q))
        return false;

    if (eq(p, car(q)))
        return true;

    if (!is_atom(car(q)))
        return member(p, car(q)) || member(p, cdr(q));

    return member(p, cdr(q));
}



// pre: p is not an atom
// post: returns the last element in the list
list last(list p) {
    if (is_null(cdr(p))) {
        if (!is_null(car(p)) && !is_atom(car(p)))
            return last(car(p));
        else
            return car(p);
    }

    return last(cdr(p));
}



// pre: p and q are lists of atoms of the same length
// post: pairs corresponding elements of p and q together
list list_pair(list p, list q) {
    if (is_null(q))
        return null();

    return cons(cons(car(p), cons(car(q), null())), list_pair(cdr(p), cdr(q)));
}



// pre: p is a list containing lists of atoms
// post: the first elements of all the lists of atoms is returned in a list
list firsts(list p) {
    if (is_null(p))
        return null();

    return cons(car(car(p)), firsts(cdr(p)));
}



// pre: p is not an atom
// post: all nested parentheses are removed from p and returned
list flat(list p) {
    if (is_null(p))
        return null();

    if (is_atom(car(p)))
        return append(cons(car(p), null()), flat(cdr(p)));

    return append(flat(car(p)), flat(cdr(p)));
}



// pre: p and q are not atoms
// post: returns true if p and q have at least one atom in common, otherwise returns false
bool two_the_same(list p, list q) {
    if (is_null(p))
        return false;

    if (is_atom(car(p))) {
        if (member(car(p), q))
            return true;
    }
    else
        return two_the_same(car(p), q) || two_the_same(cdr(p), q);

    return two_the_same(cdr(p), q);
}



// pre: p and q are recursive lists
// post: returns true if p and q are identical, otherwise returns false
bool equal(list p, list q) {
    if (is_null(p))
        return true;

    if (is_atom(car(p)) && is_atom(car(q))) {
        if (eq(car(p), car(q)))
            return equal(cdr(p), cdr(q));
        else
            return false;
    }
    else {
        if (is_atom(car(p)) && !is_atom(car(q)))
            return false;
        if (!is_atom(car(p)) && is_atom(car(q)))
            return false;

        return equal(car(p), car(q)) && equal(cdr(p), cdr(q));
    }
}



// pre: p is a recursive list
// post: returns its mirror image
list total_reverse(list p) {
    if (is_null(p))
        return null();

    if (is_atom(car(p)))
        return append(total_reverse(cdr(p)), cons(car(p), null()));
    else
        return append(total_reverse(cdr(p)), cons(total_reverse(car(p)), null()));
}



// pre: p is a recursive list
// post: returns p without atoms
list shape(list p) {
    if (is_null(p))
        return null();

    if (is_atom(car(p))) {
        return append(null(), shape(cdr(p)));
    }

    return cons(shape(car(p)), shape(cdr(p)));
}



// pre: p and q are distinct lists of atoms
// post: their intersection is returned
list intersection(list p, list q) {
    if (is_null(p))
        return null();

    if (member(car(p), q))
        return cons(car(p), intersection(cdr(p), q));

    return intersection(cdr(p), q);
}



// pre: p and q are distinct lists of atoms
// post: their union is returned
list list_union(list p, list q) {
    if (is_null(p)) {
        if (!is_null(q))
            return cons(car(q), list_union(p, cdr(q)));
        else
            return null();
    }

    if (!member(car(p), q))
        return cons(car(p), list_union(cdr(p), q));

    return list_union(cdr(p), q);
}



// pre: oldAtom and newAtom are atoms, p is not an atom
// post: all occurrences of oldAtom are replaced by newAtom
list substitute(list oldAtom, list newAtom, list p) {
    if (is_null(p))
        return null();

    if (eq(car(p), oldAtom))
        return cons(newAtom, substitute(oldAtom, newAtom, cdr(p)));

    return cons(car(p), substitute(oldAtom, newAtom, cdr(p)));
}



// pre: p is not an atom, a is an atom
// post: all occurrences of a within p are removed
list remove(list p, list a) {
    if (is_null(p))
        return null();

    if (eq(car(p), a))
        return append(null(), remove(cdr(p), a));

    return cons(car(p), remove(cdr(p), a));
}



// pre: p and q are not atoms
// post: returns true if p is a subset of q, otherwise return false
bool subset(list p, list q) {
    if (is_null(p))
        return true;

    if (is_atom(car(p))) {
        if (member(car(p), q))
            return subset(cdr(p), q);
        else
            return false;
    }
    else
        return subset(car(p), q) && subset(cdr(p), q);
}



// pre: none
// post: returns null list
list permute(list p) {
    return null();
}