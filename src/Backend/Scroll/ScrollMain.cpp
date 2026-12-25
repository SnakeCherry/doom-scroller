#include "Backend/Face/FaceRecognition.hpp"
#include "Backend/Logger/logger.hpp"
#include "Backend/Scroll/Scroll.hpp"
#include "Backend/Scroll/ScrollController.h"
#include <chrono>
#include <sstream>

extern Logger logger;

Scroll::Scroll(cv::Mat mainFace, FaceRecognition &faceRec)
    : mainFace_(mainFace), faceRec_(faceRec), neutralY_(-1.0f),
      scrollDirection_(false) {
    setFace_(mainFace);
}

cv::Mat Scroll::getMainFace() {
    return mainFace_;
}

void Scroll::setMainFace(cv::Mat newFace) { setFace_(newFace); }

bool Scroll::getScrollDirection() { return scrollDirection_; }

float Scroll::getNeutralY() { return neutralY_; }

void Scroll::setNeutralY(float newNeutralY) { 
    neutralY_ = newNeutralY;
    motion_ = {};
}

float Scroll::getChangeInPosition() {
    int RIGHT_EYE = 5;
    float current_eye_location = mainFace_.at<float>(0, RIGHT_EYE);
    float dY = current_eye_location - neutralY_;
    std::ostringstream oss;
    oss << "Change in Position: " << dY << " from " << neutralY_;
    std::string logMessage = oss.str();
    logger.log(INFO, logMessage);
    return dY;
}

void Scroll::setScrollDirection() {
    if (getChangeInPosition() > 0) {
        // DOWN
        scrollDirection_ = false;
        return;
    }
    // UP
    scrollDirection_ = true;
    return;
}

int Scroll::scrollPage() {
    if (mainFace_.empty()) return 0;
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    const int lines = motion_.update(getChangeInPosition(), mainFace_.at<float>(0, 3),
                                     std::chrono::duration<double>(now).count());
    if (lines) simulateScroll(lines);
    return lines;
}
