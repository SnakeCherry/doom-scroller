#pragma once
//Only include this file once during compile time, even if referenced multiple times
#include <opencv2/core/types.hpp>
#include <vector>
#include <opencv2/dnn.hpp>

class ArcFace {
public:
    explicit ArcFace(const std::string& modelPath);
    cv::Mat extractFaceEmbedding(const cv::Mat& image, const std::vector<cv::Point2f>& landmarks);

private:
    std::string model_path_;
    cv::dnn::Net net_;
    cv::Mat preprocess_(const cv::Mat& face);
    //Takes raw embedding vector and normalises it to unit length
    cv::Mat l2Normalise_(const cv::Mat& face_embedding);
};
