#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Stack.h"

TEST_CASE("Stack: TypicalCase") {
    Stack st;
    st.push(10);
    st.push(20);
    st.push(30);
    CHECK(st.size() == 3);
    CHECK(st.top() == 30);
    st.pop();
    CHECK(st.top() == 20);
    CHECK(st.size() == 2);
}

TEST_CASE("Stack: BoundaryCases") {
    Stack st;
    CHECK(st.empty() == true);
    st.push(42);
    CHECK(st.empty() == false);
    CHECK(st.top() == 42);
    st.pop();
    CHECK(st.empty() == true);
    CHECK(st.size() == 0);
}

TEST_CASE("Stack: InvalidOperations") {
    Stack st;
    CHECK_THROWS(st.pop());
    CHECK_THROWS(st.top());
}
