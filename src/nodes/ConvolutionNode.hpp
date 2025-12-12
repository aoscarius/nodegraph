#pragma once
#include "../node.hpp"

class ConvolutionNode : public Node {
public:
    ConvolutionNode() : Node("Convolution", [](const std::vector<cv::Mat>& inputs) {
        if (inputs.size() < 2 || inputs[0].empty() || inputs[1].empty()) return cv::Mat();
        cv::Mat kernel = inputs[1];
        cv::Mat out;
        cv::filter2D(inputs[0], out, -1, kernel);
        return out;
    }) {}
};
