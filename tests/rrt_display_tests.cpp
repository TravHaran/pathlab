#include "app/RRTDisplay.hpp"
#include <cassert>

int main() {
    const std::vector<Polygon> obstacles;
    const RRTRequest request{{0,0}, {6,8}, obstacles, 0, {-10,-10}, {10,10}};
    RRTDisplay view;
    // A hand-built tree with a side branch. The goal is not node 1.
    RRTResult result{RRTStatus::Found,
        {{{0,0},0}, {{-1,0},0}, {{3,4},0}, {{6,8},2}}, {0,2,3}, 7};
    assert(prepareRRTDisplay(request, result, view));
    assert(view.tree.edges.size() == 3 && view.tree.edges.back().from == 2);
    assert((view.order == std::vector<std::size_t>{1,2,3}));
    assert(view.length == 10);
    result.path = {0,1,3};
    assert(!prepareRRTDisplay(request, result, view));
    assert(view.tree.nodes.empty());
    result.path = {0,42};
    assert(!prepareRRTDisplay(request, result, view));
    result.path.clear();
    result.status = RRTStatus::BudgetExhausted;
    result.nodes.pop_back();
    assert(prepareRRTDisplay(request, result, view));
    assert(view.order.size() == 2 && view.length == 0);
    result.nodes[1].parent = 1;
    assert(!prepareRRTDisplay(request, result, view));
    assert(!prepareRRTDisplay(request, {}, view));
}
