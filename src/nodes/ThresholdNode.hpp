#pragma once
#include "../node.hpp"

class ThresholdNode : public Node {
public:
    ThresholdNode() : Node("Threshold", [](const std::vector<cv::Mat>& inputs) {
        if (inputs.size() < 2 || inputs[0].empty() || inputs[1].empty()) return cv::Mat();
        double thresh = inputs[1].at<double>(0, 0);
        cv::Mat out;
        cv::threshold(inputs[0], out, thresh, 255, cv::THRESH_BINARY);
        return out;
    }) {}
};
