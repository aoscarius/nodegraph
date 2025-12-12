#pragma once
#include "../node.hpp"

class ShowNode : public Node {
public:
    ShowNode() : Node("Show", [](const std::vector<cv::Mat>& inputs) {
        if (inputs.empty() || inputs[0].empty()) return cv::Mat();
        cv::imshow("Output", inputs[0]);
        cv::waitKey(0);
        return inputs[0];
    }) {}
    ~ShowNode() {
        cv::destroyAllWindows();
    }  
};
