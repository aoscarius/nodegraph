#pragma once
#include "../node.hpp"

class InvertNode : public Node {
public:
    InvertNode() : Node("Invert", [](const std::vector<cv::Mat>& inputs) {
        if (inputs.empty() || inputs[0].empty()) return cv::Mat();
        cv::Mat out;
        cv::bitwise_not(inputs[0], out);
        return out;
    }) {}
};
