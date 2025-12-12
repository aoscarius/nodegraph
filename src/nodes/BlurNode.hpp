#pragma once
#include "../node.hpp"

class BlurNode : public Node {
public:
    BlurNode() : Node("Blur", [](const std::vector<cv::Mat>& inputs) {
        if (inputs.empty() || inputs[0].empty()) return cv::Mat();
        cv::Mat out;
        cv::GaussianBlur(inputs[0], out, cv::Size(5, 5), 0);
        return out;
    }) {}
};
