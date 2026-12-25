#include "Backend/Face/FaceEmbedding.hpp"
#include "Backend/Face/FaceRecognition.hpp"
#include "Backend/Utils/Utils.h"
#include "Backend/Logger/logger.hpp"
#include <opencv2/opencv.hpp>
#include <sstream>
/** Class about Embeddings **/

extern Logger logger;
std::string arcFaceModelPath = "models/webface_r50_pfc.onnx";

FaceEmbedding::FaceEmbedding() : faceEmbedModel_(arcFaceModelPath), modelLoaded_(false)  {
    loadModel_();
}

void FaceEmbedding::loadModel_() {
    if (!utils::fileExists(arcFaceModelPath)) {
        logger.log(ERROR, "Model not found at location: " + arcFaceModelPath);
        return;
    }
    try {
        modelLoaded_ = true;
        logger.log(INFO, "ArcFace model loaded successfully");
    } catch (const std::exception &e) {
        logger.log(ERROR, "ArcFace model failed to load successfully: " + std::string(e.what()));
    }
}

/** Why do I have frame and selectedFace? **/
/** Get all faces on screen, convert to embedding, check which one has the greatest similarity to initial face chosen embedding **/
/** TODO: Integrate a tracker to stop the iteration of checking all the faces **/

cv::Mat FaceEmbedding::extractSpecificEmbedding(cv::Mat selectedFace,
                                             cv::Mat frame) {
    const float *row = selectedFace.ptr<float>(0);


    // Converting landmarks from YuNet into Point2f form
    std::vector<cv::Point2f> landmarks;
    for (int i = 0; i < 5; i++) {
        landmarks.emplace_back(row[4 + i * 2], row[4 + i * 2 + 1]);
    }
    return faceEmbedModel_.extractFaceEmbedding(frame, landmarks);
}

bool FaceEmbedding::saveEmbedding(cv::Mat embedding) {
    reference_ = embedding.clone();
    return !reference_.empty();
}

float FaceEmbedding::getSimilarityWithEmbedding(cv::Mat selectedFace, cv::Mat frame) {
    if (reference_.empty()) return 0.0f;
    const auto current = extractSpecificEmbedding(selectedFace, frame);
    if (current.empty() || current.size() != reference_.size() ||
        current.type() != reference_.type()) return 0.0f;
    return current.dot(reference_);
}
