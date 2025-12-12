#pragma once
#include "../node.hpp"

class EdgeNode : public Node {
public:
    EdgeNode() : Node("Edge", [](const std::vector<cv::Mat>& inputs) {
        if (inputs.empty() || inputs[0].empty()) return cv::Mat();
        cv::Mat out;
        cv::Canny(inputs[0], out, 100, 200);
        return out;
    }) {}
};
