#include "RRTDisplay.hpp"
#include <cmath>
#include <utility>

namespace {
bool samePoint(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}
}

bool prepareRRTDisplay(const RRTRequest& request, const RRTResult& result, RRTDisplay& display) {
    display = {};
    const auto& nodes = result.nodes;
    const auto& path = result.path;
    const bool found = result.status == RRTStatus::Found;
    if (!found && result.status != RRTStatus::BudgetExhausted) return false;
    if (nodes.empty() || !samePoint(nodes.front().position, request.start)
        || nodes.front().parent != 0 || found != !path.empty()) return false;

    RRTDisplay next;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        const auto& [point, parent] = nodes[i];
        if (!std::isfinite(point.x) || !std::isfinite(point.y)) return false;
        next.tree.nodes.push_back({point});
        if (i == 0) continue;
        if (parent >= i) return false;
        const Point from = nodes[parent].position;
        next.tree.edges.push_back({parent, i, std::hypot(point.x - from.x, point.y - from.y)});
        next.order.push_back(i);
    }

    if (found) {
        if (path.front() != 0) return false;
        for (std::size_t i = 1; i < path.size(); ++i) {
            const auto child = path[i];
            if (child == 0 || child >= nodes.size() || nodes[child].parent != path[i - 1])
                return false;
            next.length += next.tree.edges[child - 1].weight;
        }
        if (!samePoint(nodes[path.back()].position, request.goal)) return false;
    }
    display = std::move(next);
    return true;
}
