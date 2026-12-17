
/**
 * AEMgr.cpp
 * @author kisslune
 */

#include "AEMgr.h"

using namespace SVF;


// test0: Basic pointer and memory operations
AEState AbstractExecutionMgr::test0()
{
    AEState as;

    NodeID p = getNodeID("p");
    NodeID q = getNodeID("q");
    NodeID r = getNodeID("r");
    NodeID x = getNodeID("x");
    NodeID malloc = getNodeID("malloc");

    as[p] = AddressValue(getMemObjAddress("malloc"));
    as[q] = IntervalValue(5, 5);

    as.storeValue(p, as[q]);
    as[x] = as.loadValue(p);

    as.printAbstractState();
    return as;
}


// test1: Basic interval arithmetic
AEState AbstractExecutionMgr::test1()
{
    AEState as;

    NodeID a = getNodeID("a");
    NodeID b = getNodeID("b");

    as[a] = IntervalValue(0, 0);
    as[b] = as[a].getInterval()
            + IntervalValue(1, 1);

    as.printAbstractState();
    return as;
}


// test2: Memory load and store
AEState AbstractExecutionMgr::test2()
{
    // p = malloc;
    // *p = 0;
    // q = *p;
    // *p = 3;
    // b = *p + 1;
    // assert(b > 3);

    AEState as;

    NodeID p = getNodeID("p");
    NodeID q = getNodeID("q");
    NodeID b = getNodeID("b");

    //@{

    // Register the memory object.
    getNodeID("malloc");

    // p = malloc
    as[p] = AddressValue(getMemObjAddress("malloc"));

    // *p = 0
    as.storeValue(p, IntervalValue(0, 0));

    // q = *p
    as[q] = as.loadValue(p);

    // *p = 3
    as.storeValue(p, IntervalValue(3, 3));

    // b = *p + 1
    as[b] = as.loadValue(p).getInterval()
            + IntervalValue(1, 1);

    //@}

    as.printAbstractState();
    return as;
}


// test3: Double pointers
AEState AbstractExecutionMgr::test3()
{
    // p = malloc1;
    // q = malloc2;
    // *p = q;
    // *q = 10;
    // r = *p;
    // x = *r;
    // assert(x == 10);

    AEState as;

    NodeID p = getNodeID("p");
    NodeID q = getNodeID("q");
    NodeID r = getNodeID("r");
    NodeID x = getNodeID("x");

    //@{

    // Register both memory objects.
    getNodeID("malloc1");
    getNodeID("malloc2");

    // p = malloc1
    as[p] = AddressValue(getMemObjAddress("malloc1"));

    // q = malloc2
    as[q] = AddressValue(getMemObjAddress("malloc2"));

    // *p = q
    as.storeValue(p, as[q]);

    // *q = 10
    as.storeValue(q, IntervalValue(10, 10));

    // r = *p
    as[r] = as.loadValue(p);

    // x = *r
    as[x] = as.loadValue(r);

    //@}

    as.printAbstractState();
    return as;
}


// test4: Array elements and GEP addresses
AEState AbstractExecutionMgr::test4()
{
    // p = malloc;
    // x = &p[0];
    // y = &p[1];
    // *x = 10;
    // *y = 11;
    // a = *x;
    // b = *y;
    // assert((a + b) > 20);

    AEState as;

    NodeID p = getNodeID("p");
    NodeID x = getNodeID("x");
    NodeID y = getNodeID("y");
    NodeID a = getNodeID("a");
    NodeID b = getNodeID("b");

    //@{

    // Register the base memory object.
    getNodeID("malloc");

    // p = malloc
    as[p] = AddressValue(getMemObjAddress("malloc"));

    // x = &p[0]
    as[x] = AddressValue(
        getGepObjAddress("malloc", 0)
    );

    // y = &p[1]
    as[y] = AddressValue(
        getGepObjAddress("malloc", 1)
    );

    // *x = 10
    as.storeValue(x, IntervalValue(10, 10));

    // *y = 11
    as.storeValue(y, IntervalValue(11, 11));

    // a = *x
    as[a] = as.loadValue(x);

    // b = *y
    as[b] = as.loadValue(y);

    //@}

    as.printAbstractState();
    return as;
}


// test5: Structures and pointers
AEState AbstractExecutionMgr::test5()
{
    // struct A {
    //     int f0;
    //     int* f1;
    // };
    //
    // p = malloc1;
    // x = malloc2;
    // *x = 5;
    // q = &(p->f0);
    // *q = 10;
    // r = &(p->f1);
    // *r = x;
    // y = *r;
    // z = *q + *y;
    // assert(z == 15);

    AEState as;

    NodeID p = getNodeID("p");
    NodeID x = getNodeID("x");
    NodeID q = getNodeID("q");
    NodeID r = getNodeID("r");
    NodeID y = getNodeID("y");
    NodeID z = getNodeID("z");

    //@{

    // Register both memory objects.
    getNodeID("malloc1");
    getNodeID("malloc2");

    // p = malloc1
    as[p] = AddressValue(getMemObjAddress("malloc1"));

    // x = malloc2
    as[x] = AddressValue(getMemObjAddress("malloc2"));

    // *x = 5
    as.storeValue(x, IntervalValue(5, 5));

    // q = &(p->f0)
    as[q] = AddressValue(
        getGepObjAddress("malloc1", 0)
    );

    // *q = 10
    as.storeValue(q, IntervalValue(10, 10));

    // r = &(p->f1)
    as[r] = AddressValue(
        getGepObjAddress("malloc1", 1)
    );

    // *r = x
    as.storeValue(r, as[x]);

    // y = *r
    as[y] = as.loadValue(r);

    // z = *q + *y
    as[z] = as.loadValue(q).getInterval()
            + as.loadValue(y).getInterval();

    //@}

    as.printAbstractState();
    return as;
}


