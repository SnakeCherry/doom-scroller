#pragma once
#include "Backend/Scroll/Motion.hpp"
#include "Backend/Face/FaceRecognition.hpp"
#include <opencv2/opencv.hpp>

class Scroll {
public:
    Scroll(cv::Mat mainFace, FaceRecognition& faceRec);
    bool getScrollDirection();
    void setScrollDirection();
    float getChangeInPosition();
    int scrollPage();
    bool waitingForNeutral() const { return motion_.waitingForNeutral(); }
    cv::Mat getMainFace();
    void setMainFace(cv::Mat newMainFace);
    float getNeutralY();
    void setNeutralY(float newNeutralY);

private:
    WheelMotion motion_;
    cv::Mat mainFace_;
    float neutralY_;
    bool scrollDirection_;
    FaceRecognition& faceRec_; // By reference NOT value

    void setFace_(cv::Mat newMainFace) {
        mainFace_ = newMainFace;
    }
};
