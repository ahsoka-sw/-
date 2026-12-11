#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <vector>
#include "doctest.h"
#include "SegmentTree.h"
using namespace std;

TEST_CASE("SegmentTree: TypicalCase") {
    vector<int> a = {1, 3, 5, 7, 9, 11};
    SegmentTree st(a);
    CHECK(st.sum(0, 5) == 36);
    CHECK(st.sum(1, 3) == 15);
    st.set(1, 10); 
    CHECK(st.sum(1, 3) == 22);
    CHECK(st.sum(0, 5) == 43);
}

TEST_CASE("SegmentTree: BoundaryCases") {
    vector<int> single = {42};
    SegmentTree st(single);
    CHECK(st.sum(0, 0) == 42);
    st.set(0, 100);
    CHECK(st.sum(0, 0) == 100);
}

TEST_CASE("SegmentTree: InvalidOperations") {
    vector<int> emptyVec;
    CHECK_THROWS(SegmentTree stEmpty(emptyVec));
    vector<int> a = {1, 2, 3};
    SegmentTree st(a);
    CHECK_THROWS(st.set(-1, 5));
    CHECK_THROWS(st.set(3, 5));
    CHECK_THROWS(st.sum(-1, 2));
    CHECK_THROWS(st.sum(0, 3));
    CHECK_THROWS(st.sum(2, 1));
}
