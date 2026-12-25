#include "Backend/Face/Models/ArcFace.hpp"
#include "Backend/Logger/logger.hpp"
#include <opencv2/opencv.hpp>

extern Logger logger;

ArcFace::ArcFace(const std::string &modelPath) : model_path_(modelPath), net_(cv::dnn::readNet(modelPath)) {
    if (net_.empty()) {
        logger.log(ERROR, "Unable to load ArcFace model");
    }
}

cv::Mat ArcFace::preprocess_(const cv::Mat &face) {
    cv::Mat resized;
    // Resize input image to 112x112 px
    cv::resize(face, resized, cv::Size(112, 112));
    cv::Mat floatImg;
    resized.convertTo(floatImg, CV_32F);
    // Normalises pixel values to range of [-1, 1]
    return (floatImg - 127.5f) / 128.0f;
}

cv::Mat ArcFace::l2Normalise_(const cv::Mat &embedding) {
    double norm = cv::norm(embedding);
    return embedding / norm;
}

cv::Mat ArcFace::extractFaceEmbedding(const cv::Mat& image, const std::vector<cv::Point2f>& landmarks) {
    if (landmarks.size() != 5) {
        logger.log(ERROR, "Invalid no of landmarks");
        return cv::Mat();
    }
    std::vector<cv::Point2f> destPoints = {
        {38.2946f, 51.6963f},
        {73.5318f, 51.5014f},
        {56.0252f, 71.7366f},
        {41.5493f, 92.3655f},
        {70.7299f, 92.2041f}
    };
    cv::Mat trans = cv::estimateAffinePartial2D(landmarks, destPoints);
    if (trans.empty()) {
        logger.log(ERROR, "Failed to estimate affine transform");
        return cv::Mat();
    }
    cv::Mat alignedFace;
    cv::warpAffine(image, alignedFace, trans, cv::Size(112, 112));
    if (alignedFace.empty()) {
        logger.log(ERROR, "Aligned Face is empty");
        return cv::Mat();
    }
    if (image.empty()) {
        logger.log(ERROR, "Image is empty");
        return cv::Mat();
    }

    cv::cvtColor(alignedFace, alignedFace, cv::COLOR_BGR2RGB);

    cv::Mat inputBlob = preprocess_(alignedFace);
    cv::Mat blob = cv::dnn::blobFromImage(inputBlob);

    net_.setInput(blob);
    cv::Mat embedding = net_.forward();
    std::ostringstream oss;
    oss << "Embedding Size: " <<embedding.size();
    std::string logMessage = oss.str();
    logger.log(INFO, logMessage);

    return l2Normalise_(embedding);
}
