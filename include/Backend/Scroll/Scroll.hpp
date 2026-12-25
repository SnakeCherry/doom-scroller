#pragma once
#include "Backend/Face/FaceRecognition.hpp"
#include <opencv2/opencv.hpp>

class Scroll {
public:
    Scroll(cv::Mat mainFace, FaceRecognition& faceRec);
    bool getScrollDirection();
    void setScrollDirection();
    float getChangeInPosition();
    float getScrollSensitivity();
    void setScrollSensitivity();
    int setScrollLines();
    void scrollPage();
    cv::Mat getMainFace();
    void setMainFace(cv::Mat newMainFace);
    float getNeutralY();
    void setNeutralY(float newNeutralY);

private:
    cv::Mat mainFace_;
    float neutralY_;
    bool scrollDirection_;
    float scrollSensitivity_;
    FaceRecognition& faceRec_; // By reference NOT value

    void setFace_(cv::Mat newMainFace) {
        mainFace_ = newMainFace;
    }
};