// test6: Conditional branches and state merging
AEState AbstractExecutionMgr::test6()
{
    // arg = [4, 10];
    // a = arg + 1;
    // b = 5;
    // if (a > 10)
    //     b = a;
    // assert(b >= 5);

    AEState as;

    NodeID a = getNodeID("a");
    NodeID b = getNodeID("b");
    NodeID arg = getNodeID("arg");

    //@{

    // Initialize the argument.
    as[arg] = IntervalValue(4, 10);

    // a = arg + 1
    as[a] = as[arg].getInterval()
            + IntervalValue(1, 1);

    // b = 5
    as[b] = IntervalValue(5, 5);

    // Create two independent branch states.
    AEState true_as = as;
    AEState false_as = as;

    // True branch: a > 10
    true_as[a].meet_with(
        IntervalValue(
            11,
            IntervalValue::plus_infinity()
        )
    );

    // b = a
    true_as[b] = true_as[a];

    // False branch: a <= 10
    false_as[a].meet_with(
        IntervalValue(
            IntervalValue::minus_infinity(),
            10
        )
    );

    // Merge the two branches.
    as = true_as;
    as.joinWith(false_as);

    //@}

    as.printAbstractState();
    return as;
}


// test7: Function calls and return values
AEState AbstractExecutionMgr::test7()
{
    // int foo(int z) {
    //     k = z;
    //     return k;
    // }
    //
    // int main() {
    //     int x;
    //     int y;
    //     y = foo(2);
    //     x = foo(3);
    //     assert(x == 3 && y == 2);
    // }

    AEState as;

    NodeID x = getNodeID("x");
    NodeID y = getNodeID("y");

    //@{

    NodeID z = getNodeID("z");
    NodeID k = getNodeID("k");

    // Simulate function execution with an independent
    // abstract state for each call.
    auto foo = [&](const IntervalValue& argument)
        -> AbstractValue
    {
        AEState callee_as;

        // Pass the argument to parameter z.
        callee_as[z] = argument;

        // k = z
        callee_as[k] = callee_as[z];

        // Return k.
        return callee_as[k];
    };

    // y = foo(2)
    as[y] = foo(IntervalValue(2, 2));

    // x = foo(3)
    as[x] = foo(IntervalValue(3, 3));

    //@}

    as.printAbstractState();
    return as;
}


// test8: Loop analysis with widening and narrowing
AEState AbstractExecutionMgr::test8()
{
    // int main() {
    //     int x;
    //     x = 20;
    //     while (x > 0) {
    //         x--;
    //     }
    //     assert(x == 0);
    //     return 0;
    // }

    AEState entry_as;
    AEState head_as;
    AEState body_as;
    AEState exit_as;

    u32_t widen_delay = 3;

    NodeID x = getNodeID("x");

    //@{

    // Initialize the entry state: x = 20.
    entry_as[x] = IntervalValue(20, 20);

    // Initialize the loop head.
    head_as = entry_as;

    bool increasing = true;

    // Iterate until a fixed point is reached.
    for (u32_t iter = 0; ; ++iter)
    {
        // Propagate the head state to the loop body.
        body_as = head_as;

        // Apply the loop condition: x > 0.
        body_as[x].meet_with(
            IntervalValue(
                1,
                IntervalValue::plus_infinity()
            )
        );

        // Execute x--.
        body_as[x] = body_as[x].getInterval()
                     - IntervalValue(1, 1);

        // Merge the entry state and the back-edge state.
        AEState next_head = entry_as;
        next_head.joinWith(body_as);

        if (iter >= widen_delay)
        {
            if (increasing)
            {
                // Widening phase.
                static_cast<AbstractState&>(next_head) =
                    head_as.AbstractState::widening(next_head);

                // Switch to narrowing after convergence.
                if (next_head == head_as)
                {
                    increasing = false;
                }
            }
            else
            {
                // Narrowing phase.
                static_cast<AbstractState&>(next_head) =
                    head_as.AbstractState::narrowing(next_head);

                // Stop when the fixed point is reached.
                if (next_head == head_as)
                {
                    head_as = next_head;
                    break;
                }
            }
        }

        // Update the loop head.
        head_as = next_head;
    }

    // Propagate the loop head to the exit.
    exit_as = head_as;

    // Apply the exit condition: x <= 0.
    exit_as[x].meet_with(
        IntervalValue(
            IntervalValue::minus_infinity(),
            0
        )
    );

    //@}

    exit_as.printAbstractState();
    return exit_as;
}
