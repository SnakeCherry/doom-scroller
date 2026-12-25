#include "Backend/Face/FaceEmbedding.hpp"
#include "Backend/Face/Models/YuNet.hpp"
#include "Backend/Logger/logger.hpp"
#include <cmath>

Logger logger;

int main() {
    cv::Mat blank = cv::Mat::zeros(320, 320, CV_8UC3);
    YuNet detector("models/face_detection_yunet_2023mar.onnx");
    cv::Mat faces;
    detector.detect(blank, faces);
    if (!faces.empty()) return 1;

    FaceEmbedding matcher;
    cv::Mat image(112, 112, CV_8UC3);
    cv::randu(image, 0, 255);
    auto original = image.clone();
    cv::Mat row = (cv::Mat_<float>(1, 15) <<
        0, 0, 112, 112, 38, 52, 74, 52, 56, 72, 42, 92, 71, 92, 0.99);
    if (!matcher.saveEmbedding(matcher.extractSpecificEmbedding(row, image))) return 2;
    row.at<float>(0, 14) = 0.5f;
    const auto similarity = matcher.getSimilarityWithEmbedding(row, image);
    if (!std::isfinite(similarity) || std::abs(similarity - 1) > 1e-5) return 3;
    return cv::norm(image, original) == 0 ? 0 : 4;
}
