#include "Backend/Face/Models/YuNet.hpp"
#include <opencv2/objdetect/face.hpp>
#include <opencv2/opencv.hpp>

//cv::dnn::Net createYuNetFaceDetector(const std::string& modelPath) {
//    cv::dnn::Net net = cv::dnn::readNetFromONNX(modelPath);
//    net.setPreferableBackend(cv::dnn::DNN_BACKEND_DEFAULT);
//    net.setPreferableTarget(cv::dnn::DNN_TARGET_CPU_FP16);
//    return net;
//}


YuNet::YuNet(const std::string& modelPath,
        const cv::Size& input_size,
        float confidence_threshold,
        float nms_threshold,
        int top_k,
        int backend_id,
        int target_id
        ) :
    model_path_(modelPath),
    input_size_(input_size),
    confidence_threshold_(confidence_threshold),
    nms_threshold_(nms_threshold),
    top_k_(top_k),
    backend_id_(backend_id),
    target_id_(target_id) {
    detector_ = cv::FaceDetectorYN::create(
            model_path_,
            "",
            input_size_, confidence_threshold_, nms_threshold_, top_k_,
            backend_id_, target_id_);
}

/* Overwriting Original Frame/Image size */
void YuNet::setInputSize(const cv::Size& input_size) {
    input_size_ = input_size;
    detector_->setInputSize(input_size_);
}

void YuNet::detect(cv::Mat& image, cv::Mat& faces) {
    detector_->detect(image, faces);
}












