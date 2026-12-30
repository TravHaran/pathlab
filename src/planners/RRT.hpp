#pragma once

#include "../geometry/Polygon.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>

struct RRTRequest {
    Point start;
    Point goal;
    const std::vector<Polygon>& obstacles;
    double clearance;
    Point minimum; // sampling box in world coordinates
    Point maximum;
    std::uint32_t seed = 42;
    std::size_t maxIterations = 2000;
    double stepSize = 30.0;
    double goalBias = 0.05;
};

struct RRTNode {
    Point position;
    std::size_t parent; // root points to itself, all other parents precede their children
};

enum class RRTStatus { NotImplemented, Found, BudgetExhausted, InvalidInput };

struct RRTResult {
    RRTStatus status = RRTStatus::NotImplemented;
    std::vector<RRTNode> nodes; // start first, then accepted nodes in insertion order
    std::vector<std::size_t> path; // indices from start to exact goal, empty on failure
    std::size_t iterations = 0; // include rejected samples
};

RRTResult rrt(const RRTRequest& request);
