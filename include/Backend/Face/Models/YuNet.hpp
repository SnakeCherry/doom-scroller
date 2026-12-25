#pragma once
#include <opencv2/objdetect.hpp>

// cv::dnn::Net createYuNetFaceDetector(const std::string& modelPath =
// "models/face_detection_yunet_2023mar.onnx");

class YuNet {
  public:
    YuNet(const std::string &modelPath,
                 const cv::Size &input_size = cv::Size(320, 320),
                 float confidence_threshold = 0.6f, float nms_threshold = 0.3f,
                 int top_k = 5000, int backend_id = 0, int target_id = 0);

    void setInputSize(const cv::Size &input_size);
    void detect(cv::Mat &image, cv::Mat &faces);

  private:
    cv::Ptr<cv::FaceDetectorYN> detector_;
    std::string model_path_;
    cv::Size input_size_;
    float confidence_threshold_;
    float nms_threshold_;
    int top_k_;
    int backend_id_;
    int target_id_;
};

