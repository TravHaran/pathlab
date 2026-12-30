#pragma once

#include "../planners/RRT.hpp"
#include "../graph/Graph.hpp"

// Convert an insertion-ordered tree to PathLab's batched drawing format.
// No visibility graph construction or graph search is involved.
struct RRTDisplay {
    Graph tree;
    std::vector<std::size_t> order;
    double length = 0.0;
};

// Reject malformed indices before they reach the renderer.
bool prepareRRTDisplay(const RRTRequest& request, const RRTResult& result, RRTDisplay& display);
